#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace ast
{
    //! expressions

    struct Call;
    struct Binary;

    //! `42`
    struct Integer
    {
        std::int64_t value;
    };

    //! `a`
    struct Name
    {
        std::string name;
    };

    //! to add a kind of expression, write its struct and list it here
    using Expr = std::variant< Integer, Name, Call, Binary >;

    //! `callee(args)`
    struct Call
    {
        std::string         callee;
        std::vector< Expr > args;
    };

    enum class BinaryOp : std::uint8_t
    {
        Add,
    };

    //! `lhs op rhs`
    struct Binary
    {
        BinaryOp                op;
        std::unique_ptr< Expr > lhs, rhs;
    };

    inline Expr binary( const BinaryOp op, Expr lhs, Expr rhs )
    {
        return Binary { op, std::make_unique< Expr >( std::move( lhs ) ), std::make_unique< Expr >( std::move( rhs ) ) };
    }

    //! definitions

    //! `name: type`
    struct Param
    {
        std::string name;
        std::string type;
    };

    //! `name(params) = body`
    struct Function
    {
        std::string          name;
        std::vector< Param > params;
        Expr                 body;
    };

    using Program = std::vector< Function >;

    //! one line per function, e.g. `(fn add (a: i32, b: i32) (+ a b))`
    std::string print( const Program &program );
} // namespace ast
