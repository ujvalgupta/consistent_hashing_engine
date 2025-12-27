#ifndef VIRTUAL_NODE_H
#define VIRTUAL_NODE_H

#include "ConstDefs.h"
#include "PhysicalNode.h"  

#include <string>
#include <cstdint>

//VirtualNode should own the virtual node related data but it should borrow the physical node reference and not own it
struct VirtualNode 
{
    constants::HashValue hashPosition;
    const PhysicalNode* physicalNode; // non-owning reference, keeping it NodeId will create a bunch of copies plus issue of stale duplicated identities. Its better to use reference of the PhysicalNode rather than physicalNodeId to avoid dangling pointer risk. PhysicalNode still has that dangling pointer risk but it is still controllable risk. We can enforce an invariant in NodeRegitry to ensure, "PhysicalNode stays in a stable storage and never moved while referenced."
    constants::NodeId virtualNodeId;

    explicit VirtualNode(
        constants::HashValue hashPosition, 
        const PhysicalNode* physicalNode,
        constants::NodeId virtualNodeId
    ) 
        : hashPosition(hashPosition), 
          physicalNode(physicalNode),
          virtualNodeId(virtualNodeId)
    {}
};

#endif