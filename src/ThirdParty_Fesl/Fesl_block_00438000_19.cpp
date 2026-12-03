// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
struct FeslState
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslContainer
{
    bool FUN_00439A80(int, int, char *, int);
};
struct FeslRegistry
{
    FeslContainer *FUN_00439C00(void *);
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
    virtual FeslRegistry *f15();
};
FeslState *FUN_0041E260();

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

// From src/ThirdParty_Fesl/0x0043A400_FUN_0043A400.cpp
// Looks up a container when the state permits it and forwards the arguments.
// FUNCTION: 0x0043A400
bool __fastcall FUN_0043A400(void *self, void *, int a, int b, char *c, int d)
{
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4))
    {
        FeslRegistry *registry = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->f15();
        FeslContainer *container = registry->FUN_00439C00((char *)self + 4);
        *c = 0;
        if (container)
            return container->FUN_00439A80(a, b, c, d);
    }
    return false;
}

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
