#pragma once

#include <vector>
#include <initializer_list>
#include <iostream>
#include <iomanip>
#include <string>

#include <stdint.h>

// Class definition and member function declarations.

class BigInt 
{
private:
    std::vector<uint32_t> m_data;

public:
    BigInt();
    BigInt(int64_t n);
    BigInt(std::initializer_list<uint32_t> data);
    BigInt(const BigInt& other);
    ~BigInt();

    static BigInt ofString(const char* str);
    static BigInt ofString(const std::string& str);

    static int64_t to_int(const BigInt&);
    static std::string to_string(BigInt);

    BigInt operator=(std::initializer_list<uint32_t> data);
    BigInt operator=(const BigInt& other);

    bool operator==(const BigInt& other) const;
    bool operator==(int64_t other) const;
    bool operator!=(const BigInt& other) const;
    bool operator!=(int64_t other) const;

    bool operator<(const BigInt& other) const;
    bool operator<(int64_t other) const;
    bool operator<=(const BigInt& other) const;
    bool operator<=(int64_t other) const;
    bool operator>(const BigInt& other) const;
    bool operator>(int64_t other) const;
    bool operator>=(const BigInt& other) const;
    bool operator>=(int64_t other) const;

    BigInt operator+() const;
    BigInt operator-() const;

    BigInt operator+(int64_t other) const;
    BigInt operator+(const BigInt& other) const;
    BigInt operator+=(int64_t other);
    BigInt operator+=(const BigInt& other);

    BigInt operator-(int64_t other) const;
    BigInt operator-(const BigInt& other) const;
    BigInt operator-=(int64_t other);
    BigInt operator-=(const BigInt& other);

    BigInt operator++();
    BigInt operator++(int dummy);
    BigInt operator--();
    BigInt operator--(int dummy);

    BigInt operator*(int64_t other) const;
    BigInt operator*(const BigInt& other) const;
    BigInt operator*=(int64_t other);
    BigInt operator*=(const BigInt& other);

    BigInt operator/(int64_t other) const;
    BigInt operator/(const BigInt& other) const;
    BigInt operator/=(int64_t other);
    BigInt operator/=(const BigInt& other);

    int64_t operator%(int64_t other) const;
    BigInt operator%(const BigInt& other) const;
    BigInt operator%=(int64_t other);
    BigInt operator%=(const BigInt& other);

    BigInt operator~() const;
    BigInt operator|(const BigInt& other) const;
    BigInt operator|=(const BigInt& other);
    BigInt operator&(const BigInt& other) const;
    BigInt operator&=(const BigInt& other);
    BigInt operator^(const BigInt& other) const;
    BigInt operator^=(const BigInt& other);
    
    BigInt operator<<(unsigned long long other) const;
    BigInt operator<<=(unsigned long long other);

    BigInt operator>>(unsigned long long other) const;
    BigInt operator>>=(unsigned long long other);

    static BigInt abs(const BigInt&);
    static BigInt pow(const BigInt& base, uint64_t exponent);
    static BigInt pow(const BigInt& base, const BigInt& exponent);
    static BigInt sqrt(const BigInt&);

    // Performs integer ```*this / d```, then stores the quotient in ```*this``` and returns the remaining.
    int64_t handDivision(int64_t d);
    // Performs integer ```*this / d```, then stores the quotient in ```*this``` and returns the remaining.
    BigInt handDivision(const BigInt& d);
    
    static BigInt gcd(const BigInt& a, const BigInt& b);
    static BigInt lcm(const BigInt& a, const BigInt& b);
    static BigInt modpow(const BigInt& base, int64_t exponent, const BigInt& mod);
    static BigInt modpow(const BigInt& base, const BigInt& exponent, const BigInt& mod);
    static BigInt modinvert(const BigInt& base, const BigInt& mod);
    static BigInt moddiv(const BigInt& dividend, const BigInt& divisor, const BigInt& mod);

