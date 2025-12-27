#ifndef HASH_RING_H
#define HASH_RING_H

#include "VirtualNode.h"
#include "ConstDefs.h"

#include <map>
#include <cstddef>
#include <cstdint>
#include<vector>

// ordered look-up structure and has virtual nodes placed on the ring used for key --> node routing
class HashRing
{
    public:
        explicit HashRing(std::vector<VirtualNode>& vNodes);
        const PhysicalNode& routeKey(constants::HashValue hashValue) const;
        bool isEmpty() const;
        std::size_t countNodes() const;

    private:
        std::vector<VirtualNode> virtualNodes_;
};
#endif