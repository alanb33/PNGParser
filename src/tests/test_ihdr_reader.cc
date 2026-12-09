#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ihdr_reader.h"
#include "memory_segment.h"
#include "test_helpers.h"

using ::testing::ElementsAre;

class IHDRTestSuite: public ::testing::Test {
protected:
    void SetUp() override {
        assorted_valid_ihdr.read_data_stream(
            TestHelpers::synthetic_ihdr_assorted_valid,
            0);
        assorted_data_bytes = IHDRReader::extract_data_bytes(
            assorted_valid_ihdr);
    }

    MemorySegment assorted_valid_ihdr {};
    ByteVector assorted_data_bytes {};
};

TEST_F(IHDRTestSuite, Good_ExtractDataBytes) {
    ASSERT_THAT(assorted_data_bytes,
        ElementsAre(
            0x10, 0x10, 0x10, 0x10,
            0x04, 0x05, 0x06, 0x07,
            0x08, 0x02, 0x02, 0x00,
            0x01
        ));
}

/*
TEST_F(IHDRTestSuite, Good_OptionsAreValid) {
    EXPECT_TRUE(IHDRReader::all_options_are_valid());
}
*/