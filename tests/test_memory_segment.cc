#include <array>
#include <iostream>
#include <stdexcept>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "memory_segment.h"
#include "test_helpers.h"

using ::testing::ElementsAre;
using ::testing::Each;

class MemorySegmentTestSuite: public ::testing::Test {
protected:
    ByteArray<58> raw_bytes {
        // PNG Header
        0x89, 0x50, 0x4E, 0x47,
        0x0D, 0x0A, 0x1A, 0x0A,

        // IHDR Section (Index 8, 25 bytes)
        // Data length (13, 4 bytes)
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

        // sRGB Section (Index 33, 13 bytes)
        // Data length (1, 4 bytes)
        0x00, 0x00, 0x00, 0x01,
        // ASCII Header ("sRGB", 4 bytes)
        0x73, 0x52, 0x47, 0x42,
        // Data segment (1 byte)
        0x00,
        // CRC segment (4 bytes)
        0xAE, 0xCE, 0x1C, 0xE9,

        // IEND Section (Index 46, 12 bytes)
        // Data length (1, 4 bytes)
        0x00, 0x00, 0x00, 0x00,
        // ASCII Header ("IEND", 4 bytes)
        0x49, 0x45, 0x4E, 0x44,
        // Data segment (0! bytes)
        // CRC segment (4 bytes)
        0xAE, 0x42, 0x60, 0x82
    };

    static constexpr std::array<std::uint8_t, 8> dummy_data_segment {
        0x01, 0x00, 0x01, 0x00,
        0x00, 0x01, 0x00, 0x01
    };

    static constexpr int IHDR_INDEX {8};
    static constexpr int sRGB_INDEX {33};
    static constexpr int IEND_INDEX {46};

    static constexpr int IHDR_SIZE  {25};
    static constexpr int sRGB_SIZE  {13};
    static constexpr int IEND_SIZE  {12};

    MemorySegment IHDR_seg {};
    MemorySegment sRGB_seg {};
    MemorySegment IEND_seg {};
};

TEST_F(MemorySegmentTestSuite, AssertDefaultState) {
    ASSERT_TRUE(sRGB_seg.get_ascii_identifier().empty());
    ASSERT_EQ(sRGB_seg.get_data_segment_length(), 0);
    ASSERT_THAT(sRGB_seg.get_ascii_ident_bytes(), 
        Each(0x00));
    ASSERT_THAT(sRGB_seg.get_crc_bytes(),
        Each(0x00));
    ASSERT_THAT(sRGB_seg.get_data_length_bytes(),
        Each(0x00));
    ASSERT_THAT(sRGB_seg.get_data_segment_bytes(),
        Each(0x00));
    ASSERT_EQ(sRGB_seg.size(), 0);
    ASSERT_FALSE(sRGB_seg.is_ready());
    ASSERT_FALSE(sRGB_seg);
};

TEST_F(MemorySegmentTestSuite, TestBoolOperatorStatus) {
    // Default state
    ASSERT_FALSE(sRGB_seg);

    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);

    ASSERT_TRUE(sRGB_seg);
}


TEST_F(MemorySegmentTestSuite, TestReadyStatus) {
    // Default state
    ASSERT_FALSE(sRGB_seg.is_ready());

    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);

    ASSERT_TRUE(sRGB_seg.is_ready());
}

TEST_F(MemorySegmentTestSuite, TestSize) {
    // Default state
    ASSERT_EQ(sRGB_seg.size(), 0);

    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    IEND_seg.read_data_stream(raw_bytes, IEND_INDEX);

    EXPECT_EQ(IHDR_seg.size(), IHDR_SIZE);
    EXPECT_EQ(sRGB_seg.size(), sRGB_SIZE);
    EXPECT_EQ(IEND_seg.size(), IEND_SIZE);
    
}


TEST_F(MemorySegmentTestSuite, TestASCIIIdentifier) {
    // Default state
    ASSERT_TRUE(IHDR_seg.get_ascii_identifier().empty());

    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    IEND_seg.read_data_stream(raw_bytes, IEND_INDEX);

    EXPECT_EQ(IHDR_seg.get_ascii_identifier(), "IHDR");
    EXPECT_EQ(sRGB_seg.get_ascii_identifier(), "sRGB");
    EXPECT_EQ(IEND_seg.get_ascii_identifier(), "IEND");
}

