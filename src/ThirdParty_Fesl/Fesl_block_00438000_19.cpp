// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"

struct FeslNode
{
    FeslNode *left;
    FeslNode *right;
    FeslNode *parent;
    int unkC;
    unsigned key;
    unsigned value;
};
struct FeslPair
{
    unsigned key;
    unsigned value;
};
struct Iterator
{
    FeslNode *node;
    Iterator(FeslNode *p) : node(p)
    {
    }
    Iterator(const Iterator &x) : node(x.node)
    {
    }
};
__forceinline FeslNode **output(FeslNode **p, unsigned *v)
{
    *v = 0;
    return p;
}
struct Tree
{
    FeslNode *unk0;
    FeslNode sentinel;
    void FUN_0043ABA0(FeslNode **out, Iterator position, FeslPair *value, unsigned flag);
    unsigned *FUN_0043BF50(unsigned *key);
};

// From src/ThirdParty_Fesl/0x0043BF50_FUN_0043BF50.cpp
// Finds or inserts the value associated with a key.
// FUNCTION: 0x0043BF50
unsigned *Tree::FUN_0043BF50(unsigned *key)
{
    FeslNode *current = sentinel.parent;
    FeslNode *found = &sentinel;
    while (current)
    {
        if (current->key >= *key)
        {
            found = current;
            current = current->right;
        }
        else
            current = current->left;
    }
    if (found == &sentinel || *key < found->key)
    {
        FeslPair value;
        value.key = *key;

        *(unsigned char *)&key = 0;
        FUN_0043ABA0(output((FeslNode **)&key, &value.value), Iterator(found), &value, (unsigned)key);
        found = (FeslNode *)key;
    }
    return &found->value;
}
