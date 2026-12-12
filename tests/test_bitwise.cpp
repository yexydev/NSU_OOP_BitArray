#include "BitArray.h"

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

namespace {
constexpr int kWordBits = std::numeric_limits<unsigned long>::digits;
}

TEST(BitArrayBitwiseTest, BitwiseOperatorsAndValidation) {
  BitArray a(8, 0b11001010UL);
  BitArray b(8, 0b10101100UL);

  EXPECT_EQ((a & b).to_string(), "10001000");
  EXPECT_EQ((a | b).to_string(), "11101110");
  EXPECT_EQ((a ^ b).to_string(), "01100110");
  EXPECT_EQ((~a).to_string(), "00110101");

  BitArray full_word(kWordBits, 0UL);
  EXPECT_EQ((~full_word).count(), kWordBits);

  BitArray empty;
  EXPECT_TRUE((~empty).empty());

  BitArray wrong_size(4, 0b1111UL);
  EXPECT_THROW(a &= wrong_size, std::invalid_argument);
  EXPECT_THROW(a |= wrong_size, std::invalid_argument);
  EXPECT_THROW(a ^= wrong_size, std::invalid_argument);
  EXPECT_THROW(static_cast<void>(a & wrong_size), std::invalid_argument);
  EXPECT_THROW(static_cast<void>(a | wrong_size), std::invalid_argument);
  EXPECT_THROW(static_cast<void>(a ^ wrong_size), std::invalid_argument);
}

TEST(BitArrayBitwiseTest, EqualityAndInequalityOperators) {
  BitArray a(6, 0b101010UL);
  BitArray b(6, 0b101010UL);
  BitArray c(6, 0b101011UL);
  BitArray d(7, 0b0101010UL);

  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a != b);
  EXPECT_FALSE(a == c);
  EXPECT_TRUE(a != c);
  EXPECT_FALSE(a == d);
  EXPECT_TRUE(a != d);
}
