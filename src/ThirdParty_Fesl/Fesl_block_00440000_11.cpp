#include <intrin.h>
struct FeslAllocator
{
    int unk0;
    int *unk4;
    void FUN_0041CEC0(void *, int);
    __forceinline void release(int *p, int *const &end)
    {
        if (p != unk4)
            FUN_0041CEC0(p, (end - p) * 4);
    }
};
struct FeslList;
void __fastcall FUN_00425620(FeslList *);
// The two list vtables begin at AE59E0 and AE59E8 belongs to the containing
// object.
struct FeslList
{
    virtual ~FeslList() throw()
    {
        FUN_004428E0();
        FUN_00425620((FeslList *)((char *)this + 0x20));
    }
    virtual void FUN_00442BF0();
    int pad04[10];
    void FUN_004428E0();
};
// The buffer vtable at AE52EC has its deleting destructor first.
struct FeslBuffer
{
    virtual ~FeslBuffer() throw()
    {
        _ReadWriteBarrier();
        int *p = unk4;
        unk8 = p;
        if (p)
            unk10.release(p, unkC);
    }
    int *unk4;
    int *unk8;
    int *unkC;
    FeslAllocator unk10;
    int pad18[10];
};
// Base destructor at 41E4A0 installs AE1944.
struct FeslBase
{
    virtual ~FeslBase() throw();
};
// Intermediate base vtable at AE5960.
struct FeslInterface : FeslBase
{
    virtual ~FeslInterface() throw()
    {
    }
};
struct FeslObject : FeslInterface
{
    FeslList unk4;
    int unk30;
    int pad34[35];
    FeslBuffer unkC0;
    FeslList unk100;
    virtual ~FeslObject() throw();
};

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

// From src/ThirdParty_Fesl/0x00443210_FUN_00443210.cpp
// Clears both lists before destroying them and releasing the buffer.
// FUNCTION: 0x00443210
FeslObject::~FeslObject() throw()
{
    FeslList *__restrict a = &unk100;
    a->FUN_004428E0();
    FeslList *__restrict b = &unk4;
    b->FUN_004428E0();
    unk30 = 0;
}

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
