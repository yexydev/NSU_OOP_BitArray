#include "BitArray.h"

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

namespace {
constexpr int kWordBits = std::numeric_limits<unsigned long>::digits;
}

TEST(BitArrayBitsTest, SetResetAndQueries) {
  BitArray bits(6, 0b000101UL);

  bits.set(1);
  EXPECT_EQ(bits.to_string(), "000111");

  bits.set(2, false);
  EXPECT_EQ(bits.to_string(), "000011");

  bits.reset(0);
  EXPECT_EQ(bits.to_string(), "000010");

  bits.set();
  EXPECT_EQ(bits.to_string(), "111111");
  EXPECT_TRUE(bits.any());
  EXPECT_FALSE(bits.none());
  EXPECT_EQ(bits.count(), 6);

  bits.reset();
  EXPECT_EQ(bits.to_string(), "000000");
  EXPECT_FALSE(bits.any());
  EXPECT_TRUE(bits.none());
  EXPECT_EQ(bits.count(), 0);

  BitArray empty;
  empty.set();
  EXPECT_TRUE(empty.empty());

  BitArray full_word(kWordBits, 0UL);
  full_word.set();
  EXPECT_EQ(full_word.count(), kWordBits);
}

TEST(BitArrayBitsTest, BoundsChecksThrowOutOfRange) {
  BitArray bits(6, 0UL);
  EXPECT_THROW(bits.set(-1), std::out_of_range);
  EXPECT_THROW(bits.set(6), std::out_of_range);
  EXPECT_THROW(bits.reset(-1), std::out_of_range);
  EXPECT_THROW(bits.reset(6), std::out_of_range);
  EXPECT_THROW(static_cast<void>(bits[-1]), std::out_of_range);
  EXPECT_THROW(static_cast<void>(bits[6]), std::out_of_range);
}
