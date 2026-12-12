#include "BitArray.h"

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

namespace {
constexpr int kWordBits = std::numeric_limits<unsigned long>::digits;
}

TEST(BitArraySizeTest, ResizeHandlesGrowShrinkSameSizeZeroAndNegative) {
  BitArray bits(4, 0b1010UL);

  EXPECT_THROW(bits.resize(-1), std::invalid_argument);
  EXPECT_EQ(bits.to_string(), "1010");

  bits.resize(4, true);
  EXPECT_EQ(bits.to_string(), "1010");

  bits.resize(8, true);
  EXPECT_EQ(bits.size(), 8);
  EXPECT_EQ(bits.to_string(), "11111010");

  bits.resize(kWordBits + 10, true);
  EXPECT_EQ(bits.size(), kWordBits + 10);
  EXPECT_EQ(bits.count(), kWordBits + 8);

  bits.resize(3, false);
  EXPECT_EQ(bits.size(), 3);
  EXPECT_EQ(bits.to_string(), "010");

  bits.resize(6, false);
  EXPECT_EQ(bits.to_string(), "000010");

  bits.resize(0);
  EXPECT_TRUE(bits.empty());
  EXPECT_EQ(bits.size(), 0);
}

TEST(BitArraySizeTest, ClearAndPushBackWorkCorrectly) {
  BitArray bits;
  for (int i = 0; i < kWordBits + 5; ++i) {
    bits.push_back(i % 2 == 0);
  }

  ASSERT_EQ(bits.size(), kWordBits + 5);
  EXPECT_TRUE(bits[0]);
  EXPECT_FALSE(bits[1]);
  EXPECT_TRUE(bits[kWordBits]);
  EXPECT_TRUE(bits[kWordBits + 4]);

  bits.clear();
  EXPECT_TRUE(bits.empty());
  EXPECT_EQ(bits.size(), 0);
  EXPECT_EQ(bits.count(), 0);
  EXPECT_TRUE(bits.none());
}
