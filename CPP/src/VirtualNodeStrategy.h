#ifndef VIRTUAL_NODE_STRATEGY_H
#define VIRTUAL_NODE_STRATEGY_H

#include "PhysicalNode.h"

#include <vector>
#include <cstddef>

// Keeping it as an interface so it could be implemented by 
class VirtualNodeStrategy
{
    public:
        explicit VirtualNodeStrategy(size_t baseReplicaCount) : baseReplicaCount_(baseReplicaCount) {}

        virtual ~VirtualNodeStrategy() = default;
        virtual std::vector<size_t> getReplicaIndices(const PhysicalNode& node) const = 0;

    protected:
        size_t baseReplicaCount_;
};
#endif