    friend std::ostream& operator<<(std::ostream& stream, BigInt src);
    friend std::istream& operator>>(std::istream& stream, BigInt& dst);
};


// Member function definitions.

BigInt::BigInt() : m_data({0}) 
{}

BigInt::BigInt(int64_t n) : m_data({(uint32_t)n, (uint32_t)(n >> 32)}) 
{
    if(m_data.back() == 0)
        m_data.pop_back();
}

BigInt::BigInt(std::initializer_list<uint32_t> data) : m_data(data) 
{}

BigInt::BigInt(const BigInt& other) : m_data(other.m_data) 
{}

BigInt::~BigInt() 
{}

BigInt BigInt::ofString(const char* str) 
{
    if(str[0] == '-')
        throw std::invalid_argument("BigInt::ofString(const char*): Negative numbers are not implemented yet.");
    
    BigInt result = 0;
    
    for(size_t i = 0; str[i] != 0; i++) {
        result *= 10;

        char c = str[i];
        if(c < '0' || c > '9')
            throw std::invalid_argument("BigInt::ofString(const char*): Non digit character found in str.");

        result += c - '0';
    }

    return result;
}

BigInt BigInt::ofString(const std::string &str) 
{
    return ofString(str.c_str());
}

int64_t BigInt::to_int(const BigInt &bigint) 
{
    return (
        bigint.m_data.size() > 1 ?
        (uint64_t) bigint.m_data.at(1) << 32 | bigint.m_data.at(0) :
        bigint.m_data.at(0)
    );
}

std::string BigInt::to_string(BigInt src) 
{
    std::string result = "";
    if(src == 0)
        result = "0";
    else {
        while(src != 0) {
            result = std::to_string(src.handDivision(10)) + result;
        }
    }
    return result;
}

BigInt BigInt::operator=(std::initializer_list<uint32_t> data) 
{
    m_data = data;
    return *this;
}

BigInt BigInt::operator=(const BigInt &other) 
{
    m_data = other.m_data;
    return *this;
}

bool BigInt::operator==(const BigInt& other) const 
{
    return m_data == other.m_data;
}

bool BigInt::operator==(int64_t other) const 
{
    switch (m_data.size()) {
        case 1:
        return (uint32_t)other == m_data.at(0);
        
        case 2:
        return (uint32_t)other == m_data.at(0) && (uint32_t)(other >> 32) == m_data.at(1);
        
        default:
        return false;
    }
}

bool BigInt::operator!=(const BigInt& other) const 
{
    return m_data == other.m_data;
}

bool BigInt::operator!=(int64_t other) const 
{
    return !operator==(other);
}

bool BigInt::operator<(const BigInt& other) const 
{
    if(m_data.size() != other.m_data.size())
        return m_data.size() < other.m_data.size();
    else {
        for(int64_t i = m_data.size() - 1; i >= 0; i--) 
            if(m_data.at(i) != other.m_data.at(i))
                return m_data.at(i) < other.m_data.at(i);
        
        return false;
    }
}

bool BigInt::operator<(int64_t other) const 
{
    switch (m_data.size()) {
        case 1:
            if(other >= ((int64_t)1)<<32)
                return true;
            else
                return m_data.at(0) < other;
        
        case 2:
            if(m_data.at(1) != other >> 32)
                return m_data.at(1) < other >> 32;
            else
                return m_data.at(0) < (other & 0xffffffff);
        
        default:
            return false;
    }
}

bool BigInt::operator<=(const BigInt& other) const 
{
    if(m_data.size() != other.m_data.size())
        return m_data.size() < other.m_data.size();
    else {
        for(int64_t i = m_data.size() - 1; i >= 0; i--) 
            if(m_data.at(i) != other.m_data.at(i))
                return m_data.at(i) < other.m_data.at(i);
        
        return true;
    }
}

