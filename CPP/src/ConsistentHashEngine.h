#ifndef CONSISTENT_HASH_ENGINE_H
#define CONSISTENT_HASH_ENGINE_H

#include "ConstDefs.h"
#include "NodeRegistry.h"
#include "VirtualNodeStrategy.h"
#include "HashRing.h"
#include "PhysicalNode.h"

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>

class ConsistentHashEngine
{
public:
    // Primary constructor (policy injection)
    explicit ConsistentHashEngine(
        std::unique_ptr<VirtualNodeStrategy> strategy
    );

    // Convenience constructor (uniform strategy)
    explicit ConsistentHashEngine(size_t baseReplicaCount);

    // -------- Cold path --------
    bool addNode(PhysicalNode node);
    bool removeNode(const constants::NodeId& nodeId);
    bool updateNodeWeight(const constants::NodeId& nodeId,
                          uint32_t newWeight);

    // Optional batch rebuild trigger
    void rebuild();

    // -------- Hot path --------
    const PhysicalNode& routeKey(const std::string& key) const;

private:
    // ORDER MATTERS (initialization order!)
    std::unique_ptr<VirtualNodeStrategy> vNodeStrategy_;
    NodeRegistry nodeRegistry_;
    std::atomic<std::shared_ptr<const HashRing>> activeRing_;

private:
    void rebuildAndPublish();
};

#endif
