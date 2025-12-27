#ifndef NODE_REGISTRY_H
#define NODE_REGISTRY_H

#include "ConstDefs.h"
#include "PhysicalNode.h"
#include "VirtualNode.h"
#include "VirtualNodeStrategy.h"
#include "HashFunction.h"

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>

// should own all the physical nodes. Virtual Nodes ownership should be transferred to NodeRegistry as it needs to be immutable.
class NodeRegistry
{
    public:
        explicit NodeRegistry(const VirtualNodeStrategy& strategy);
        bool registerNode(PhysicalNode node);
        bool unregisterNode(const constants::NodeId& nodeId);
        bool updateWeight(const constants::NodeId& nodeId, uint32_t newWeight);
        void rebuildTopology(); // takes you from authoritative inputs to derived state. Helpful in batch changes
        const std::vector<VirtualNode>& virtualNodes() const noexcept;// won't throw exception in any scenario
        bool containsNode(const constants::NodeId& nodeId) const noexcept;
        std::size_t physicalNodesCount() const noexcept;
        std::size_t virtualNodesCount() const noexcept;
    
    private:
        void materializeVirtualNodesFor(const PhysicalNode& node);
        const VirtualNodeStrategy& strategy_;
        std::unordered_map<constants::NodeId,PhysicalNode> idToNodeMap_;
        std::vector<VirtualNode> virtualNodes_;
};

#endif