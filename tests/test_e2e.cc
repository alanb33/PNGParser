#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "../png_parse.h"
#include "../memory_segment.h"

class PNGParseE2ETestSuite: public ::testing::Test {
protected:
    static constexpr int IHDR_SIZE {25};
    static constexpr int sRGB_SIZE {13};
    static constexpr int gAMA_SIZE {16};
    static constexpr int pHYs_SIZE {21};
    static constexpr int IDAT_SIZE {77};
    static constexpr int IEND_SIZE {12};

    const std::vector<int> raw_bytes {
        // PNG Header
        0x89, 0x50, 0x4E, 0x47,
        0x0D, 0x0A, 0x1A, 0x0A,
        
        // IHDR Section (25 bytes, index 8)
        // Data Length (13, 4 bytes)
        0x00, 0x00, 0x00, 0x0D, 
        // ASCII Header ("IHDR", 4 bytes)
        0x49, 0x48, 0x44, 0x52,
        // Data segment (13 bytes)
        0x00, 0x00, 0x00, 0x10,
        0x00, 0x00, 0x00, 0x10,
        0x08, 0x02, 0x00, 0x00,
        0x00,
        // CRC segment (4 bytes)
        0x90, 0x91, 0x68, 0x36,
        
        // sRGB Section (13 bytes, index 33)
        // Data Length (1, 4 bytes)
        0x00, 0x00, 0x00, 0x01,
        // ASCII Header ("sRGB", 4 bytes)
        0x73, 0x52, 0x47, 0x42,
        // Data Segment (1 byte)
        0x00, 
        // CRC segment (4 bytes)
        0xAE, 0xCE, 0x1C, 0xE9,
        
        // gAMA Section (16 bytes, index 46)
        // Data Length (4, 4 bytes)
        0x00, 0x00, 0x00, 0x04,
        // ASCII Header ("gAMA", 4 bytes)
        0x67, 0x41, 0x4D, 0x41,
        // Data Segment (4 bytes)
        0x00, 0x00, 0xB1, 0x8F,
        // CRC Segment (4 bytes)
        0x0B, 0xFC, 0x61, 0x05,
        
        // pHYs Section (21 bytes, index 62)
        // Data Length (9, 4 bytes)
        0x00, 0x00, 0x00, 0x09,
        // ASCII Header ("pHYs", 4 bytes)
        0x70, 0x48, 0x59, 0x73,
        // Data Segment (9 bytes)
        0x00, 0x00, 0x0E, 0xC3,
        0x00, 0x00, 0x0E, 0xC3,
        0x01,
        // CRC Segment (4 bytes)
        0xC7, 0x6F, 0xA8, 0x64,
        
        // IDAT Section (77 bytes, index 83)
        // Data Length (65, 4 bytes)
        0x00, 0x00, 0x00, 0x41,
        // ASCII Header ("IDAT", 4 bytes)
        0x49, 0x44, 0x41, 0x54,
        // Data Segment (65 bytes)
        0x38, 0x4F, 0x63, 0xF8,
        0x4F, 0x22, 0xA0, 0xBF,
        0x06, 0x06, 0x06, 0x14,
        0x11, 0x34, 0x2E, 0x10,
        0x0C, 0x01, 0x0D, 0x04,
        0x01, 0x09, 0x1A, 0x20,
        0xB6, 0x41, 0x35, 0x60,
        0x5A, 0x8D, 0x09, 0x48,
        0xD3, 0x00, 0x54, 0x80,
        0xAE, 0x01, 0xC2, 0xC7,
        0x0A, 0x90, 0x65, 0x11,
        0x8A, 0x20, 0xA2, 0xB8,
        0x00, 0x54, 0x11, 0xB2,
        0x06, 0x22, 0x01, 0xAD,
        0x35, 0xFC, 0xFF, 0x0F,
        0x00, 0x57, 0x7A, 0xA9,
        0x73,
        // CRC Segment (4 bytes)
        0x84, 0x42, 0xFD, 0xAA,
        
        // IEND Segment (12 bytes, index 170)
        // Data Length Segment (0, 4 bytes)
        0x00, 0x00, 0x00, 0x00,
        // ASCII Header ("IEND", 4 bytes)
        0x49, 0x45, 0x4E, 0x44,
        // CRC Segment (4 bytes)
        0xAE, 0x42, 0x60, 0x82
    };

    static constexpr int NUMBER_OF_SEGMENTS {6};

    PNGParse parse {};
};

TEST_F(PNGParseE2ETestSuite, FullE2E) {
    ASSERT_TRUE(PNGParse::has_png_header(raw_bytes));

    parse.read_bytes(raw_bytes);

    // Test validity
    EXPECT_TRUE(parse.is_valid_png_file());
    EXPECT_TRUE(parse);

    // Confirm length
    EXPECT_EQ(parse.size(), 0xAC);

    // Confirm proper number of memory segments
    EXPECT_EQ(parse.get_memory_segments().size(), NUMBER_OF_SEGMENTS);

    // Confirm order and size of expected segments
    const std::vector<MemorySegment> segments {parse.get_memory_segments()};
    static constexpr std::array<std::string_view, 6> idents {
        "IHDR",
        "sRGB",
        "gAMA",
        "pHYs",
        "IDAT",
        "IEND"
    };

    static constexpr std::array<int, 6> segment_sizes {
        IHDR_SIZE,
        sRGB_SIZE,
        gAMA_SIZE,
        pHYs_SIZE,
        IDAT_SIZE,
        IEND_SIZE
    };

    for (std::size_t i = 0; i < NUMBER_OF_SEGMENTS; i++) {
        EXPECT_EQ(segments[i].get_ascii_identifier(), idents[i]);
        EXPECT_EQ(segments[i].size(), segment_sizes[i]);
    }
}