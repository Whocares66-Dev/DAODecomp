#include "gfx/GMemory.h"
struct Node;
struct NodeOps
{
    void(__fastcall *add)(Node *);
    void(__fastcall *release)(Node *, int);
};
struct Node
{
    int unk0, unk4;
    NodeOps *unk8;
};
struct Ref
{
    int count;
    char unk4;
};
struct Result
{
    Node *unk0;
    int unk4;
    float unk8, unkC, unk10, unk14;
    short unk18;
    char unk1A, unk1B;
};
class ScaleformTarget
{
  public:
    char pad0[0xab8];
    Node **unkAB8;
    unsigned unkABC;
    int unkAC0;
    Ref *unkAC4;
    Node *unkAC8;
    int unkACC;
    short unkAD0;
    char padAD2[2];
    float unkAD4, unkAD8, unkADC, unkAE0;
    void FUN_00952740();
    void FUN_00952810(Result *);
};
// Copies state and locates the referenced item in the target's array.
// FUNCTION: 0x00952810
void ScaleformTarget::FUN_00952810(Result *out)
{
    if (!out->unk1B)
    {
        out->unk18 = unkAD0;
        float a = unkAD8, b = unkADC, c = unkAE0;
        out->unk8 = unkAD4;
        out->unkC = a;
        out->unk10 = b;
        out->unk14 = c;
        *(volatile char *)&out->unk1A = 0;
        FUN_00952740();
        out->unk4 = -1;
        if (unkAC8 && !unkAC4->unk4)
        {
            Ref *r = unkAC4;
            if (r && --r->count == 0)
                GMemory::Free(r);
            unkAC4 = 0;
            unkAC8 = 0;
        }
        Node *n = unkAC8;
        if (n)
        {
            n->unk8->add(n);
            n->unk8->add(n);
        }
        if (out->unk0)
            out->unk0->unk8->release(out->unk0, 0);
        out->unk0 = n;
        if (n)
        {
            n->unk8->release(n, 0);
            if (out->unk0)
            {
                unsigned count = unkABC;
                unsigned i = 0;
                if (i < count)
                {
                    Node **items = unkAB8;
                    do
                    {
                        if (*items == out->unk0)
                        {
                            out->unk4 = i;
                            break;
                        }
                        ++i;
                        ++items;
                    } while (i < count);
                }
            }
        }
        out->unk1B = 1;
    }
}