bool BigInt::operator<=(int64_t other) const 
{
    switch (m_data.size()) {
        case 1:
            if(other >= ((int64_t)1)<<32)
                return true;
            else
                return m_data.at(0) <= other;
        
        case 2:
            if(m_data.at(1) != other >> 32)
                return m_data.at(1) < other >> 32;
            else
                return m_data.at(0) <= (other & 0xffffffff);
        
        default:
            return false;
    }
}

bool BigInt::operator>(const BigInt &other) const 
{
    return !operator<=(other);
}

bool BigInt::operator>(int64_t other) const 
{
    return !operator<=(other);
}

bool BigInt::operator>=(const BigInt &other) const 
{
    return !operator<(other);
}

bool BigInt::operator>=(int64_t other) const 
{
    return !operator<(other);
}

BigInt BigInt::operator+() const 
{
    return *this;
}

BigInt BigInt::operator-() const 
{
    throw std::runtime_error("BigInt::operator-() is not implemented yet.");

    return BigInt();
}

BigInt BigInt::operator+(int64_t other) const 
{
    BigInt result = *this;
    result += other;
    
    return result;
}

BigInt BigInt::operator+(const BigInt &other) const 
{
    BigInt result = *this;
    result += other;
    
    return result;
}

BigInt BigInt::operator+=(int64_t other) 
{
    if(m_data.size() < 2) {
        m_data.emplace_back(0);
    }
    

    // lower half of other
    
    int64_t result = m_data.at(0) + (other & 0xffffffff);
    m_data.at(0) = result;

    result >>= 32;
    for(size_t i = 1; result != 0; i++) {
        if(m_data.size() <= i)
            m_data.push_back(0);
        result += m_data.at(i);
        m_data.at(i) = result;
        result >>= 32;
    }

    
    // higher half of other
    
    other >>= 32;
    
    result = m_data.at(1) + other;
    m_data.at(1) = result;

    result >>= 32;
    for(size_t i = 2; result != 0; i++) {
        if(m_data.size() <= i)
            m_data.push_back(0);
        result += m_data.at(i);
        m_data.at(i) = result;
        result >>= 32;
    }
    
    if(m_data.back() == 0 && m_data.size() > 1)
        m_data.pop_back();
    
    return *this;
}

BigInt BigInt::operator+=(const BigInt &other) 
{
    for(int64_t i = other.m_data.size() - m_data.size(); i > 0; i--)
        m_data.emplace_back(0);
    
    for(size_t i = 0; i < m_data.size() && i < other.m_data.size(); i++) {
        int64_t result = (uint64_t)m_data.at(i) + other.m_data.at(i);
        
        m_data.at(i) = result;

        result >>= 32;
        for(size_t j = i + 1; result > 0; j++) {
            if(m_data.size() <= j)
                m_data.push_back(0);
            
            result += m_data.at(j);
            m_data.at(j) = result;
            result >>= 32;
        }
    }
    
    if(m_data.back() == 0)
        m_data.pop_back();
    
    return *this;
}

BigInt BigInt::operator-(int64_t other) const 
{
    BigInt return_value = *this;
    return_value -= other;
    return return_value;
}

BigInt BigInt::operator-(const BigInt &other) const 
{
    BigInt return_value = *this;
    return_value -= other;
    return return_value;
}

BigInt BigInt::operator-=(int64_t other) 
{
    if(*this <= other){
        *this = 0;
        return *this;
    }

    while(m_data.size() < 3)
        m_data.push_back(0);

    // Lower half
    
    int64_t digit = m_data.at(0);
    if(digit < (other & 0xffffffff))
        digit += 0x100000000;

    m_data.at(0) = digit - (other & 0xffffffff);

    other >>= 32;
    other += digit >> 32;

    // Higher half

    digit = m_data.at(1);
    if(digit < (other & 0xffffffff))
        digit += 0x100000000;

    m_data.at(1) = digit - (other & 0xffffffff);

    other >>= 32;
    other += digit >> 32;

    m_data.at(2) -= other;

    while(m_data.back() == 0 && m_data.size() > 1)
        m_data.pop_back();

    return *this;
}

