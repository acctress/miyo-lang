#pragma once

#include <support/source.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <format>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace support
{
    enum class Severity : std::uint8_t
    {
        Note,
        Warning,
        Error,
    };

    //! to add an error, list it here and in `diagnostic_catalog`, in the same order
    enum class DiagnosticId : std::uint16_t
    {
        CannotOpenFile,
        UnexpectedCharacter,
        InvalidNumber,
        IntegerTooLarge,
        UnexpectedToken,
        Count,
    };

    struct DiagnosticInfo
    {
        DiagnosticId     id;
        Severity         severity;
        std::string_view code;
        std::string_view message; //!< each `{}` is filled in by `DiagnosticEngine::report`
    };

    inline constexpr std::array< DiagnosticInfo, static_cast< std::size_t >( DiagnosticId::Count ) > diagnostic_catalog { {
        { DiagnosticId::CannotOpenFile, Severity::Error, "E0001", "cannot open `{}`" },
        { DiagnosticId::UnexpectedCharacter, Severity::Error, "E0100", "unexpected character `{}`" },
        { DiagnosticId::InvalidNumber, Severity::Error, "E0101", "`{}` is not a valid number" },
        { DiagnosticId::IntegerTooLarge, Severity::Error, "E0102", "`{}` is too large for an integer" },
        { DiagnosticId::UnexpectedToken, Severity::Error, "E0200", "unexpected {}" },
    } };

    static_assert(
        []
        {
            for ( std::size_t i {}; i < diagnostic_catalog.size( ); ++i )
                if ( static_cast< std::size_t >( diagnostic_catalog[ i ].id ) != i ) return false;
            return true;
        }( ),
        "diagnostic_catalog must be in the same order as DiagnosticId" );

    //! underlines part of the source
    struct Label
    {
        SourceRange range;
        std::string text;
        bool        primary {};
    };

    //! replaces part of the source. an empty range inserts, and an empty replacement deletes
    struct Edit
    {
        SourceRange range;
        std::string replacement;
    };

    struct Suggestion
    {
        std::string         message;
        std::vector< Edit > edits;
    };

    struct Diagnostic
    {
        DiagnosticId               id {};
        Severity                   severity {};
        std::string                message;
        std::vector< Label >       labels;
        std::vector< std::string > help;
        std::vector< std::string > notes;
        std::vector< Suggestion >  suggestions;
    };

    class DiagnosticEngine;

    //! adds details to a diagnostic, which is reported when this goes out of scope
    class DiagnosticBuilder
    {
    public:
        DiagnosticBuilder( DiagnosticEngine &engine, Diagnostic diagnostic );
        ~DiagnosticBuilder( );

        DiagnosticBuilder( const DiagnosticBuilder & )             = delete;
        DiagnosticBuilder &operator= ( const DiagnosticBuilder & ) = delete;

        //! where the problem is
        DiagnosticBuilder &primary( SourceRange range, std::string text = {} );

        //! another place that helps explain it
        DiagnosticBuilder &secondary( SourceRange range, std::string text );

        DiagnosticBuilder &help( std::string text );
        DiagnosticBuilder &note( std::string text );
        DiagnosticBuilder &suggest( std::string message, std::vector< Edit > edits );

    private:
        DiagnosticEngine &m_engine;
        Diagnostic        m_diagnostic;
    };

    //! collects diagnostics. `render` in render.hpp turns them into text
    class DiagnosticEngine
    {
    public:
        explicit DiagnosticEngine( const SourceManager &sources ) : m_sources { sources } { }

        //! `engine.report( DiagnosticId::InvalidNumber, "12ab" ).primary( range ).help( "…" )`
        template < typename... Args > DiagnosticBuilder report( const DiagnosticId id, const Args &...args )
        {
            const auto &info = diagnostic_catalog[ static_cast< std::size_t >( id ) ];
            Diagnostic  diagnostic;
            diagnostic.id       = id;
            diagnostic.severity = info.severity;
            diagnostic.message  = std::vformat( info.message, std::make_format_args( args... ) );
            return { *this, std::move( diagnostic ) };
        }

        std::size_t                   count( Severity severity ) const;
        std::span< const Diagnostic > all( ) const { return m_diagnostics; }
        const SourceManager          &sources( ) const { return m_sources; }

    private:
        friend class DiagnosticBuilder;

        const SourceManager      &m_sources;
        std::vector< Diagnostic > m_diagnostics;
    };
} // namespace support
