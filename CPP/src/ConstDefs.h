#ifndef CONSTDEFS_H
#define CONSTDEFS_H

#include <limits>
#include <cstdint>
#include <string>

namespace constants
{
    using HashValue = uint64_t;
    using NodeId = std::string;

    constexpr HashValue RING_START = 0;
    constexpr HashValue RING_END = std::numeric_limits<uint64_t>::max();
}


#endif