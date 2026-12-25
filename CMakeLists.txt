cmake_minimum_required(VERSION 3.25)
project(miyo LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(xiao
    GIT_REPOSITORY https://github.com/acctress/xiao.git
    GIT_TAG        v0.3.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(xiao)

FetchContent_Declare(clapp
    GIT_REPOSITORY https://github.com/acctress/clapp.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(clapp)

find_package(BISON 3.8 REQUIRED)
find_package(FLEX REQUIRED)

file(REAL_PATH "${BISON_EXECUTABLE}" BISON_EXECUTABLE)

set(GENERATED "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${GENERATED}")
BISON_TARGET(parser grammar/miyo.y "${GENERATED}/miyo.tab.cpp" COMPILE_FLAGS "-Wcounterexamples")
FLEX_TARGET(lexer grammar/miyo.l "${GENERATED}/miyo.lex.cpp")
ADD_FLEX_BISON_DEPENDENCY(lexer parser)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS source/*.cpp source/*.hpp)
add_executable(miyo ${SOURCES} ${BISON_parser_OUTPUTS} ${FLEX_lexer_OUTPUTS})
target_include_directories(miyo PRIVATE source "${GENERATED}")
target_link_libraries(miyo PRIVATE xiao::xiao clapp::clapp)
set_target_properties(miyo PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/exe")

enable_testing()
add_test(NAME no_file COMMAND miyo)
set_tests_properties(no_file PROPERTIES PASS_REGULAR_EXPRESSION "error: missing <file>")

add_test(NAME missing_file COMMAND miyo nope.mi)
set_tests_properties(missing_file PROPERTIES PASS_REGULAR_EXPRESSION "cannot open `nope.mi`")

add_test(NAME verbose COMMAND miyo -v tests/main.mi WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_tests_properties(verbose PROPERTIES PASS_REGULAR_EXPRESSION "Summary: 2/2 steps succeeded.*read success.*parse success")

add_test(NAME verbose_error COMMAND miyo -v tests/error_syntax.mi WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_tests_properties(verbose_error PROPERTIES PASS_REGULAR_EXPRESSION "Summary: 1/2 steps succeeded; 1 failed.*parse failure")

file(GLOB TESTS CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/tests" tests/*.mi)
foreach(test ${TESTS})
    add_test(NAME ${test}
        COMMAND ${CMAKE_COMMAND} -DMIYO=$<TARGET_FILE:miyo> -DTEST=${test} -P check.cmake
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/tests"
    )
endforeach()
