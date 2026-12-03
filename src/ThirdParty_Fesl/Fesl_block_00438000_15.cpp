// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C3A0.h"
#include "Fesl/TreeNode.h"
#include "ServiceHubImpl.h"

struct FeslHashNode : FeslTreeNode
{
    unsigned value;
};
struct FeslInsertResult
{
    FeslHashNode *node;
    bool inserted;
    FeslInsertResult(FeslHashNode *n, bool b) : node(n), inserted(b)
    {
    }
};

struct Tree
{
    int unk0;
    FeslHashNode *head;
    FeslHashNode *first;
    FeslHashNode *root;
    FeslInsertResult FUN_00439F80(unsigned *, int);
};

void __fastcall FUN_00439520(Tree *, void *, FeslHashNode **, FeslHashNode *, unsigned *, char);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline AttributedRecord::~AttributedRecord()
{
}
__forceinline AchievementDefinitionEntry::~AchievementDefinitionEntry()
{
}
} // namespace Fesl

struct FeslRecord
{
    eastl::string key;
    Fesl::AchievementDefinitionEntry value;
    void FUN_0043A510();
};

// From src/ThirdParty_Fesl/0x00439F80_FUN_00439F80.cpp
// The insertion helper does not consume edx; use its ecx-and-stack ABI
// through a function pointer without inventing a member function.
// Searches the tree and inserts the value if it is absent.
// FUNCTION: 0x00439F80
FeslInsertResult Tree::FUN_00439F80(unsigned *value, int unused)
{
    unsigned *v = value;
    FeslHashNode *x = root;
    FeslHashNode *y = (FeslHashNode *)&head;
    bool less = true;
    while (x)
    {
        y = x;
        less = *v < x->value;
        if (less)
            x = static_cast<FeslHashNode *>(x->mpNodeLeft);
        else
            x = static_cast<FeslHashNode *>(x->mpNodeRight);
    }
    FeslHashNode *parent = y;
    if (less)
    {
        if (y != first)
        {
            y = static_cast<FeslHashNode *>(FUN_00421120(y));
        }
        else
        {
            goto insertFirst;
        }
    }
    if (y->value < *v)
        goto insertParent;
    return FeslInsertResult(y, false);
insertFirst:
    typedef void(__thiscall * InsertFn)(Tree *, FeslHashNode **, FeslHashNode *, unsigned *, char);
    ((InsertFn)&FUN_00439520)(this, (FeslHashNode **)&value, y, v, 0);
    return FeslInsertResult((FeslHashNode *)value, true);
insertParent:
    ((InsertFn)&FUN_00439520)(this, (FeslHashNode **)&value, parent, v, 0);
    return FeslInsertResult((FeslHashNode *)value, true);
}

// From src/ThirdParty_Fesl/0x0043A510_FUN_0043A510.cpp
// Destroys an embedded date and releases the record's buffers.
// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510()
{
    value.Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry();
    key.~basic_string();
}