BigInt BigInt::operator-=(const BigInt &other) 
{
    if(*this <= other){
        *this = 0;
        return *this;
    }

    int64_t down_digit = other.m_data.front();
    size_t i = 0;
    for(; i < other.m_data.size() - 1; i++) {
        int64_t up_digit = m_data.at(i);
        if(up_digit < down_digit)
            up_digit += 0x100000000;
        
        m_data.at(i) = up_digit - down_digit;

        down_digit = other.m_data.at(i+1) + (down_digit >> 32);
    }

    {   // Last iteration is different
        int64_t up_digit = m_data.at(i);
        if(up_digit < down_digit)
            up_digit += 0x100000000;
        
        m_data.at(i) = up_digit - down_digit;

        down_digit = (down_digit >> 32);
    }

    if(down_digit > 0)                          // If down_digit == 0, m_data.size() is greater than other.m_data.size()
        m_data.at(i+1) -= down_digit >> 32;

    while(m_data.back() == 0)
        m_data.pop_back();

    return *this;
}

BigInt BigInt::operator++() 
{
    *this += 1;
    return *this;
}

BigInt BigInt::operator++(int dummy) 
{
    BigInt return_value(*this);
    *this += 1;
    return return_value;
}

BigInt BigInt::operator--() 
{
    return *this -= 1;
}

BigInt BigInt::operator--(int dummy) 
{
    BigInt return_value = *this;
    (*this)--;
    return return_value;
}

BigInt BigInt::operator*(int64_t other) const 
{
    BigInt accumulator = 0;

    for(int i = 0; i < 64; i++) {
        if(other & 1)
            accumulator += *this << i;

        other >>= 1;
    }

    if(accumulator.m_data.empty())
        accumulator.m_data.push_back(0);

    return accumulator;
}

BigInt BigInt::operator*(const BigInt &other) const 
{
    BigInt accumulator = 0;

    for(size_t block_idx = 0; block_idx < other.m_data.size(); block_idx++) {
        int32_t block = other.m_data.at(block_idx);

        for(int i = 0; i < 32; i++) {
            if(block & 1) 
                accumulator += *this << (block_idx * 32 + i);

            block >>= 1;
        }
    }

    return accumulator;
}

BigInt BigInt::operator*=(int64_t other) 
{
    *this = *this * other;
    return *this;
}

BigInt BigInt::operator*=(const BigInt& other) 
{
    *this = *this * other;
    return *this;
}

BigInt BigInt::operator/(int64_t other) const 
{
    BigInt return_value = *this;
    return_value.handDivision(other);
    return return_value;
}

BigInt BigInt::operator/(const BigInt &other) const 
{
    BigInt return_value = *this;
    return_value.handDivision(other);
    return return_value;
}

BigInt BigInt::operator/=(int64_t other) 
{
    this->handDivision(other);
    return *this;
}

BigInt BigInt::operator/=(const BigInt &other) 
{
    this->handDivision(other);
    return *this;
}

int64_t BigInt::operator%(int64_t other) const 
{
    BigInt return_value = *this;
    return return_value.handDivision(other);
}

BigInt BigInt::operator%(const BigInt &other) const 
{
    BigInt return_value = *this;
    return return_value.handDivision(other);
}

BigInt BigInt::operator%=(int64_t other) 
{
    *this = handDivision(other);
    return *this;
}

BigInt BigInt::operator%=(const BigInt &other) 
{
    *this = handDivision(other);
    return *this;
}

BigInt BigInt::operator~() const 
{
    BigInt return_value = *this;
    for(uint32_t& n : return_value.m_data)
        n = ~n;

    return return_value;
}