TEST_F(MemorySegmentTestSuite, TestDataSegmentLength) {
    // Confirm unset at default state
    ASSERT_EQ(IHDR_seg.get_data_segment_length(), 0);

    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    IEND_seg.read_data_stream(raw_bytes, IEND_INDEX);

    // Read in the 13 bytes from the IHDR segment
    EXPECT_EQ(IHDR_seg.get_data_segment_length(), 13);

    // sRGB segment is 1 byte
    EXPECT_EQ(sRGB_seg.get_data_segment_length(), 1);

    // IEND segment is 0 bytes
    EXPECT_EQ(IEND_seg.get_data_segment_length(), 0);
};

TEST_F(MemorySegmentTestSuite, TestASCIIReadIn) {
    EXPECT_THAT(IHDR_seg.get_ascii_ident_bytes(),
        Each(0x00));

    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    IEND_seg.read_data_stream(raw_bytes, IEND_INDEX);
    
    EXPECT_THAT(IHDR_seg.get_ascii_ident_bytes(),
        ElementsAre(
            0x49, 0x48, 0x44, 0x52
        ));
    EXPECT_THAT(sRGB_seg.get_ascii_ident_bytes(),
        ElementsAre(
            0x73, 0x52, 0x47, 0x42
        ));
    EXPECT_THAT(IEND_seg.get_ascii_ident_bytes(),
        ElementsAre(
            0x49, 0x45, 0x4E, 0x44
        ));
};

TEST_F(MemorySegmentTestSuite, TestCRCReadIn) {
    EXPECT_THAT(IHDR_seg.get_crc_bytes(),
        Each(0x00));
        
    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    IEND_seg.read_data_stream(raw_bytes, IEND_INDEX);

    EXPECT_THAT(IHDR_seg.get_crc_bytes(),
        ElementsAre(
            0x90, 0x91, 0x68, 0x36
        ));
    EXPECT_THAT(sRGB_seg.get_crc_bytes(),
        ElementsAre(
            0xAE, 0xCE, 0x1C, 0xE9
        ));
    EXPECT_THAT(IEND_seg.get_crc_bytes(),
        ElementsAre(
            0xAE, 0x42, 0x60, 0x82
        ));
};

TEST_F(MemorySegmentTestSuite, TestDataLengthReadIn) {
    EXPECT_THAT(IHDR_seg.get_data_length_bytes(),
        Each(0x00));
        
    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    
    EXPECT_THAT(IHDR_seg.get_data_length_bytes(),
        ElementsAre(
            0x00, 0x00, 0x00, 0x0D
        ));
    EXPECT_THAT(sRGB_seg.get_data_length_bytes(),
        ElementsAre(
            0x00, 0x00, 0x00, 0x01
        ));
};

TEST_F(MemorySegmentTestSuite, TestDataSegmentReadIn) {
    EXPECT_THAT(IHDR_seg.get_data_segment_bytes(),
        Each(0x00));
        
    IHDR_seg.read_data_stream(raw_bytes, IHDR_INDEX);
    sRGB_seg.read_data_stream(raw_bytes, sRGB_INDEX);
    
    EXPECT_THAT(IHDR_seg.get_data_segment_bytes(),
        ElementsAre(
            0x00, 0x00, 0x00, 0x10, 
            0x00, 0x00, 0x00, 0x10,
            0x08, 0x02, 0x00, 0x00, 
            0x00
        ));
    EXPECT_THAT(sRGB_seg.get_data_segment_bytes(),
        ElementsAre(
            0x00
        ));
};

TEST(MemorySegmentReadIn, InvalidLength) {
    ByteArray<13> bad_length {
        0xFF, 0xFF, 0xFF, 0xFF,
        0x00, 0x00, 0x00, 0x00,
        0x00,
        0x00, 0x00, 0x00, 0x00
    };

    MemorySegment memseg {};
    ASSERT_THROW(memseg.read_data_stream(bad_length, 0),
        std::out_of_range);

};
