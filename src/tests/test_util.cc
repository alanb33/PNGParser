#include <gtest/gtest.h>
#include "util.h"

TEST(UtilTests, ReadBEBytes) {
    const ByteArray<4> zero {0x00, 0x00, 0x00, 0x00};
    EXPECT_EQ(read_be_bytes(zero, 0), 0);

    const ByteArray<4> first {0x00, 0x00, 0x00, 0xFF};
    EXPECT_EQ(read_be_bytes(first, 0), 255);

    const ByteArray<4> second {0x00, 0x00, 0xFF, 0x00};
    EXPECT_EQ(read_be_bytes(second, 0), 65280); 

    const ByteArray<4> all {0xFF, 0xFF, 0xFF, 0xFF};
    EXPECT_EQ(read_be_bytes(all, 0), 4294967295);
}