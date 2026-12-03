// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C3A0.h"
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

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}
} // namespace Fesl

struct FeslRecord
{
    eastl::string key;
    Fesl::FeslUnknown_0043C3A0 value;
    void FUN_0043A510();
};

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

// From src/ThirdParty_Fesl/0x0043A510_FUN_0043A510.cpp
// Destroys an embedded date and releases the record's buffers.
// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510()
{
    value.Fesl::FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0();
    key.~basic_string();
}
