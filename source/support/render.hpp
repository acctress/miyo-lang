#pragma once

#include <support/diagnostics.hpp>

#include <string>

namespace support
{
    //! every diagnostic with the source it's about, in colour. print it with `clapp::print`, which knows when to leave colours out
    std::string render( const DiagnosticEngine &engine );
} // namespace support
