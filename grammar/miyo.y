%require "3.8"
%language "c++"
%locations

%define api.namespace {parser}
%define api.parser.class {Bison}
%define api.location.type {support::SourceRange}
%define api.token.constructor
%define api.token.prefix {TOK_}
%define api.value.type variant
%define api.value.automove
%define parse.error custom
%define parse.lac full

%code requires {
    #include <ast/ast.hpp>
    #include <support/diagnostics.hpp>
}

%param { support::SourceRange &loc } { support::DiagnosticEngine &diagnostics }
%parse-param { ast::Program &program }

%code {
    #include <array>
    #include <cctype>
    #include <stdexcept>

    parser::Bison::symbol_type yylex( support::SourceRange &loc, support::DiagnosticEngine &diagnostics );
}

%token
    NEWLINE "end of line"
    LPAREN  "("
    RPAREN  ")"
    COMMA   ","
    COLON   ":"
    EQUAL   "="
    PLUS    "+"
;

%token < std::string >  NAME    "name"
%token < std::int64_t > INTEGER "integer"

%nterm < ast::Function >             function
%nterm < ast::Param >                param
%nterm < std::vector< ast::Param > > params some_params
%nterm < ast::Expr >                 expr
%nterm < std::vector< ast::Expr > >  args some_args

//! lowest precedence first
%left "+"

%%

program:
    lines
  | lines function                  { program.push_back( $2 ); }
  | lines error
;

lines:
    %empty
  | lines "end of line"
  | lines function "end of line"    { program.push_back( $2 ); }
  | lines error "end of line"       { yyerrok; }
;

function:
    "name" "(" params ")" "=" expr  { $$ = ast::Function { $1, $3, $6 }; }
;

params:
    %empty                          { }
  | some_params                     { $$ = $1; }
;

some_params:
    param                           { $$.push_back( $1 ); }
  | some_params "," param           { $$ = $1; $$.push_back( $3 ); }
;

param:
    "name" ":" "name"               { $$ = ast::Param { $1, $3 }; }
;

expr:
    "integer"                       { $$ = ast::Integer { $1 }; }
  | "name"                          { $$ = ast::Name { $1 }; }
  | "name" "(" args ")"             { $$ = ast::Call { $1, $3 }; }
  | expr "+" expr                   { $$ = ast::binary( ast::BinaryOp::Add, $1, $3 ); }
;

args:
    %empty                          { }
  | some_args                       { $$ = $1; }
;

some_args:
    expr                            { $$.push_back( $1 ); }
  | some_args "," expr              { $$ = $1; $$.push_back( $3 ); }
;

%%

void parser::Bison::report_syntax_error( const context &context ) const
{
    const auto show = []( const symbol_kind_type kind )
    {
        const std::string name { symbol_name( kind ) };
        return std::isalpha( static_cast< unsigned char >( name[ 0 ] ) ) ? name : "`" + name + "`";
    };

    std::array< symbol_kind_type, 4 > expected {};
    const int                         count = context.expected_tokens( expected.data( ), static_cast< int >( expected.size( ) ) );

    std::string label;
    for ( int i = 0; i < count; ++i )
        label += ( i == 0 ? "expected " : i + 1 == count ? " or " : ", " ) + show( expected[ static_cast< std::size_t >( i ) ] );

    diagnostics.report( support::DiagnosticId::UnexpectedToken, show( context.token( ) ) ).primary( context.location( ), label );
}

void parser::Bison::error( const location_type &, const std::string &message )
{
    throw std::logic_error( message );
}
