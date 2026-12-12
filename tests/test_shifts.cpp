#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

#include "BitArray.h"

namespace
{
constexpr int kWordBits = std::numeric_limits<unsigned long>::digits;
}

TEST( BitArrayShiftsTest, LeftShiftAcrossWordsAndBoundaries )
{
  BitArray bits( kWordBits * 2 + 10 );
  bits.set( 0 );
  bits.set( kWordBits - 1 );
  bits.set( kWordBits );
  bits.set( kWordBits * 2 + 5 );

  EXPECT_EQ( bits << 0, bits );

  BitArray shifted_3 = bits << 3;
  EXPECT_FALSE( shifted_3[0] );
  EXPECT_TRUE( shifted_3[3] );
  EXPECT_TRUE( shifted_3[kWordBits + 2] );
  EXPECT_TRUE( shifted_3[kWordBits + 3] );
  EXPECT_TRUE( shifted_3[kWordBits * 2 + 8] );
  EXPECT_EQ( shifted_3.count(), 4 );

  BitArray shifted_word = bits << kWordBits;
  EXPECT_FALSE( shifted_word[0] );
  EXPECT_TRUE( shifted_word[kWordBits] );
  EXPECT_TRUE( shifted_word[kWordBits * 2 - 1] );
  EXPECT_TRUE( shifted_word[kWordBits * 2] );
  EXPECT_EQ( shifted_word.count(), 3 );

  BitArray over_shifted = bits << bits.size();
  EXPECT_TRUE( over_shifted.none() );

  BitArray empty;
  EXPECT_TRUE( ( empty << 3 ).empty() );
  EXPECT_THROW( bits <<= -1, std::invalid_argument );
  EXPECT_THROW( static_cast<void>( bits << -1 ), std::invalid_argument );
}

TEST( BitArrayShiftsTest, RightShiftAcrossWordsAndBoundaries )
{
  BitArray bits( kWordBits * 2 + 10 );
  bits.set( 0 );
  bits.set( kWordBits - 1 );
  bits.set( kWordBits );
  bits.set( kWordBits * 2 + 5 );

  EXPECT_EQ( bits >> 0, bits );

  BitArray shifted_3 = bits >> 3;
  EXPECT_TRUE( shifted_3[kWordBits - 4] );
  EXPECT_TRUE( shifted_3[kWordBits - 3] );
  EXPECT_TRUE( shifted_3[kWordBits * 2 + 2] );
  EXPECT_EQ( shifted_3.count(), 3 );

  BitArray shifted_word = bits >> kWordBits;
  EXPECT_TRUE( shifted_word[0] );
  EXPECT_TRUE( shifted_word[kWordBits + 5] );
  EXPECT_EQ( shifted_word.count(), 2 );

  BitArray over_shifted = bits >> ( bits.size() + 5 );
  EXPECT_TRUE( over_shifted.none() );

  BitArray empty;
  EXPECT_TRUE( ( empty >> 3 ).empty() );
  EXPECT_THROW( bits >>= -2, std::invalid_argument );
  EXPECT_THROW( static_cast<void>( bits >> -2 ), std::invalid_argument );
}

TEST( BitArrayShiftsTest, WordAlignedSizesShifts )
{
  // 1. Массив размером ровно в 1 слово (64 бита) -> tail_bits == 0
  BitArray exact_one_word( kWordBits );
  exact_one_word.set( 0 );
  exact_one_word.set( 31 );
  exact_one_word.set( kWordBits - 1 );

  exact_one_word <<= 4;
  EXPECT_FALSE( exact_one_word[0] );
  EXPECT_TRUE( exact_one_word[4] );
  EXPECT_TRUE( exact_one_word[35] );
  EXPECT_FALSE( exact_one_word[kWordBits - 1] );  // старший бит ушёл за границу
  EXPECT_EQ( exact_one_word.count(), 2 );

  exact_one_word >>= 4;
  EXPECT_TRUE( exact_one_word[0] );
  EXPECT_TRUE( exact_one_word[31] );
  EXPECT_FALSE( exact_one_word[kWordBits - 1] );
  EXPECT_EQ( exact_one_word.count(), 2 );

  // 2. Массив размером ровно в 2 слова (128 бит) -> tail_bits == 0 и перенос
  // через стык слов
  BitArray exact_two_words( kWordBits * 2 );
  exact_two_words.set( kWordBits - 4 );
  exact_two_words.set( kWordBits * 2 - 1 );

  exact_two_words <<= 8;
  EXPECT_FALSE( exact_two_words[kWordBits - 4] );
  EXPECT_TRUE( exact_two_words[kWordBits + 4] );  // перешёл из 0-го слова в 1-е
  EXPECT_FALSE( exact_two_words[kWordBits * 2 - 1] );  // ушёл за границу
  EXPECT_EQ( exact_two_words.count(), 1 );

  exact_two_words >>= 8;
  EXPECT_TRUE(
      exact_two_words[kWordBits - 4] );  // вернулся обратно из 1-го слова в 0-е
  EXPECT_FALSE( exact_two_words[kWordBits + 4] );
  EXPECT_EQ( exact_two_words.count(), 1 );

  // 3. Сдвиги на 0 и на величину >= size()
  BitArray copy = exact_two_words;
  exact_two_words <<= 0;
  EXPECT_EQ( exact_two_words, copy );
  exact_two_words >>= 0;
  EXPECT_EQ( exact_two_words, copy );

  exact_one_word <<= kWordBits;
  EXPECT_TRUE( exact_one_word.none() );

  exact_two_words >>= ( kWordBits * 2 + 10 );
  EXPECT_TRUE( exact_two_words.none() );
}