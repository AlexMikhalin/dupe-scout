cmake_minimum_required(VERSION 3.20)

project(dupe-scout VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dupe_scout_core
    src/hasher.cpp
    src/report.cpp
    src/scanner.cpp
)

target_include_directories(dupe_scout_core PUBLIC src)

if(MSVC)
    target_compile_options(dupe_scout_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(dupe_scout_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(dupe-scout src/main.cpp)
target_link_libraries(dupe-scout PRIVATE dupe_scout_core)

if(MSVC)
    target_compile_options(dupe-scout PRIVATE /W4 /permissive-)
else()
    target_compile_options(dupe-scout PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)

if(BUILD_TESTING)
    add_executable(dupe_scout_tests
        tests/hasher_tests.cpp
        tests/scanner_tests.cpp
        tests/test_main.cpp
    )

    target_link_libraries(dupe_scout_tests PRIVATE dupe_scout_core)
    target_include_directories(dupe_scout_tests PRIVATE tests)

    if(MSVC)
        target_compile_options(dupe_scout_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(dupe_scout_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    add_test(NAME dupe_scout_tests COMMAND dupe_scout_tests)
endif()
