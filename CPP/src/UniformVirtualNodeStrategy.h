#ifndef UNIFORM_VIRTUAL_NODE_STRATEGY_H
#define UNIFORM_VIRTUAL_NODE_STRATEGY_H

#include "VirtualNodeStrategy.h"

class UniformVirtualNodeStrategy final : public VirtualNodeStrategy
{
    public:
    explicit UniformVirtualNodeStrategy(size_t baseReplicaCount) : VirtualNodeStrategy(baseReplicaCount) {}
    std::vector<size_t> getReplicaIndices(const PhysicalNode& node) const override;
    ~UniformVirtualNodeStrategy() override = default;
};

#endif