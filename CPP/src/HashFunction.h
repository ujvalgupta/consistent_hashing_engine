#ifndef HASH_FUNCTION_H
#define HASH_FUNCTION_H

#include "ConstDefs.h"

#include <string>

namespace hashing
{
    constants::HashValue computeHash(const std::string& input);
}

#endif