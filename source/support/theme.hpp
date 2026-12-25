#pragma once

#include <clapp/clapp.hpp>

namespace support
{
    inline constexpr clapp::Style soft_red { 0xffa3a3 }, soft_yellow { 0xffe9a8 };

    //! the command line's help and errors
    inline constexpr clapp::Theme theme {
        .heading = soft_red | clapp::bold,
        .name    = soft_yellow | clapp::bold,
        .value   = clapp::cream,
        .note    = clapp::stone,
        .error   = soft_red | clapp::bold,
        .hint    = soft_yellow,
    };

    //! errors in a program
    struct DiagnosticTheme
    {
        clapp::Style error { soft_red | clapp::bold };
        clapp::Style warning { soft_yellow | clapp::bold };
        clapp::Style note { clapp::cream | clapp::bold };
        clapp::Style help { clapp::mint | clapp::bold };
        clapp::Style message { clapp::bold };
        clapp::Style secondary { soft_yellow };
        clapp::Style gutter { clapp::stone };
    };

    inline constexpr DiagnosticTheme diagnostic_theme {};
} // namespace support
