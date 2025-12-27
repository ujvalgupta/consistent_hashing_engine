#include "HashRing.h"
#include "ConstDefs.h"
#include "VirtualNode.h"

#include <algorithm>

HashRing::HashRing(std::vector<VirtualNode>& vNodes) : virtualNodes_(std::move(vNodes))
{
    std::sort(virtualNodes_.begin(),virtualNodes_.end(),
                [](const VirtualNode& a,const VirtualNode& b){
                    return a.hashPosition < b.hashPosition;
                });
}

const PhysicalNode& HashRing::routeKey(constants::HashValue hashValue) const
{
    int leftIndex  = 0;
    int rightIndex = virtualNodes_.size()-1;
    const VirtualNode* tempNode = &virtualNodes_.front();
    bool nodeFound = false;
    while(leftIndex <= rightIndex)
    {
        int midIndex = (leftIndex + rightIndex) / 2;
        const VirtualNode& vNode = virtualNodes_.at(midIndex);
        if(vNode.hashPosition < hashValue)
        {
            leftIndex = midIndex + 1;
        }
        else if(vNode.hashPosition >= hashValue)
        {
            tempNode = &vNode;
            rightIndex = midIndex - 1;
            nodeFound = true;
        }
    }

    if (nodeFound == false)
    {
        tempNode = &virtualNodes_.front();
    }
    return *(tempNode->physicalNode);
}

bool HashRing::isEmpty() const
{
    if(virtualNodes_.size() == 0)
    {
        return true;
    }
    return false;
}

size_t HashRing::countNodes() const
{
    return virtualNodes_.size();
}

