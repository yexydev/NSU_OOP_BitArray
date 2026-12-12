#include "BitArray.h"

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

namespace {
constexpr int kWordBits = std::numeric_limits<unsigned long>::digits;
}

TEST(BitArrayConstructorsTest, DefaultConstructorCreatesEmptyArray) {
  BitArray bits;
  EXPECT_EQ(bits.size(), 0);
  EXPECT_TRUE(bits.empty());
  EXPECT_FALSE(bits.any());
  EXPECT_TRUE(bits.none());
  EXPECT_EQ(bits.count(), 0);
  EXPECT_EQ(bits.to_string(), "");
}

TEST(BitArrayConstructorsTest, ParamConstructorInitializesBitsAndMasksTail) {
  BitArray zero_bits(0, 0xFFUL);
  EXPECT_EQ(zero_bits.size(), 0);
  EXPECT_TRUE(zero_bits.empty());

  BitArray small(4, 0b11111010UL);
  ASSERT_EQ(small.size(), 4);
  EXPECT_EQ(small.to_string(), "1010");
  EXPECT_FALSE(small[0]);
  EXPECT_TRUE(small[1]);
  EXPECT_FALSE(small[2]);
  EXPECT_TRUE(small[3]);

  BitArray exact_word(kWordBits, 0b1011UL);
  ASSERT_EQ(exact_word.size(), kWordBits);
  EXPECT_EQ(exact_word.count(), 3);

  BitArray multi_word(kWordBits + 5, 0b1011UL);
  ASSERT_EQ(multi_word.size(), kWordBits + 5);
  EXPECT_TRUE(multi_word[0]);
  EXPECT_TRUE(multi_word[1]);
  EXPECT_FALSE(multi_word[2]);
  EXPECT_TRUE(multi_word[3]);
  EXPECT_FALSE(multi_word[kWordBits]);
  EXPECT_FALSE(multi_word[kWordBits + 4]);

  EXPECT_THROW(BitArray(-1), std::invalid_argument);
  EXPECT_THROW(BitArray(-10, 1UL), std::invalid_argument);
}

TEST(BitArrayConstructorsTest, CopyConstructorCreatesIndependentCopy) {
  BitArray original(6, 0b101100UL);
  BitArray copy(original);

  EXPECT_EQ(copy, original);

  copy.set(0, true);
  copy.reset(2);
  EXPECT_NE(copy, original);
  EXPECT_FALSE(original[0]);
  EXPECT_TRUE(original[2]);

  BitArray empty_orig;
  BitArray empty_copy(empty_orig);
  EXPECT_TRUE(empty_copy.empty());
}

TEST(BitArrayConstructorsTest, CopyAssignmentAndSelfAssignment) {
  BitArray a(6, 0b110010UL);
  BitArray b(3, 0b111UL);

  b = a;
  EXPECT_EQ(b, a);

  BitArray& ref = b;
  b = ref;
  EXPECT_EQ(b, a);

  BitArray empty;
  b = empty;
  EXPECT_TRUE(b.empty());
}

TEST(BitArrayConstructorsTest, SwapExchangesContents) {
  BitArray a(4, 0b1010UL);
  BitArray b(6, 0b001101UL);

  a.swap(b);

  EXPECT_EQ(a.size(), 6);
  EXPECT_EQ(a.to_string(), "001101");
  EXPECT_EQ(b.size(), 4);
  EXPECT_EQ(b.to_string(), "1010");
}
