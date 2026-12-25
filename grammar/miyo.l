%option noyywrap nounput noinput never-interactive nounistd

%{
#include <parser/parser.hpp>

#include "miyo.tab.hpp"

#include <charconv>
#include <format>
#include <limits>

#define YY_DECL parser::Bison::symbol_type yylex( support::SourceRange &loc, support::DiagnosticEngine &diagnostics )

#define YY_USER_ACTION                                   \
    loc.begin = loc.end;                                 \
    loc.end   = loc.begin + static_cast< std::uint32_t >( yyleng );

using parser::Bison;
using support::DiagnosticId;
%}

word    [A-Za-z_][A-Za-z0-9_]*

%%

[ \t]+          ;
"//"[^\n]*      ;
\n              return Bison::make_NEWLINE( loc );

"("             return Bison::make_LPAREN( loc );
")"             return Bison::make_RPAREN( loc );
","             return Bison::make_COMMA( loc );
":"             return Bison::make_COLON( loc );
"="             return Bison::make_EQUAL( loc );
"+"             return Bison::make_PLUS( loc );

{word}          return Bison::make_NAME( yytext, loc );

[0-9]+          {
                    std::int64_t value {};
                    if ( std::from_chars( yytext, yytext + yyleng, value ).ec != std::errc { } )
                    {
                        diagnostics.report( DiagnosticId::IntegerTooLarge, yytext )
                            .primary( loc )
                            .help( std::format( "the largest is {}", ( std::numeric_limits< std::int64_t >::max )( ) ) );
                        return Bison::make_YYerror( loc );
                    }
                    return Bison::make_INTEGER( value, loc );
                }
[0-9]+{word}    {
                    diagnostics.report( DiagnosticId::InvalidNumber, yytext ).primary( loc );
                    return Bison::make_YYerror( loc );
                }

[\xC0-\xFF][\x80-\xBF]*|.   {
                    diagnostics.report( DiagnosticId::UnexpectedCharacter, yytext ).primary( loc );
                    return Bison::make_YYerror( loc );
                }
<<EOF>>         { loc.begin = loc.end; return Bison::make_YYEOF( loc ); }

%%

std::optional< ast::Program > parser::parse( const support::FileId file, support::DiagnosticEngine &diagnostics )
{
    const auto           source = diagnostics.sources( ).text( file );
    const auto           start  = diagnostics.sources( ).location( file, 0 );
    support::SourceRange loc { start, start };
    ast::Program         program;

    auto *const buffer = yy_scan_bytes( source.data( ), static_cast< int >( source.size( ) ) );
    const int   status = Bison { loc, diagnostics, program }.parse( );
    yy_delete_buffer( buffer );

    if ( status != 0 || diagnostics.count( support::Severity::Error ) != 0 ) return std::nullopt;
    return program;
}