BigInt BigInt::operator|(const BigInt &other) const 
{
    BigInt return_value = *this;

    return return_value |= other;
}

BigInt BigInt::operator|=(const BigInt &other) 
{
    while(this->m_data.size() < other.m_data.size())
        this->m_data.push_back(0);

    for(size_t i = 0; i < other.m_data.size(); i++)
        this->m_data.at(i) |= other.m_data.at(i);

    return *this;
}

BigInt BigInt::operator&(const BigInt &other) const 
{
    BigInt return_value = *this;

    return return_value &= other;
}

BigInt BigInt::operator&=(const BigInt &other) 
{
    size_t i;

    for(i = 0; i < m_data.size() && i < other.m_data.size(); i++) 
        this->m_data.at(i) &= other.m_data.at(i);

    while(i < m_data.size())
        m_data.pop_back();

    return *this;
}

BigInt BigInt::operator^(const BigInt &other) const 
{
    BigInt return_value = *this;

    return return_value ^= other;
}

BigInt BigInt::operator^=(const BigInt &other) 
{
    while(this->m_data.size() < other.m_data.size())
        this->m_data.push_back(0);

    for(size_t i = 0; i < other.m_data.size(); i++) 
        this->m_data.at(i) ^= other.m_data.at(i);

    while(m_data.back() == 0 && m_data.size() > 1)
        m_data.pop_back();

    return *this;
}

BigInt BigInt::operator<<(unsigned long long other) const 
{
    BigInt res = *this;
    res <<= other;
    return res;
}

BigInt BigInt::operator<<=(unsigned long long other) 
{
    int unit_shifts = other & 0x1f;                        // other & 0x1f == other % 32
    unsigned long long block_shifts = other >> 5;          // other >> 5 == other / 32
    size_t old_m_data_size = m_data.size();

    // Phase 1: Shift the individual shifts.

    if(unit_shifts != 0) {
        m_data.push_back(0);
    
        for(int64_t i = old_m_data_size - 1; i >= 0; i--) {
            uint64_t shift_result = (uint64_t)m_data.at(i) << unit_shifts;

            m_data.at(i) = shift_result;
            m_data.at(i + 1) += shift_result >> 32;
        }

        if(m_data.back() == 0)
            m_data.pop_back();
    }

    // Phase 2: Shift the blocks.

    if(block_shifts != 0) {
        old_m_data_size = m_data.size();
        m_data.resize(block_shifts + old_m_data_size, 0);
    
        for(int64_t i = old_m_data_size - 1; i >= 0; i--) {
            m_data.at(block_shifts + i) = m_data.at(i);
            m_data.at(i) = 0;
        }

        while(m_data.back() == 0 && m_data.size() > 1)
            m_data.pop_back();
    }

    return BigInt();
}

BigInt BigInt::operator>>(unsigned long long other) const 
{
    BigInt res = *this;
    res <<= other;
    return res;
}

BigInt BigInt::operator>>=(unsigned long long other) 
{
    const int unit_shifts = other & 0x1f;                   // unit_shifts = other % 32
    const unsigned long long block_shifts = other >> 5;     // unit_shifts = other / 32

    if(unit_shifts != 0) {
        m_data.front() >>= unit_shifts;
        
        if(m_data.size() > 1) {
            for(size_t i = 1; i < m_data.size(); i++) {
                uint64_t shift_result = (uint64_t)m_data.at(i) << (32 - unit_shifts);
                
                m_data.at(i) = shift_result >> 32;
                m_data.at(i - 1) |= shift_result;
            }
            
            if(m_data.back() == 0) m_data.pop_back();
        }
    }

    if(block_shifts != 0) {
        size_t i;
        for(i = 0; i < m_data.size() - block_shifts; i++) {
            m_data.at(i) = m_data.at(i + block_shifts);
            m_data.at(i + block_shifts) = 0;
        }
        for(; i < m_data.size(); i++) {
            m_data.at(i) = 0;
        }

        while(m_data.back() == 0 && m_data.size() > 1)
            m_data.pop_back();
    }
        
    return *this;
}

