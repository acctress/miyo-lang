#include <algorithm>
#include <chrono>
#include <clapp/clapp.hpp>
#include <cstdio>
#include <filesystem>
#include <parser/parser.hpp>
#include <print>
#include <ranges>
#include <string>
#include <support/render.hpp>
#include <support/theme.hpp>
#include <vector>

struct Options
{
    std::filesystem::path file;
    int                   level   = 0;
    bool                  verbose = false;
};

using support::theme;
using Clock = std::chrono::steady_clock;

struct Step
{
    std::string     name;
    bool            ok;
    Clock::duration time;
};

auto timed( std::vector< Step > &steps, const std::string &name, const auto &work )
{
    const auto start  = Clock::now( );
    auto       result = work( );
    steps.push_back( { name, result.has_value( ), Clock::now( ) - start } );
    return result;
}

std::string show_time( const Clock::duration time )
{
    const auto us = std::chrono::duration_cast< std::chrono::microseconds >( time ).count( );
    if ( us < 1'000 ) return std::format( "{}us", us );
    if ( us < 1'000'000 ) return std::format( "{}ms", us / 1'000 );
    return std::format( "{:.1f}s", static_cast< double >( us ) / 1'000'000 );
}

void print_summary( const std::string &path, const std::vector< Step > &steps )
{
    const auto failed = std::ranges::count( steps, false, &Step::ok );
    const auto status = []( const bool ok ) { return ok ? clapp::mint( "success" ) : theme.error( "failure" ); };

    std::fflush( stdout );
    clapp::println( stderr, "\n{} {}/{} steps succeeded{}", theme.heading( "summary:" ), steps.size( ) - failed, steps.size( ),
                    failed ? std::format( "; {} failed", failed ) : "" );
    clapp::println( stderr, "{} {}", clapp::bold( path ), status( failed == 0 ) );
    for ( const auto &step : steps )
    {
        const auto *const branch = &step == &steps.back( ) ? "└─" : "├─";
        clapp::println( stderr, "{} {} {} {}", theme.note( branch ), step.name, status( step.ok ), theme.note( show_time( step.time ) ) );
    }
}

int run( const Options &options )
{
    const auto                path = options.file.string( );
    support::SourceManager    sources;
    support::DiagnosticEngine diagnostics { sources };
    std::vector< Step >       steps;

    const auto file = timed( steps, "read", [ & ] { return sources.load_file( options.file ); } );
    if ( !file )
        diagnostics.report( support::DiagnosticId::CannotOpenFile, path ).help( "check that the path is right and the file can be read" );

    const auto program = file.and_then( [ & ]( const support::FileId id )
                                        { return timed( steps, "parse", [ & ] { return parser::parse( id, diagnostics ); } ); } );

    if ( program ) std::print( "{}", ast::print( *program ) );
    clapp::print( stderr, "{}", support::render( diagnostics ) );
    if ( options.verbose ) print_summary( path, steps );
    return program ? 0 : 1;
}

int main( const int argc, char **argv )
{
    const auto command = clapp::Command< Options > { "miyo", "parses a miyo program and prints its ast" }
                             .theme( theme )
                             .arg( &Options::file, "<file>", "the program to parse" )
                             .arg( &Options::level, "-O, --opt <level>", "optimisation level", clapp::range( 0, 3 ) )
                             .arg( &Options::verbose, "-v, --verbose", "say what miyo is doing" );

    return command.run( argc, argv, run );
}
