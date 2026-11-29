#include <string.h>
namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const MemoryReadStream *);
};
} // namespace Physics
struct Node
{
    Node *left;
    Node *right;
    Node *parent;
    int color;
    __forceinline Node()
    {
        memset(this, 0, sizeof(*this));
    }
};
__forceinline Node *minNode(Node *p)
{
    while (p->left)
        p = p->left;
    return p;
}
__forceinline Node *maxNode(Node *p)
{
    while (p->right)
        p = p->right;
    return p;
}
struct FeslTree
{
    int unk0;
    Node head;
    int count;
    Physics::MemoryReadStream stream;
    Node *FUN_00442EE0(Node *, Node *);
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
        Node *root = FUN_00442EE0(other->head.parent, &head);
        head.parent = root;
        head.left = minNode(head.parent);
        head.right = maxNode(head.parent);
        count = other->count;
    }
}
