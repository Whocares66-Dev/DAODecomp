// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"
struct FeslTreeNode
{
    FeslTreeNode *right;
    FeslTreeNode *left;
    FeslTreeNode *parent;
    unsigned char color;
    unsigned value;
};
typedef FeslTreeNode TreeNode;
struct FeslInsertResult
{
    FeslTreeNode *node;
    bool inserted;
    FeslInsertResult(FeslTreeNode *n, bool b) : node(n), inserted(b)
    {
    }
};
__declspec(noinline) TreeNode *FUN_00421120(TreeNode *node)
{
    TreeNode *parent = node->parent;
    if (parent->parent == node && node->color == 0)
        return node->right;

    TreeNode *r = node->left;
    if (r != 0)
    {
        while (r->right != 0)
            r = r->right;
        return r;
    }
    TreeNode *p;
    p = node->parent;
    if (node == p->left)
    {
        do
        {
            node = p;
            p = p->parent;
        } while (node == p->left);
    }
    return p;
}

struct Tree
{
    int unk0;
    FeslTreeNode *head;
    FeslTreeNode *first;
    FeslTreeNode *root;
    FeslInsertResult FUN_00439F80(unsigned *, int);
};

void __fastcall FUN_00439520(Tree *, void *, FeslTreeNode **, FeslTreeNode *, unsigned *, char);

struct FeslState
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslEntry
{
    bool FUN_00439950(char *, char *, unsigned);
};
struct FeslContainer
{
    FeslEntry *FUN_00439C00(void *);
};
struct FeslManager
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual FeslContainer *f15();
};
FeslState *FUN_0041E260();

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern int DAT_00AE56F8;
struct Elem
{
    int data[8];
};
struct FeslStringVector
{
    Elem *first, *last, *end;
    int alloc;
    void FUN_00438ED0(Elem *, Elem *);
};
void __stdcall FUN_0041CEC0(void *, int);
struct FeslRecord
{
    char *first, *last, *end;
    int alloc;
    int vtable;
    FeslStringVector block;
    int pad[(0x78 - 0x24) / 4];
    Fesl::FeslDateTime date;
    void FUN_0043A510();
};
__forceinline void clearblock(FeslStringVector *b)
{
    b->FUN_00438ED0(b->first, b->last);
    if (b->first)
        ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&b->alloc, b->first, (b->end - b->first) * 32);
}

// From src/ThirdParty_Fesl/0x00439F80_FUN_00439F80.cpp
// The insertion helper does not consume edx; use its ecx-and-stack ABI
// through a function pointer without inventing a member function.
// Searches the tree and inserts the value if it is absent.
// FUNCTION: 0x00439F80
FeslInsertResult Tree::FUN_00439F80(unsigned *value, int unused)
{
    FeslTreeNode *x = root;
    FeslTreeNode *y = (FeslTreeNode *)&head;
    bool less = true;
    while (x)
    {
        y = x;
        less = *value < x->value;
        if (less)
            x = x->left;
        else
            x = x->right;
    }
    FeslTreeNode *parent = y;
    if (less)
    {
        if (y != first)
        {
            y = FUN_00421120(y);
        }
        else
        {
            goto insertFirst;
        }
    }
    if (y->value < *value)
        goto insertParent;
    return FeslInsertResult(y, false);
insertFirst:
    typedef void(__thiscall * InsertFn)(Tree *, FeslTreeNode **, FeslTreeNode *, unsigned *, char);
    ((InsertFn)&FUN_00439520)(this, (FeslTreeNode **)&value, y, value, 0);
    return FeslInsertResult((FeslTreeNode *)value, true);
insertParent:
    ((InsertFn)&FUN_00439520)(this, (FeslTreeNode **)&value, parent, value, 0);
    return FeslInsertResult((FeslTreeNode *)value, true);
}

// From src/ThirdParty_Fesl/0x0043A200_FUN_0043A200.cpp
// Looks up an entry when the Fesl state permits it and forwards the arguments.
// FUNCTION: 0x0043A200
bool __fastcall FUN_0043A200(void *self, void *, char *a, char *b, unsigned c)
{
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4))
    {
        FeslContainer *container = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->f15();
        FeslEntry *entry = container->FUN_00439C00((char *)self + 4);
        if (entry)
            return entry->FUN_00439950(a, b, c);
    }
    return false;
}

// From src/ThirdParty_Fesl/0x0043A510_FUN_0043A510.cpp
// Destroys an embedded date and releases the record's buffers.
// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510()
{
    date.Fesl::FeslDateTime::~FeslDateTime();
    _ReadWriteBarrier();
    FeslStringVector *b = &block;
    vtable = (int)&DAT_00AE56F8;
    _ReadWriteBarrier();
    clearblock(b);
    if (end - first > 1 && first)
        ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&alloc, first, end - first);
}
