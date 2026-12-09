CMAKE_MINIMUM_REQUIRED(VERSION 3.28.3)
SET(CMAKE_CXX_COMPILER g++)
SET(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

PROJECT(png_parser
    VERSION 0.1
    LANGUAGES CXX)

ADD_LIBRARY(png_parser_core
    ihdr_reader.cpp
    png_io.cpp
    png_parse.cpp
    memory_segment.cpp
    util.cpp
)

# GoogleTest dependencies
INCLUDE(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/063de7e9578f82b369302001269680b4b1553359.zip
)

SET(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# GoogleTest Section
enable_testing()

ADD_EXECUTABLE(test_tool
    tests/test_io.cc
    tests/test_ihdr_reader.cc
    tests/test_png_parse.cc
    tests/test_memory_segment.cc
    tests/test_util.cc
    tests/test_integration_pngparser_memorysegment.cc)

TARGET_LINK_LIBRARIES(test_tool
    PRIVATE
    png_parser_core
    GTest::gtest_main
    GTest::gmock)

ADD_EXECUTABLE(pngparse
    main.cpp)

TARGET_LINK_LIBRARIES(pngparse
    PRIVATE
    png_parser_core)

ADD_EXECUTABLE(data_synthesizer
    synthetic_data_writer.cpp)

TARGET_COMPILE_OPTIONS(test_tool
    PRIVATE
    -Wall
    -Wextra
    -Wsign-conversion
    -Werror
    -Wreturn-type)

TARGET_INCLUDE_DIRECTORIES(test_tool
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR})

TARGET_INCLUDE_DIRECTORIES(data_synthesizer
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR})

INCLUDE(GoogleTest)
gtest_discover_tests(test_tool)