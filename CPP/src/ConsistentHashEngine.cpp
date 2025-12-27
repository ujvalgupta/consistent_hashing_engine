#include "ConsistentHashEngine.h"
#include "UniformVirtualNodeStrategy.h"
#include "HashFunction.h"

#include <atomic>
#include <cassert>
#include <memory>
#include <utility>

// ----------------------------------
// Constructors
// ----------------------------------

ConsistentHashEngine::ConsistentHashEngine(
    std::unique_ptr<VirtualNodeStrategy> strategy)
    : vNodeStrategy_(std::move(strategy)),
      nodeRegistry_(*vNodeStrategy_),
      activeRing_(nullptr)
{
    assert(vNodeStrategy_ != nullptr);
}

ConsistentHashEngine::ConsistentHashEngine(size_t baseReplicaCount)
    : ConsistentHashEngine(
          std::make_unique<UniformVirtualNodeStrategy>(baseReplicaCount))
{
}

// ----------------------------------
// Cold path: topology mutation
// ----------------------------------

bool ConsistentHashEngine::addNode(PhysicalNode node)
{
    bool added = nodeRegistry_.registerNode(std::move(node));
    if (!added) {
        return false;
    }

    rebuildAndPublish();
    return true;
}

bool ConsistentHashEngine::removeNode(const constants::NodeId& nodeId)
{
    bool removed = nodeRegistry_.unregisterNode(nodeId);
    if (!removed) {
        return false;
    }

    rebuildAndPublish();
    return true;
}

bool ConsistentHashEngine::updateNodeWeight(
    const constants::NodeId& nodeId,
    uint32_t newWeight)
{
    bool updated = nodeRegistry_.updateWeight(nodeId, newWeight);
    if (!updated) {
        return false;
    }

    rebuildAndPublish();
    return true;
}

void ConsistentHashEngine::rebuild()
{
    rebuildAndPublish();
}

// ----------------------------------
// Hot path: routing
// ----------------------------------

const PhysicalNode& ConsistentHashEngine::routeKey(
    const std::string& key) const
{
    auto ring = activeRing_.load(std::memory_order_acquire);
    assert(ring != nullptr);

    constants::HashValue keyHash = hashing::computeHash(key);
    return ring->routeKey(keyHash);
}

// ----------------------------------
// Cold path: rebuild + publish
// ----------------------------------

void ConsistentHashEngine::rebuildAndPublish()
{
    // Rebuild derived state inside NodeRegistry
    nodeRegistry_.rebuildTopology();

    const auto& registryVNodes = nodeRegistry_.virtualNodes();
    assert(!registryVNodes.empty());

    // Snapshot copy (cold path, acceptable)
    std::vector<VirtualNode> snapshotVNodes(
        registryVNodes.begin(),
        registryVNodes.end()
    );

    auto newRing =
        std::make_shared<const HashRing>(snapshotVNodes);

    activeRing_.store(newRing, std::memory_order_release);
}
