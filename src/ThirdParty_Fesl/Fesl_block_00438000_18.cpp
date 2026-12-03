// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/TreeNode.h"
#include "ServiceHubImpl.h"

struct FeslNode : FeslTreeNode
{
    unsigned key;
};
struct FeslHashNode : FeslTreeNode
{
    unsigned value;
};
struct FeslInsertResult
{
    FeslNode *node;
    bool inserted;
};
struct Tree
{
    int unk0;
    FeslNode *head;
    FeslNode *first;
    FeslNode *root;
    int unk10;
    int count;
    FeslInsertResult FUN_00439F80(unsigned *, int);
    FeslNode **FUN_0043ABA0(FeslNode **, FeslNode *, unsigned *, int);
};
void __fastcall FUN_00439520(Tree *, void *, FeslHashNode **, FeslHashNode *, unsigned *, char);
typedef void(__thiscall *InsertFn)(Tree *, FeslNode **, FeslNode *, unsigned *, char);

// From src/ThirdParty_Fesl/0x0043ABA0_FUN_0043ABA0.cpp
// Inserts a value using a hint when it lies between neighboring tree nodes.
// FUNCTION: 0x0043ABA0
FeslNode **Tree::FUN_0043ABA0(FeslNode **out, FeslNode *hint, unsigned *valueArg, int unused)
{
    unsigned *value;
    FeslNode *firstNode = head;
    if (hint == firstNode || hint == (FeslNode *)&head)
    {
        if (count == 0)
        {
            value = (unsigned *volatile &)valueArg;
            goto fallback;
        }
        value = (unsigned *volatile &)valueArg;
        if (firstNode->key < *value)
        {
            ((InsertFn)&FUN_00439520)(this, out, firstNode, value, 0);
            return out;
        }
    }
    else
    {
        FeslNode *next = static_cast<FeslNode *>(FUN_004210E0(hint));
        value = (unsigned *volatile &)valueArg;
        if (hint->key < *value && *value < next->key)
        {
            if (hint->mpNodeRight)
            {
                ((InsertFn)&FUN_00439520)(this, out, next, value, 1);
                return out;
            }
            ((InsertFn)&FUN_00439520)(this, out, hint, value, 0);
            return out;
        }
    }
fallback:
    *(char *)&valueArg = 0;
    *out = FUN_00439F80(value, (int)valueArg).node;
    return out;
}
