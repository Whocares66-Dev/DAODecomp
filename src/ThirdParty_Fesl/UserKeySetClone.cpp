// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include <new>

struct FeslTreeCopyHelper
{
    Fesl::UserKeySet::Node *CloneNode(Fesl::UserKeySet::Node *, Fesl::UserKeySet::Node *);
};

// Copies a tree branch and links its nodes to their new parents.
// From src/ThirdParty_Fesl/0x00442EE0_FUN_00442EE0.cpp
// FUNCTION: 0x00442EE0
FeslTreeNode *Fesl::UserKeySet::FUN_00442EE0(FeslTreeNode *srcNode, FeslTreeNode *parentNode)
{
    Node *src = static_cast<Node *>(srcNode);
    Node *parent = static_cast<Node *>(parentNode);
    Node *root = reinterpret_cast<FeslTreeCopyHelper *>(this)->CloneNode(src, parent);
    if (src->mpNodeRight)
        root->mpNodeRight = FUN_00442EE0(src->mpNodeRight, root);
    Node *p = static_cast<Node *>(src->mpNodeLeft);
    Node *prev = root;
    if (p)
    {
        do
        {
            Node *n = static_cast<Node *>(allocator.Allocate(sizeof(Node), 0));
            UserKey *value = &n->value;
            if (value)
                new (value) UserKey(p->value);
            n->mpNodeRight = 0;
            n->mpNodeLeft = 0;
            n->mpNodeParent = prev;
            n->mColor = p->mColor;
            prev->mpNodeLeft = n;
            if (p->mpNodeRight)
                n->mpNodeRight = FUN_00442EE0(p->mpNodeRight, n);
            p = static_cast<Node *>(p->mpNodeLeft);
            prev = n;
        } while (p);
    }
    return root;
}
