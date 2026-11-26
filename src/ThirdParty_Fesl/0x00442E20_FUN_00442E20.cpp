#include <new>

extern int DAT_00AE5858;

struct TreePayload {
    int vtable;
    __int64 unk08;
    __int64 unk10;
    TreePayload(const TreePayload& other) throw()
        : vtable((int)&DAT_00AE5858), unk08(other.unk08), unk10(other.unk10) {}
};

struct FeslRBNode {
    FeslRBNode* left;
    FeslRBNode* right;
    FeslRBNode* parent;
    unsigned char color;
    unsigned char pad[3];
    TreePayload payload;
};

struct FeslTreeAllocator {
    void* FUN_0041CE80(unsigned size, int flags);
};

struct FeslTree {
    char pad[0x18];
    FeslTreeAllocator allocator;
    __forceinline FeslRBNode* DoCreateNode(const TreePayload& val) {
        FeslRBNode* node = (FeslRBNode*)allocator.FUN_0041CE80(sizeof(FeslRBNode), 0);
        new (&node->payload) TreePayload(val);
        return node;
    }
    FeslRBNode* FUN_00442E20(FeslRBNode* src, FeslRBNode* parent);
};

// Allocates and clones a single red-black tree node and its payload, attaching it to parent.
// FUNCTION: 0x00442E20
FeslRBNode* FeslTree::FUN_00442E20(FeslRBNode* src, FeslRBNode* parent) {
    FeslRBNode* node = DoCreateNode(src->payload);
    node->left = 0;
    node->right = 0;
    node->parent = parent;
    node->color = src->color;
    return node;
}
