#pragma once

#include <compare>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace support
{
    //! a position in any loaded file. 0 means nowhere
    struct SourceLocation
    {
        std::uint32_t raw {};

        constexpr bool valid( ) const { return raw != 0; }

        auto operator<=> ( const SourceLocation & ) const = default;
    };

    constexpr SourceLocation operator+ ( const SourceLocation location, const std::uint32_t offset ) { return { location.raw + offset }; }

    //! `end` is one past the last byte
    struct SourceRange
    {
        SourceLocation begin {}, end {};
    };

    struct FileId
    {
        std::uint32_t index {};

        auto operator<=> ( const FileId & ) const = default;
    };

    //! both count from 1
    struct LineColumn
    {
        std::uint32_t line {}, column {};
    };

    //! keeps every loaded file, and turns locations back into lines and columns
    class SourceManager
    {
    public:
        //! drops a byte order mark and turns every line ending into `\n`
        FileId add_file( std::string path, std::string text );

        std::optional< FileId > load_file( const std::filesystem::path &path );

        std::string_view text( FileId file ) const;
        std::string_view path( FileId file ) const;

        //! `offset` may be the end of the file
        SourceLocation location( FileId file, std::uint32_t offset ) const;

        FileId           file_of( SourceLocation location ) const;
        LineColumn       line_column( SourceLocation location ) const;
        std::string_view line_text( FileId file, std::uint32_t line ) const;

    private:
        struct Entry
        {
            std::string                  path;
            std::string                  text;
            std::uint32_t                start {};
            std::vector< std::uint32_t > line_starts;
        };

        const Entry &entry( FileId file ) const;

        std::deque< Entry > m_entries;
        std::uint32_t       m_next { 1 };
    };
} // namespace support
