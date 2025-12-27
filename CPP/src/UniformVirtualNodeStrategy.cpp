#include "UniformVirtualNodeStrategy.h"

std::vector<size_t> UniformVirtualNodeStrategy::getReplicaIndices(const PhysicalNode& node) const
{
    std::vector<size_t> replicaIndices;
    size_t replicaCount = baseReplicaCount_ * node.getWeight();
    replicaIndices.reserve(replicaCount); // this is just to avoid unnecessarily vector reallocates.
    for(size_t i=0; i<replicaCount; i++)
    {
        replicaIndices.push_back(i); // can also use emplace_back, would be an overkill here
    }

    return replicaIndices;
}