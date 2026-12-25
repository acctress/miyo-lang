#pragma once

#include <ast/ast.hpp>
#include <support/diagnostics.hpp>

#include <optional>

namespace parser
{
    //! parses a whole file. returns nothing if there were errors, which go to `diagnostics`. defined in grammar/miyo.l
    std::optional< ast::Program > parse( support::FileId file, support::DiagnosticEngine &diagnostics );
} // namespace parser
