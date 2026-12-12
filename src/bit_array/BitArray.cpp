#include "BitArray.h"

#include <cstddef>
#include <stdexcept>

BitArray::BitArray() : num_bits_( 0 ) {}

BitArray::~BitArray() = default;

BitArray::BitArray( int num_bits, unsigned long value ) : num_bits_( num_bits )
{
  if ( num_bits < 0 )
  {
    throw std::invalid_argument( "BitArray size cannot be negative" );
  }

  if ( num_bits == 0 )
  {
    return;
  }

  // Деление с округлением вверх без риска переполнения int при больших
  // num_bits.
  int num_words = ( num_bits - 1 ) / kBitsPerWord + 1;
  words_.assign( num_words, 0UL );

  // Записываем начальное значение в первое слово.
  // Если массив короче одного слова, маской (1UL << num_bits) - 1 обнуляем
  // лишние старшие биты. При num_bits >= kBitsPerWord сдвиг 1UL << num_bits
  // делать нельзя (UB), поэтому копируем value целиком.
  if ( num_bits < kBitsPerWord )
  {
    unsigned long mask = ( 1UL << num_bits ) - 1;
    words_[0] = value & mask;
  }
  else
  {
    words_[0] = value;
  }
}

BitArray::BitArray( const BitArray& b )
    : num_bits_( b.num_bits_ ), words_( b.words_ )
{
}

BitArray& BitArray::operator=( const BitArray& b )
{
  if ( this == &b )
  {
    return *this;
  }

  // Сначала копируем вектор во временную переменную (если не хватит памяти,
  // *this не изменится).
  std::vector<unsigned long> new_words = b.words_;
  // Обмениваем буферы за O(1) без исключений и обновляем число бит; старый
  // буфер удалится сам.
  words_.swap( new_words );
  num_bits_ = b.num_bits_;
  return *this;
}

BitArray& BitArray::operator&=( const BitArray& b )
{
  if ( num_bits_ != b.num_bits_ )
  {
    throw std::invalid_argument(
        "BitArrays must have the same size for bitwise AND" );
  }

  for ( std::size_t i = 0; i < words_.size(); ++i )
  {
    words_[i] &= b.words_[i];
  }
  return *this;
}

BitArray& BitArray::operator|=( const BitArray& b )
{
  if ( num_bits_ != b.num_bits_ )
  {
    throw std::invalid_argument(
        "BitArrays must have the same size for bitwise OR" );
  }

  for ( std::size_t i = 0; i < words_.size(); ++i )
  {
    words_[i] |= b.words_[i];
  }
  return *this;
}

BitArray& BitArray::operator^=( const BitArray& b )
{
  if ( num_bits_ != b.num_bits_ )
  {
    throw std::invalid_argument(
        "BitArrays must have the same size for bitwise XOR" );
  }

  for ( std::size_t i = 0; i < words_.size(); ++i )
  {
    words_[i] ^= b.words_[i];
  }
  return *this;
}

BitArray BitArray::operator~() const
{
  BitArray result( *this );

  for ( std::size_t i = 0; i < result.words_.size(); ++i )
  {
    result.words_[i] = ~result.words_[i];
  }

  int tail_bits = num_bits_ % kBitsPerWord;
  if ( tail_bits > 0 )
  {
    unsigned long tail_mask = ( 1UL << tail_bits ) - 1;
    result.words_.back() &= tail_mask;
  }

  return result;
}

BitArray operator&( const BitArray& b1, const BitArray& b2 )
{
  BitArray result( b1 );
  result &= b2;
  return result;
}

BitArray operator|( const BitArray& b1, const BitArray& b2 )
{
  BitArray result( b1 );
  result |= b2;
  return result;
}

BitArray operator^( const BitArray& b1, const BitArray& b2 )
{
  BitArray result( b1 );
  result ^= b2;
  return result;
}

bool BitArray::operator[]( int i ) const
{
  if ( i < 0 || i >= num_bits_ )
  {
    throw std::out_of_range( "Bit index is out of range" );
  }

  int word_idx = i / kBitsPerWord;
  int bit_idx = i % kBitsPerWord;
  // Сдвигаем нужный бит на 0-ю позицию и маской & 1UL отбрасываем остальные
  // биты слова.
  return ( ( words_[word_idx] >> bit_idx ) & 1UL ) != 0;
}

bool operator==( const BitArray& a, const BitArray& b )
{
  if ( a.size() != b.size() )
  {
    return false;
  }

  for ( int i = 0; i < a.size(); ++i )
  {
    if ( a[i] != b[i] )
    {
      return false;
    }
  }
  return true;
}

bool operator!=( const BitArray& a, const BitArray& b ) { return !( a == b ); }

BitArray& BitArray::operator<<=( int n )
{
  if ( n < 0 )
  {
    throw std::invalid_argument( "Shift count cannot be negative" );
  }

  if ( n == 0 || num_bits_ == 0 )
  {
    return *this;
  }

  if ( n >= num_bits_ )
  {
    words_.assign( words_.size(), 0UL );
    return *this;
  }

  int word_shift = n / kBitsPerWord;
  int bit_shift = n % kBitsPerWord;

  // Двигаемся от старших слов к младшим, чтобы не затереть ещё не прочитанные
  // биты
  for ( int i = static_cast<int>( words_.size() ) - 1; i >= 0; --i )
  {
    unsigned long val = 0UL;
    if ( i - word_shift >= 0 )
    {
      val = words_[i - word_shift] << bit_shift;
      // Если сдвиг не кратен размеру слова, добираем старшие биты из
      // предыдущего слова
      if ( bit_shift > 0 && i - word_shift - 1 >= 0 )
      {
        val |= words_[i - word_shift - 1] >> ( kBitsPerWord - bit_shift );
      }
    }
    words_[i] = val;
  }

  // Зануляем лишние старшие биты в последнем слове, вышедшие за пределы
  // num_bits_
  int tail_bits = num_bits_ % kBitsPerWord;
  if ( tail_bits > 0 )
  {
    unsigned long tail_mask = ( 1UL << tail_bits ) - 1;
    words_.back() &= tail_mask;
  }

  return *this;
}