BigInt BigInt::abs(const BigInt &) 
{
    throw std::runtime_error("BigInt::abs(const BigInt &) is not implemented yet.");
    return BigInt();
}

BigInt BigInt::pow(const BigInt &base, uint64_t exponent) 
{
    /* Algorithm based in successive squares */
    
    if(exponent == 0)
        return 1;

    BigInt result(1);
    int remaining_shifts = 64;

    while((int64_t)exponent > 0) {
        exponent <<= 1;
        remaining_shifts--;
    }

    while(remaining_shifts) {
        result *= result;                   // Square

        if(exponent & 0x8000000000000000)   // Multiply
            result *= base;

        exponent <<= 1;
        remaining_shifts--;
    }

    return result;
}

BigInt BigInt::pow(const BigInt &base, const BigInt &exponent) 
{
    BigInt result = 1;

    {   // First iteration
        int32_t digit = exponent.m_data.back();
        int remaining_shifts = 32;

        // Discard left trailing zeroes
        while(digit >= 0) {
            digit <<= 1;
            remaining_shifts--;
        }

        while(remaining_shifts) {
            result *= result;

            if(digit & 0x80000000) {
                result *= base;
            }

            digit <<= 1;
            remaining_shifts--;
        }
    }

    // Remaining iterations
    if(exponent.m_data.size() >= 2) 
        for(int64_t i = exponent.m_data.size() - 2; i >= 0; i--) {
            int32_t digit = exponent.m_data.at(i);
            int remaining_shifts = 32;

            while(remaining_shifts) {
                result *= result;

                if(digit & 0x80000000) {
                    result *= base;
                }

                digit <<= 1;
                remaining_shifts--;
            }
        }

    return result;
}

BigInt BigInt::sqrt(const BigInt & src) 
{
    // Implementation of Microchip's fast integer square root algorithm.
    BigInt result = 0, mask = 0x80000000;
    
    while(result.m_data.size() < src.m_data.size() / 2 + src.m_data.size() % 2) {
        result.m_data.push_back(0);
        mask <<= 32;
    }

    for(; mask > 0; mask >>= 1) {
        result |= mask;             // set bit

        if(result * result > src) {
            result ^= mask;         // reset previously setted bit
        }
    }

    while(result.m_data.back() == 0 && result.m_data.size() > 1)
        result.m_data.pop_back();
    
    return result;
}

int64_t BigInt::handDivision(int64_t d) 
{
    BigInt remaining = handDivision(BigInt(d));

    return remaining.m_data.size() >= 2 ?
        ((int64_t)remaining.m_data.at(1) << 32) | remaining.m_data.back() :
        remaining.m_data.back();
}

BigInt BigInt::handDivision(const BigInt &d) 
{

    // *this = *this / d
    // return *this % d

    if(d == 0)
        throw std::invalid_argument("BigInt::handDivision: Cannot divide by zero.");

    // Implementation of school algorithm
    
    BigInt remaining = 0, quotient = 0;

    for(int64_t i = m_data.size() - 1; i >= 0; i--) {
        remaining <<= 32;
        remaining += m_data.at(i);
        
        if(remaining < d) {
            quotient.m_data.insert(quotient.m_data.begin(), 0);
            continue;
        }

        int64_t higher_digit = remaining.m_data.size() > d.m_data.size() ?
            ((int64_t)remaining.m_data.back() << 32) +
                remaining.m_data.at(remaining.m_data.size() - 2) :
            remaining.m_data.back();

        // Guess digit:
        quotient.m_data.insert(quotient.m_data.begin(), higher_digit / d.m_data.back());

        // Multiply guessed digit by d:
        BigInt subtrahend = d * quotient.m_data.front();

        // If product is greater than partial remaining, guess is wrong.
        // Decrease digit and repeat:
        if(subtrahend > remaining) {
            quotient.m_data.back()--;
            subtrahend = d * quotient.m_data.back();
        }

        remaining -= subtrahend;
    }

    while(quotient.m_data.back() == 0 && quotient.m_data.size() > 1)
        quotient.m_data.pop_back();

    while(remaining.m_data.back() == 0 && remaining.m_data.size() > 1)
        remaining.m_data.pop_back();

    *this = quotient;
    return remaining;
}

