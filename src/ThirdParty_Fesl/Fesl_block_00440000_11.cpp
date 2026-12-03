// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
namespace Physics
{
struct Fesl44011MemoryReadStream
{
    void vfunction8(const Fesl44011MemoryReadStream *);
};
} // namespace Physics
struct Fesl44011Node
{
    Fesl44011Node *left;
    Fesl44011Node *right;
    Fesl44011Node *parent;
    int color;
    __forceinline Fesl44011Node()
    {
        memset(this, 0, sizeof(*this));
    }
};
__forceinline Fesl44011Node *minNode(Fesl44011Node *p)
{
    while (p->left)
        p = p->left;
    return p;
}
__forceinline Fesl44011Node *maxNode(Fesl44011Node *p)
{
    while (p->right)
        p = p->right;
    return p;
}
struct FeslTree
{
    int unk0;
    Fesl44011Node head;
    int count;
    Physics::Fesl44011MemoryReadStream stream;
    Fesl44011Node *FUN_00442EE0(Fesl44011Node *, Fesl44011Node *);
    FeslTree(const FeslTree &);
};

// From src/ThirdParty_Fesl/0x004434C0_FUN_004434C0.cpp
// Copies the tree and its associated stream state.
// FUNCTION: 0x004434C0
FeslTree::FeslTree(const FeslTree &otherRef)
{
    const FeslTree *other = &otherRef;
    count = 0;
    stream.vfunction8(&other->stream);
    head.left = &head;
    head.right = &head;
    head.parent = 0;
    *(char *)&head.color = 0;
    count = 0;
    if (other->head.parent)
    {
        Fesl44011Node *root = FUN_00442EE0(other->head.parent, &head);
        head.parent = root;
        head.left = minNode(head.parent);
        head.right = maxNode(head.parent);
        count = other->count;
    }
}
