#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "test_helpers.h"
#include "png_parse.h"
#include "memory_segment.h"

class PNGParser_MemorySegment_IntegrationSuite: public ::testing::Test {
protected:
    PNGParse parse {PNGParse::create(TestHelpers::real_png_bytes)};
};

TEST_F(PNGParser_MemorySegment_IntegrationSuite, ConfirmExpectedOrder) {
    const std::vector<MemorySegment>& segments {parse.get_memory_segments()};

    // First segment must be IHDR
    ASSERT_EQ(segments.begin()->get_ascii_identifier(), "IHDR");

    // Final segment must be IEND
    ASSERT_EQ((segments.end()-1)->get_ascii_identifier(), "IEND");

    // At least one IDAT segment must be present. If there are more than one,
    // they must all be contiguous.

    std::size_t idat_count {0};
    bool contiguous {false};

    for (std::size_t i = 1; i < segments.size() - 1; i++) {
        // Start at 1 to skip IHDR chunk and end before final chunk since that
        // should be IEND
        if (segments[i].get_ascii_identifier() == "IDAT") {
            if (idat_count == 0) {
                // First IDAT; mark contiguous
                contiguous = true;
                idat_count++;
            } else if (idat_count > 0 && !contiguous) {
                // IDAT count is incremented, but we encountered another
                // chunk before this IDAT
                FAIL() << "Non-contiguous IDAT chunk detected.";
            }
        } else {
            if (idat_count > 0 && contiguous) {
                contiguous = false;
            }
        }
    }
}