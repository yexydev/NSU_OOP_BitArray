#pragma once

#include <limits>
#include <string>
#include <vector>

/**
 * @brief Dynamic-size bit array that stores bits compactly in machine words.
 *
 * Bit 0 corresponds to the least significant bit of the initial `unsigned long`
 * value, and bit `size() - 1` corresponds to the highest-index bit.
 */
class BitArray {
public:
    /**
     * @brief Constructs an empty bit array of size 0.
     */
    BitArray();

    /**
     * @brief Destroys the bit array and releases owned resources.
     */
    ~BitArray();

    /**
     * @brief Constructs a bit array storing `num_bits` bits.
     *
     * The first `min(num_bits, digits(unsigned long))` bits are initialized
     * from `value`; remaining higher-index bits are initialized to 0.
     *
     * @param num_bits Non-negative number of bits in the array.
     * @param value Initial bit pattern for the lowest bits.
     * @throws std::invalid_argument If `num_bits < 0`.
     */
    explicit BitArray(int num_bits, unsigned long value = 0);

    /**
     * @brief Constructs a copy of the bit array `b`.
     * @param b Source bit array to copy.
     */
    BitArray(const BitArray& b);

    /**
     * @brief Swaps contents of `*this` and `b`.
     * @param b Another bit array to swap with.
     */
    void swap(BitArray& b);

    /**
     * @brief Assigns a copy of `b` to `*this`.
     * @param b Source bit array to copy.
     * @return Reference to `*this`.
     */
    BitArray& operator=(const BitArray& b);

    /**
     * @brief Changes the size of the bit array to `num_bits`.
     *
     * If `num_bits > size()`, newly added bits are initialized to `value`.
     * If `num_bits < size()`, trailing bits are discarded.
     *
     * @param num_bits New non-negative number of bits.
     * @param value Value assigned to new bits when growing.
     * @throws std::invalid_argument If `num_bits < 0`.
     */
    void resize(int num_bits, bool value = false);

    /**
     * @brief Removes all bits from the array, setting `size()` to 0.
     */
    void clear();

    /**
     * @brief Appends a single bit to the end of the array.
     * @param bit Bit value to append at index `size()`.
     */
    void push_back(bool bit);

    /**
     * @brief Performs bitwise AND with `b` in place.
     *
     * Both arrays must have the same size.
     *
     * @param b Right-hand side bit array.
     * @return Reference to `*this`.
     * @throws std::invalid_argument If `size() != b.size()`.
     */
    BitArray& operator&=(const BitArray& b);

    /**
     * @brief Performs bitwise OR with `b` in place.
     *
     * Both arrays must have the same size.
     *
     * @param b Right-hand side bit array.
     * @return Reference to `*this`.
     * @throws std::invalid_argument If `size() != b.size()`.
     */
    BitArray& operator|=(const BitArray& b);

    /**
     * @brief Performs bitwise XOR with `b` in place.
     *
     * Both arrays must have the same size.
     *
     * @param b Right-hand side bit array.
     * @return Reference to `*this`.
     * @throws std::invalid_argument If `size() != b.size()`.
     */
    BitArray& operator^=(const BitArray& b);

    /**
     * @brief Shifts bits left (toward higher indices) by `n` positions in place.
     *
     * Vacated lower-index bits are filled with zeros; bits shifted past
     * `size() - 1` are discarded.
     *
     * @param n Non-negative shift count.
     * @return Reference to `*this`.
     * @throws std::invalid_argument If `n < 0`.
     */
    BitArray& operator<<=(int n);

    /**
     * @brief Shifts bits right (toward lower indices) by `n` positions in place.
     *
     * Vacated higher-index bits are filled with zeros; bits shifted below
     * index 0 are discarded.
     *
     * @param n Non-negative shift count.
     * @return Reference to `*this`.
     * @throws std::invalid_argument If `n < 0`.
     */
    BitArray& operator>>=(int n);

    /**
     * @brief Returns a copy of `*this` shifted left by `n` positions.
     * @param n Non-negative shift count.
     * @return Shifted bit array of the same size.
     * @throws std::invalid_argument If `n < 0`.
     */
    BitArray operator<<(int n) const;

