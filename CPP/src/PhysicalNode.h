#ifndef PHYSICAL_NODE_H
#define PHYSICAL_NODE_H

#include "ConstDefs.h"

#include <string>
#include <cstdint>

// This PhysicalNode should own the physical node related data and not borrow it.
struct PhysicalNode 
{
    
    public:
        // explicit shouldn't be just limited to single argument constructor
        explicit PhysicalNode (
            constants::NodeId nodeId,
            uint32_t weight,
            std::string metaData
        ) 
            : nodeId(nodeId),  
            metaData(metaData),
            weight(weight)
        {}

        void setWeight(size_t newWeight)
        {
            weight = newWeight;
        }
        uint32_t getWeight() const
        {
            return weight;
        }
        const constants::NodeId nodeId;
        const std::string metaData;

    private:
        uint32_t weight;
};

#endif