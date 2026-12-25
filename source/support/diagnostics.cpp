#include <support/diagnostics.hpp>

#include <algorithm>

namespace support
{
    DiagnosticBuilder::DiagnosticBuilder( DiagnosticEngine &engine, Diagnostic diagnostic ) :
        m_engine { engine }, m_diagnostic { std::move( diagnostic ) }
    {
    }

    DiagnosticBuilder::~DiagnosticBuilder( ) { m_engine.m_diagnostics.push_back( std::move( m_diagnostic ) ); }

    DiagnosticBuilder &DiagnosticBuilder::primary( const SourceRange range, std::string text )
    {
        m_diagnostic.labels.push_back( { range, std::move( text ), true } );
        return *this;
    }

    DiagnosticBuilder &DiagnosticBuilder::secondary( const SourceRange range, std::string text )
    {
        m_diagnostic.labels.push_back( { range, std::move( text ), false } );
        return *this;
    }

    DiagnosticBuilder &DiagnosticBuilder::help( std::string text )
    {
        m_diagnostic.help.push_back( std::move( text ) );
        return *this;
    }

    DiagnosticBuilder &DiagnosticBuilder::note( std::string text )
    {
        m_diagnostic.notes.push_back( std::move( text ) );
        return *this;
    }

    DiagnosticBuilder &DiagnosticBuilder::suggest( std::string message, std::vector< Edit > edits )
    {
        m_diagnostic.suggestions.push_back( { std::move( message ), std::move( edits ) } );
        return *this;
    }

    std::size_t DiagnosticEngine::count( const Severity severity ) const
    {
        return static_cast< std::size_t >( std::ranges::count( m_diagnostics, severity, &Diagnostic::severity ) );
    }
} // namespace support
