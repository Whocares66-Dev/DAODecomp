#include "ECBase/ECDynArray.h"
#include "KDCreatureBranch.h"  // verified class header (tools/adopt.py)
// Both verified headers declare IKDNode; retain the branch header's base name.
#define IKDNode KDCreatureNodeHeaderBase
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)
#undef IKDNode
extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline void* operator new(unsigned int size, int) { return ::operator new(size); }


class CCArea {
public:
    int pad0[0x5B8 / 4];
    ECBase::ECDynArray<KDCreatureNode*> nodePools[2];
    unsigned int treeNodesUsed[2];

    IKDNode* AllocCreatureTreeNode(int type);
};

// FUNCTION: 0x00685A60
IKDNode* CCArea::AllocCreatureTreeNode(int type)
{
    ECBase::ECDynArray<KDCreatureNode*>& pool = nodePools[type];
    IKDNode* node;
    if (treeNodesUsed[type] < pool.size()) {
        node = reinterpret_cast<IKDNode*>((*pool.GetOrDefault(treeNodesUsed[type])));
    } else {
        KDCreatureNode* leaf = 0;
        KDCreatureBranch* branchNode = 0;
        switch (type) {
        case 0:
            leaf = new (0) KDCreatureNode();
            break;
        case 1:
            branchNode = new (0) KDCreatureBranch();
            break;
        default:
            return 0;
        }
        node = type == 0 ? reinterpret_cast<IKDNode*>(leaf) : branchNode;
        pool.push_back(reinterpret_cast<KDCreatureNode*>(node));
    }
    ++treeNodesUsed[type];
    return node;
}
