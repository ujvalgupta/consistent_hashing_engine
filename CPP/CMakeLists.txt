cmake_minimum_required(VERSION 3.16)

project(ConsistentHashEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(consistent_hash_engine
    src/ConsistentHashEngine.cpp
    src/HashFunction.cpp
    src/HashRing.cpp
    src/NodeRegistry.cpp
    src/UniformVirtualNodeStrategy.cpp
)

target_include_directories(consistent_hash_engine
    PUBLIC include
)

target_compile_options(consistent_hash_engine PRIVATE
    -Wall -Wextra -Werror
)
