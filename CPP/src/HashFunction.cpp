#include "HashFunction.h"

#include <functional>
#include <stdexcept>

// using FNV-1a algorithm for finding the hash
constants::HashValue computeHash(const std::string& input)
{
    // FNV-1a 64-bit constants
    constexpr constants::HashValue FNV_OFFSET_BASIS = 14695981039346656037ULL;
    constexpr constants::HashValue FNV_PRIME = 1099511628211ULL;

    constants::HashValue hash = FNV_OFFSET_BASIS;

    for (unsigned char c:input)
    {
        hash = hash ^ static_cast<constants::HashValue>(c);
        hash = hash * FNV_PRIME;
    }

    return hash;
}