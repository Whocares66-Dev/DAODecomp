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
    bool FUN_00439A80(int, int, int, int);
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
struct FeslObject
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int f3();
    char unk04[0x74];
    int unk78;
};
FeslState *FUN_0041E260();

struct FeslNode
{
    FeslNode *right;
    FeslNode *left;
    FeslNode *parent;
    unsigned char color;
    unsigned key;
};
typedef FeslNode TreeNode;
struct FeslResultRec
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
    FeslResultRec FUN_00439F80(unsigned *, int);
    FeslNode **FUN_0043ABA0(FeslNode **, FeslNode *, unsigned *, int);
};
TreeNode *FUN_004210E0(TreeNode *);
void __fastcall FUN_00439520(Tree *, void *, FeslNode **, FeslNode *, unsigned *, char);
typedef void(__thiscall *InsertFn)(Tree *, FeslNode **, FeslNode *, unsigned *, char);

// From src/ThirdParty_Fesl/0x0043A370_FUN_0043A370.cpp
// Looks up a container and forwards the request when the state permits it.
// FUNCTION: 0x0043A370
bool __fastcall FUN_0043A370(FeslObject *self, void *, int a, char *b, int c)
{
    if (!FUN_0041E260())
        goto fail;
    if (FUN_0041E260()->f2() == 5)
        goto success;
    if (FUN_0041E260()->f2() != 4)
    {
    fail:
        return false;
    }
success: {
    *b = 0;
    FeslRegistry *registry = reinterpret_cast<FeslManager *>(DAT_00C1D9E4)->f15();
    FeslContainer *container = registry->FUN_00439C00(self->unk04);
    if (container)
    {
        int key = self->f3();
        self->unk78 = key;
        return container->FUN_00439A80(key, a, (int)b, c);
    }
}
    return false;
}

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
        FeslNode *next = FUN_004210E0(hint);
        value = (unsigned *volatile &)valueArg;
        if (hint->key < *value && *value < next->key)
        {
            if (hint->right)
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
