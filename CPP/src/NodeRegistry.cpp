#include "NodeRegistry.h"
#include "HashFunction.h"

#include<cstddef>

NodeRegistry::NodeRegistry(const VirtualNodeStrategy& strategy) : strategy_(strategy)
{}

bool NodeRegistry::registerNode(PhysicalNode node)
{
    auto result = idToNodeMap_.insert({node.nodeId,node});
    return result.second;
}

bool NodeRegistry::unregisterNode(const constants::NodeId& nodeId)
{
    size_t result = idToNodeMap_.erase(nodeId);
    if(result == 1)
    {
        return true;
    }
    return false;
}

bool NodeRegistry::updateWeight(const constants::NodeId& nodeId, uint32_t newWeight)
{
    auto entry = idToNodeMap_.find(nodeId);
    if(entry != idToNodeMap_.end())
    {
        entry->second.setWeight(newWeight);
        return true;
    }
    return false;
}

void NodeRegistry::rebuildTopology()
{
    //delete all the previous virtual nodes
    virtualNodes_.clear();
    //generate virtual nodes again
    for(auto& [key,value] : idToNodeMap_)
    {
        materializeVirtualNodesFor(value);
    }
}

const std::vector<VirtualNode>& NodeRegistry::virtualNodes() const noexcept
{
    return virtualNodes_;
}

bool NodeRegistry::containsNode(const constants::NodeId& nodeId) const noexcept
{
    return idToNodeMap_.find(nodeId) != idToNodeMap_.end();
}

std::size_t NodeRegistry::physicalNodesCount() const noexcept
{
    return idToNodeMap_.size();
}

std::size_t NodeRegistry::virtualNodesCount() const noexcept
{
    return virtualNodes_.size();
}

void NodeRegistry::materializeVirtualNodesFor(const PhysicalNode& physicalNode)
{
    std::vector<size_t> replicaIndices = strategy_.getReplicaIndices(physicalNode);
    for(auto replicaIndex : replicaIndices)
    {
        std::string virtualNodeId =physicalNode.nodeId+":"+std::to_string(replicaIndex);
        constants::HashValue virtualHash = hashing::computeHash(virtualNodeId);
        virtualNodes_.push_back(VirtualNode{virtualHash,&physicalNode,virtualNodeId});
    }
}