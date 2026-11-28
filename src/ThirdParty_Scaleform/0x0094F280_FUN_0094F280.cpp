#include "gfx/GMemory.h"
struct Ref
{
    int count;
    char unk4;
};
struct Node;
struct Ops
{
    void(__fastcall *first)(Node *);
    void(__fastcall *second)(Node *, int);
};
struct Node
{
    int unk0, unk4;
    Ops *unk8;
};
struct Data
{
    Ref *unk0;
    Node *unk4;
    Ref *unk8;
    Node *unkC;
    char pad10[0x1c];
    unsigned char unk2C;
};
// Compares two retained nodes and their validity flags.
// FUNCTION: 0x0094F280
bool __fastcall FUN_0094F280(Data *p)
{
    if (p->unk4 && !p->unk0->unk4)
    {
        Ref *r = p->unk0;
        if (r && --r->count == 0)
            GMemory::Free(r);
        p->unk0 = 0;
        p->unk4 = 0;
    }
    Node *a = p->unk4;
    if (a)
    {
        a->unk8->first(a);
        a->unk8->first(a);
        a->unk8->second(a, 0);
    }
    if (p->unkC && !p->unk8->unk4)
    {
        Ref *r = p->unk8;
        if (r && --r->count == 0)
            GMemory::Free(r);
        p->unk8 = 0;
        p->unkC = 0;
    }
    Node *b = p->unkC;
    if (b)
    {
        b->unk8->first(b);
        b->unk8->first(b);
        b->unk8->second(b, 0);
    }
    bool result = !(a == b && (a || (p->unk2C & 1)) && (b || (p->unk2C & 2)));
    if (b)
        b->unk8->second(b, 0);
    if (a)
        a->unk8->second(a, 0);
    return result;
}
