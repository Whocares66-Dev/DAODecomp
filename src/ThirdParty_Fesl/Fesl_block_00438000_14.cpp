// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"

struct FeslIdPair
{
    unsigned a, b;
};
struct FeslHashNode
{
    FeslHashNode *next;
    int pad[3];
    unsigned key;
    unsigned value;
};
struct Tree
{
    int pad0;
    int head[4];
    int count;
    FeslHashNode *freeNodes;
    struct
    {
        void *FUN_0041CE80(unsigned, int);
        int unk0[3];
    } allocator;
    unsigned size;
};
void *__stdcall FUN_0041CE80(unsigned, int);
void __cdecl FUN_00421200(FeslHashNode *, FeslHashNode *, void *, int);

struct FeslObject
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslEntry
{
    char pad[0x68];
};
struct FeslGroup
{
    FeslEntry *FUN_00439AD0(char *);
};
struct FeslManager
{
    FeslGroup *FUN_00439C00(char *);
};
struct FeslRoot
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
    virtual FeslManager *f15();
};
extern FeslObject *FUN_0041E260();
bool __fastcall FUN_00436F30(char *);

// From src/ThirdParty_Fesl/0x00439520_FUN_00439520.cpp
// Inserts a node into the tree, taking storage from its free list when
// available.
// FUNCTION: 0x00439520
void __fastcall FUN_00439520(Tree *self, void *, FeslHashNode **out, FeslHashNode *parent, unsigned *value, char flag)
{
    int side = !flag && parent != (FeslHashNode *)&self->head && value[0] >= parent->key;
    FeslHashNode *node = self->freeNodes;
    if (node)
        self->freeNodes = node->next;
    else
        node = (FeslHashNode *)self->allocator.FUN_0041CE80(self->size, 0);
    if (&node->key)
        *(struct FeslIdPair *)&node->key = *(struct FeslIdPair *)value;
    FUN_00421200(node, parent, &self->head, side);
    FeslHashNode **dest = (FeslHashNode * *volatile &)out;
    ++self->count;
    *dest = node;
}