BigInt BigInt::gcd(const BigInt &a, const BigInt &b) 
{
    BigInt internal_a, internal_b;

    if(a >= b) {
        internal_a = a;
        internal_b = b;
    }
    else {
        internal_a = b;
        internal_b = a;
    }

    BigInt remaining = internal_a % internal_b;
    
    while(remaining != 0) {
        internal_a = internal_b;
        internal_b = remaining;

        remaining = internal_a % internal_b;
    }

    return internal_b;
}

BigInt BigInt::lcm(const BigInt &a, const BigInt &b) 
{
    return (a * b) / BigInt::gcd(a, b);
}

BigInt BigInt::modpow(const BigInt &base, int64_t exponent, const BigInt &mod) 
{
    if(exponent < 0) {
        BigInt negative_exponent = mod - (-exponent);
        return BigInt::modpow(base, negative_exponent, mod);
    }
    // else...

    BigInt result = 1;
    int remaining_shifts = 64;

    while(exponent > 0) {
        exponent <<= 1;
        remaining_shifts--;
    }

    for(; remaining_shifts; remaining_shifts--) {
        result *= result;
        result %= mod;

        if(exponent & 0x8000000000000000) {
            result *= base;
            result %= mod;
        }

        exponent <<= 1;
    }

    return result;
}

BigInt BigInt::modpow(const BigInt &base, const BigInt &exponent, const BigInt &mod) 
{
    BigInt result = 1;

    {   // First iteration
        int32_t digit = exponent.m_data.back();
        int remaining_shifts = 32;

        // Discard left trailing zeroes
        while(digit >= 0) {
            digit <<= 1;
            remaining_shifts--;
        }

        while(remaining_shifts) {
            result *= result;
            result %= mod;

            if(digit & 0x80000000) {
                result *= base;
                result %= mod;
            }

            digit <<= 1;
            remaining_shifts--;
        }
    }

    // Remaining iterations
    if(exponent.m_data.size() >= 2) 
        for(int64_t i = exponent.m_data.size() - 2; i >= 0; i--) {
            int32_t digit = exponent.m_data.at(i);
            int remaining_shifts = 32;

            while(remaining_shifts) {
                result *= result;
                result %= mod;

                if(digit & 0x80000000) {
                    result *= base;
                    result %= mod;
                }

                digit <<= 1;
                remaining_shifts--;
            }
        }

    return result;
}

BigInt BigInt::modinvert(const BigInt &base, const BigInt &mod) 
{
    return modpow(base, -2, mod);
}

BigInt BigInt::moddiv(const BigInt &dividend, const BigInt &divisor, const BigInt &mod) 
{
    return dividend * BigInt::modinvert(divisor, mod) % mod;
}

std::ostream& operator<<(std::ostream& stream, BigInt src) 
{
#ifdef BIGINT_DEBUG
    for(int i : src.m_data) 
        stream << std::setbase(16) << "0x" << i << ", ";
    stream << std::setbase(10);
#else
    if(src == 0)
        stream << "0";
    else {
        std::string s = "";
        while(src != 0) {
            s = std::to_string(src.handDivision(10)) + s;
        }
        stream << s;
    }
#endif
    
    return stream;
}

std::istream &operator>>(std::istream &stream, BigInt &dst) 
{
    std::string str;
    stream >> str;

    dst = BigInt::ofString(str);

    return stream;
}
