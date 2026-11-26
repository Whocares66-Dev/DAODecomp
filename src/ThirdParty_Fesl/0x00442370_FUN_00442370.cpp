#include <new>

extern int DAT_00AE5858;

struct FeslValue {
    int vtable;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    FeslValue(const FeslValue& other) throw()
        : vtable((int)&DAT_00AE5858), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10), unk14(other.unk14) {}
    bool FUN_004424F0(const FeslValue& other);
};

struct FeslRBNode {
    FeslRBNode* left;
    FeslRBNode* right;
    FeslRBNode* parent;
    unsigned char color;
    unsigned char pad[3];
    FeslValue value;
};

struct FeslTreeAllocator {
    void* FUN_0041CE80(unsigned size, int flags);
};

void __cdecl FUN_00421200(FeslRBNode* node, FeslRBNode* parent, void* head, int left);

struct FeslRBIterator {
    FeslRBNode* mpNode;
    FeslRBIterator(FeslRBNode* n) : mpNode(n) {}
};

struct FeslRBTree {
    int unk00;
    FeslRBNode* head;
    FeslRBNode* first;
    FeslRBNode* root;
    int unk10;
    int count;
    FeslTreeAllocator allocator;
    FeslRBIterator FUN_00442370(FeslRBNode* position, FeslValue* value, bool flag);
};

// Allocates and inserts a new red-black tree node at position, returning an iterator to it.
// FUNCTION: 0x00442370
FeslRBIterator FeslRBTree::FUN_00442370(FeslRBNode* position, FeslValue* value, bool flag)
{
    int insertLeft = (!flag && position != (FeslRBNode*)&head && !value->FUN_004424F0(position->value)) ? 1 : 0;
    FeslRBNode* node = (FeslRBNode*)allocator.FUN_0041CE80(sizeof(FeslRBNode), 0);
    new (&node->value) FeslValue(*value);
    FUN_00421200(node, position, &head, insertLeft);
    ++count;
    return FeslRBIterator(node);
}