BitArray& BitArray::operator>>=( int n )
{
  if ( n < 0 )
  {
    throw std::invalid_argument( "Shift count cannot be negative" );
  }

  if ( n == 0 || num_bits_ == 0 )
  {
    return *this;
  }

  if ( n >= num_bits_ )
  {
    words_.assign( words_.size(), 0UL );
    return *this;
  }

  int word_shift = n / kBitsPerWord;
  int bit_shift = n % kBitsPerWord;
  int num_words = static_cast<int>( words_.size() );

  // Двигаемся от младших слов к старшим
  for ( int i = 0; i < num_words; ++i )
  {
    unsigned long val = 0UL;
    if ( i + word_shift < num_words )
    {
      val = words_[i + word_shift] >> bit_shift;
      // Добираем младшие биты из следующего слова
      if ( bit_shift > 0 && i + word_shift + 1 < num_words )
      {
        val |= words_[i + word_shift + 1] << ( kBitsPerWord - bit_shift );
      }
    }
    words_[i] = val;
  }

  return *this;
}

BitArray BitArray::operator<<( int n ) const
{
  BitArray result( *this );
  result <<= n;
  return result;
}

BitArray BitArray::operator>>( int n ) const
{
  BitArray result( *this );
  result >>= n;
  return result;
}

BitArray& BitArray::set( int n, bool val )
{
  if ( n < 0 || n >= num_bits_ )
  {
    throw std::out_of_range( "Bit index is out of range" );
  }

  int word_idx = n / kBitsPerWord;
  int bit_idx = n % kBitsPerWord;
  unsigned long mask = 1UL << bit_idx;

  if ( val )
  {
    words_[word_idx] |= mask;
  }
  else
  {
    words_[word_idx] &= ~mask;
  }

  return *this;
}

BitArray& BitArray::set()
{
  if ( num_bits_ == 0 )
  {
    return *this;
  }

  // Заполняем все слова единицами (~0UL — все биты равны 1)
  words_.assign( words_.size(), ~0UL );

  // Обнуляем неиспользуемые старшие биты в последнем слове
  int tail_bits = num_bits_ % kBitsPerWord;
  if ( tail_bits > 0 )
  {
    unsigned long tail_mask = ( 1UL << tail_bits ) - 1;
    words_.back() &= tail_mask;
  }

  return *this;
}

BitArray& BitArray::reset( int n ) { return set( n, false ); }

BitArray& BitArray::reset()
{
  words_.assign( words_.size(), 0UL );
  return *this;
}

void BitArray::resize( int num_bits, bool value )
{
  if ( num_bits < 0 )
  {
    throw std::invalid_argument( "BitArray size cannot be negative" );
  }

  if ( num_bits == num_bits_ )
  {
    return;
  }

  if ( num_bits == 0 )
  {
    clear();
    return;
  }

  int old_num_bits = num_bits_;
  int new_num_words = ( num_bits - 1 ) / kBitsPerWord + 1;
  words_.resize( new_num_words, 0UL );
  num_bits_ = num_bits;

  // Если массив увеличился и новые биты нужно заполнить единицами
  if ( num_bits > old_num_bits && value )
  {
    for ( int i = old_num_bits; i < num_bits; ++i )
    {
      set( i, true );
    }
  }

  // Если массив уменьшился (или вырос с value == false), чистим старший «хвост»
  int tail_bits = num_bits_ % kBitsPerWord;
  if ( tail_bits > 0 )
  {
    unsigned long tail_mask = ( 1UL << tail_bits ) - 1;
    words_.back() &= tail_mask;
  }
}

void BitArray::clear()
{
  words_.clear();
  num_bits_ = 0;
}

void BitArray::push_back( bool bit ) { resize( num_bits_ + 1, bit ); }

bool BitArray::any() const
{
  for ( std::size_t i = 0; i < words_.size(); ++i )
  {
    if ( words_[i] != 0UL )
    {
      return true;
    }
  }
  return false;
}

bool BitArray::none() const { return !any(); }

int BitArray::count() const
{
  int total = 0;
  for ( std::size_t i = 0; i < words_.size(); ++i )
  {
    unsigned long word = words_[i];
    while ( word != 0UL )
    {
      total += static_cast<int>( word & 1UL );
      word >>= 1;
    }
  }
  return total;
}

int BitArray::size() const { return num_bits_; }

bool BitArray::empty() const { return num_bits_ == 0; }

std::string BitArray::to_string() const
{
  std::string result;
  result.reserve( num_bits_ );

  for ( int i = num_bits_ - 1; i >= 0; --i )
  {
    result.push_back( ( *this )[i] ? '1' : '0' );
  }

  return result;
}

void BitArray::swap( BitArray& b )
{
  words_.swap( b.words_ );
  std::swap( num_bits_, b.num_bits_ );
}
