#include <stdexcept>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "png_parse.h"
#include "test_helpers.h"
#include "util.h"

TEST(PNGParseTests, Resequence_IDATChunks) {
    PNGParse* parse {};
    ASSERT_NO_THROW(
        parse = PNGParse::create(TestHelpers::synthetic_double_idat)
    );

    parse->resequence_idat_chunks();
    EXPECT_TRUE(PNGParse::are_idat_chunks_in_sequence(parse));
}

TEST(PNGParseTests, Create_PNGLengthInvalid) {
    constexpr ByteArray<4> invalid_length {
        0x01, 0x00, 0x01, 0x00
    };

    EXPECT_THROW(PNGParse::create(invalid_length),
        std::length_error);
}

TEST(PNGParseTests, Create_PNGHeaderInvalid) {
    // Copy in the header
    ByteVector header_copy {
        PNGParse::PNG_HEADER.begin(),
        PNGParse::PNG_HEADER.end()};
    
    // Set a valid dummy length
    header_copy.resize(60);

    // Corrupt a header byte
    header_copy[3] = 0xFF;

    // Expect a domain_error throw from the PNG Header being invalid
    EXPECT_THROW(PNGParse::create(header_copy),
        std::domain_error);
}

TEST(PNGParseTests, PNGHeaderValid) {
    constexpr ByteArray<8> good_bytes {
        0x89, 0x50, 0x4E, 0x47,
        0x0D, 0x0A, 0x1A, 0x0A
    };

    EXPECT_TRUE(PNGParse::has_png_header(good_bytes));
}