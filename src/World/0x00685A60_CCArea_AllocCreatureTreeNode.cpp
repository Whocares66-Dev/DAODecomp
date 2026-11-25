#include "CCArea.h"
#include "KDCreatureNode.h"
#include "KDCreatureBranch.h"

// out of line (0x006F1340)
template<> void std::vector<IKDNode*>::push_back(IKDNode* const& value);

// SAMEUNIT: the two constructors' bodies are visible to AllocCreatureTreeNode (it has no unwind entry for its new
// expressions: the compiler knows they do not throw).
// FUNCTION: 0x0067B810
KDCreatureNode::KDCreatureNode()
{
    flags = 0;
    creature = 0;
    nextByX = 0;
    nextByY = 0;
}

// FUNCTION: 0x0067E3B0
KDCreatureBranch::KDCreatureBranch()
{
    split = 0.0f;
    left = 0;
    right = 0;
    axis = 0;
    roomMask[4] = 0;
    roomMask[5] = 0;
    roomMask[6] = 0;
    roomMask[7] = 0;
    roomMask[0] = 0;
    roomMask[1] = 0;
    roomMask[2] = 0;
    roomMask[3] = 0;
}

// FUNCTION: 0x00685A60
IKDNode* CCArea::AllocCreatureTreeNode(int type)
{
    ECBase::ECDynArray<IKDNode*>& pool = nodePools[type];
    IKDNode* node;
    if (treeNodesUsed[type] < pool.size()) {
        node = *pool.GetOrDefault(treeNodesUsed[type]);
    } else {
        KDCreatureNode* leaf = 0;
        KDCreatureBranch* branchNode = 0;
        switch (type) {
        case 0:
            leaf = new KDCreatureNode();
            break;
        case 1:
            branchNode = new KDCreatureBranch();
            break;
        default:
            return 0;
        }
        node = type == 0 ? static_cast<IKDNode*>(leaf) : branchNode;
        IKDNode* entry = node;  // pushed by address: node itself stays in a register
        pool.push_back(entry);
    }
    ++treeNodesUsed[type];
    return node;
}
