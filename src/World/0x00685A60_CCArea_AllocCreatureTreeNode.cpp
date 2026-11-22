#include "KDCreatureBranch.h"  // verified class header (tools/adopt.py)
// Both verified headers declare IKDNode; retain the branch header's base name.
#define IKDNode KDCreatureNodeHeaderBase
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)
#undef IKDNode
extern "C" void __cdecl _invalid_parameter_noinfo();

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int size, int) { return operator_new(size); }

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }

    __forceinline T& operator[](unsigned int index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }

    __forceinline T& atOrDefault(unsigned int index) {
        if (index < size())
            return (*this)[index];
        return s_default;
    }

    void push_back(const T& value);
};
}

class CCArea {
public:
    int pad0[0x5B8 / 4];
    std::vector<KDCreatureNode*> nodePools[2];
    unsigned int treeNodesUsed[2];

    IKDNode* AllocCreatureTreeNode(int type);
};

// FUNCTION: 0x00685A60
IKDNode* CCArea::AllocCreatureTreeNode(int type)
{
    std::vector<KDCreatureNode*>& pool = nodePools[type];
    IKDNode* node;
    if (treeNodesUsed[type] < pool.size()) {
        node = reinterpret_cast<IKDNode*>(pool.atOrDefault(treeNodesUsed[type]));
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
