#include <ast/ast.hpp>

namespace ast
{
    namespace
    {
        const char *symbol( const BinaryOp op )
        {
            switch ( op )
            {
                case BinaryOp::Add : return "+";
            }
            std::unreachable( );
        }

        //! one overload per kind of expression
        struct Printer
        {
            std::string print( const Expr &expr ) const { return std::visit( *this, expr ); }

            std::string operator( ) ( const Integer &integer ) const { return std::to_string( integer.value ); }

            std::string operator( ) ( const Name &name ) const { return name.name; }

            std::string operator( ) ( const Call &call ) const
            {
                std::string out = "(call " + call.callee;
                for ( const auto &arg : call.args )
                    out += " " + print( arg );
                return out + ")";
            }

            std::string operator( ) ( const Binary &binary ) const
            {
                return std::string { "(" } + symbol( binary.op ) + " " + print( *binary.lhs ) + " " + print( *binary.rhs ) + ")";
            }
        };
    } // namespace

    std::string print( const Program &program )
    {
        std::string out;
        for ( const auto &function : program )
        {
            std::string params;
            for ( const auto &param : function.params )
                params += ( params.empty( ) ? "" : ", " ) + param.name + ": " + param.type;

            out += "(fn " + function.name + " (" + params + ") " + Printer {}.print( function.body ) + ")\n";
        }
        return out;
    }
} // namespace ast