    /**
     * @brief Returns a copy of `*this` shifted right by `n` positions.
     * @param n Non-negative shift count.
     * @return Shifted bit array of the same size.
     * @throws std::invalid_argument If `n < 0`.
     */
    BitArray operator>>(int n) const;

    /**
     * @brief Sets the bit at index `n` to `val`.
     * @param n Bit index in range `[0, size())`.
     * @param val New boolean value for the bit.
     * @return Reference to `*this`.
     * @throws std::out_of_range If `n < 0` or `n >= size()`.
     */
    BitArray& set(int n, bool val = true);

    /**
     * @brief Sets all bits in the array to `true` (1).
     * @return Reference to `*this`.
     */
    BitArray& set();

    /**
     * @brief Sets the bit at index `n` to `false` (0).
     * @param n Bit index in range `[0, size())`.
     * @return Reference to `*this`.
     * @throws std::out_of_range If `n < 0` or `n >= size()`.
     */
    BitArray& reset(int n);

    /**
     * @brief Sets all bits in the array to `false` (0).
     * @return Reference to `*this`.
     */
    BitArray& reset();

    /**
     * @brief Checks whether at least one bit in the array is `true`.
     * @return `true` if any bit is set; `false` otherwise (including when empty).
     */
    bool any() const;

    /**
     * @brief Checks whether all bits in the array are `false`.
     * @return `true` if no bits are set (including when empty); `false` otherwise.
     */
    bool none() const;

    /**
     * @brief Returns a bit array with all bits inverted.
     * @return New bit array of the same size with flipped bits.
     */
    BitArray operator~() const;

    /**
     * @brief Counts the number of bits set to `true` (1).
     * @return Number of 1-bits in the array.
     */
    int count() const;

    /**
     * @brief Returns the value of the bit at index `i`.
     * @param i Bit index in range `[0, size())`.
     * @return `true` if bit `i` is 1, `false` otherwise.
     * @throws std::out_of_range If `i < 0` or `i >= size()`.
     */
    bool operator[](int i) const;

    /**
     * @brief Returns the number of bits stored in the array.
     * @return Current array size in bits.
     */
    int size() const;

    /**
     * @brief Checks whether the array contains zero bits.
     * @return `true` if `size() == 0`, `false` otherwise.
     */
    bool empty() const;

    /**
     * @brief Returns a string representation of the array using `'0'` and `'1'`.
     *
     * Characters are ordered from the highest index (`size() - 1`) to index `0`.
     *
     * @return Binary string of length `size()`.
     */
    std::string to_string() const;

private:
    static constexpr int kBitsPerWord = std::numeric_limits<unsigned long>::digits;

    std::vector<unsigned long> words_;
    int num_bits_;
};

/**
 * @brief Checks if two bit arrays have the same size and identical bit values.
 * @param a First bit array.
 * @param b Second bit array.
 * @return `true` if `a` and `b` are equal, `false` otherwise.
 */
bool operator==(const BitArray& a, const BitArray& b);

/**
 * @brief Checks if two bit arrays differ in size or any bit value.
 * @param a First bit array.
 * @param b Second bit array.
 * @return `true` if `!(a == b)`, `false` otherwise.
 */
bool operator!=(const BitArray& a, const BitArray& b);

/**
 * @brief Returns the bitwise AND of two bit arrays of the same size.
 * @param b1 Left-hand side bit array.
 * @param b2 Right-hand side bit array.
 * @return New bit array equal to `b1 & b2`.
 * @throws std::invalid_argument If `b1.size() != b2.size()`.
 */
BitArray operator&(const BitArray& b1, const BitArray& b2);

/**
 * @brief Returns the bitwise OR of two bit arrays of the same size.
 * @param b1 Left-hand side bit array.
 * @param b2 Right-hand side bit array.
 * @return New bit array equal to `b1 | b2`.
 * @throws std::invalid_argument If `b1.size() != b2.size()`.
 */
BitArray operator|(const BitArray& b1, const BitArray& b2);

/**
 * @brief Returns the bitwise XOR of two bit arrays of the same size.
 * @param b1 Left-hand side bit array.
 * @param b2 Right-hand side bit array.
 * @return New bit array equal to `b1 ^ b2`.
 * @throws std::invalid_argument If `b1.size() != b2.size()`.
 */
BitArray operator^(const BitArray& b1, const BitArray& b2);
