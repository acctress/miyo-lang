#include <support/source.hpp>

#include <algorithm>
#include <cassert>
#include <fstream>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>

namespace support
{
    FileId SourceManager::add_file( std::string path, std::string text )
    {
        std::vector< std::uint32_t > line_starts { 0 };

        std::size_t write {};
        for ( std::size_t read = text.starts_with( "\xEF\xBB\xBF" ) ? 3 : 0; read < text.size( ); ++read )
        {
            const bool carriage_return = text[ read ] == '\r';
            if ( carriage_return && read + 1 < text.size( ) && text[ read + 1 ] == '\n' ) ++read;

            text[ write++ ] = carriage_return ? '\n' : text[ read ];
            if ( text[ write - 1 ] == '\n' ) line_starts.push_back( static_cast< std::uint32_t >( write ) );
        }
        text.resize( write );

        if ( text.size( ) >= ( std::numeric_limits< std::uint32_t >::max )( ) - m_next ) throw std::length_error( "source too large" );
        const auto size = static_cast< std::uint32_t >( text.size( ) );

        const FileId id { static_cast< std::uint32_t >( m_entries.size( ) ) };
        m_entries.push_back( { std::move( path ), std::move( text ), m_next, std::move( line_starts ) } );
        m_next += size + 1; //!< the end of the file has a location too
        return id;
    }

    std::optional< FileId > SourceManager::load_file( const std::filesystem::path &path )
    {
        std::ifstream file { path, std::ios::binary };
        if ( !file ) return std::nullopt;
        return add_file( path.string( ), std::string { std::istreambuf_iterator< char > { file }, {} } );
    }

    std::string_view SourceManager::text( const FileId file ) const { return entry( file ).text; }

    std::string_view SourceManager::path( const FileId file ) const { return entry( file ).path; }

    SourceLocation SourceManager::location( const FileId file, const std::uint32_t offset ) const
    {
        const auto &found = entry( file );
        assert( offset <= found.text.size( ) );
        return { found.start + offset };
    }

    FileId SourceManager::file_of( const SourceLocation location ) const
    {
        assert( location.valid( ) );
        const auto after = std::ranges::upper_bound( m_entries, location.raw, {}, &Entry::start );
        return { static_cast< std::uint32_t >( after - m_entries.begin( ) ) - 1 };
    }

    LineColumn SourceManager::line_column( const SourceLocation location ) const
    {
        const auto &found  = entry( file_of( location ) );
        const auto  offset = location.raw - found.start;
        const auto  line   = std::ranges::upper_bound( found.line_starts, offset ) - found.line_starts.begin( );
        return { static_cast< std::uint32_t >( line ), offset - found.line_starts[ line - 1 ] + 1 };
    }

    std::string_view SourceManager::line_text( const FileId file, const std::uint32_t line ) const
    {
        const auto &found = entry( file );
        const auto  start = found.line_starts[ line - 1 ];
        const auto  end   = line < found.line_starts.size( ) ? found.line_starts[ line ] - 1 : found.text.size( );
        return std::string_view { found.text }.substr( start, end - start );
    }

    const SourceManager::Entry &SourceManager::entry( const FileId file ) const
    {
        assert( file.index < m_entries.size( ) );
        return m_entries[ file.index ];
    }
} // namespace support
