extern "C" void __cdecl _invalid_parameter_noinfo();

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int size, int) { return operator_new(size); }

#include "KDCreatureNode.h"
// Verified KDCreatureBranch.h copied verbatim below, except its duplicate
// IKDNode definition is omitted so it can coexist with KDCreatureNode.h.


#include <string.h>

// IKDNode is supplied by the verified KDCreatureNode.h.
struct NodeMask8 {
    unsigned int v[8];
    __forceinline unsigned int& operator[](int i) { return v[i]; }
    __forceinline unsigned int* operator+(int i) { return v + i; }
};

class KDCreatureBranch : public IKDNode {
public:
    virtual ~KDCreatureBranch();  // slot 0, 0x0067E3F0
    virtual void vf04();  /* override slot 1, not yet matched */
    void GetSplit(int* outAxis, float* outSplit) const;
    KDCreatureBranch();
    NodeMask8* GetNodeMasks(NodeMask8* out, void* node);
    void GetNodeMasks(unsigned int* out, void* node);
    void Set(void* param_1, void* param_2, int param_3, float param_4);

    void* left;
    void* right;  // +0x8 own, 2 files
    float split;  // +0xC own, 3 files
    int axis;  // +0x10 own, 3 files; also: int32_t axis (structs.csv, 1 files)
    char pad_0014[0x4];  // +0x14 unproven
    unsigned int roomMask[8];
};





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
        node = pool.atOrDefault(treeNodesUsed[type]);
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
        node = type == 0 ? static_cast<IKDNode*>(leaf) : branchNode;
        pool.push_back(reinterpret_cast<KDCreatureNode*>(node));
    }
    ++treeNodesUsed[type];
    return node;
}
