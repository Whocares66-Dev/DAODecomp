#include "gfx/GMemory.h"
struct FUN_0097B320_t
{
    int count;
    void ReleasePair();
};
int **__fastcall FUN_0090F280(int **);
struct RCPtr
{
    int *p;
    RCPtr()
    {
        FUN_0090F280(&p);
    }
    void Assign(const RCPtr &);
};
struct FUN_0094F470_t
{
    int unk0;
    volatile int unk4;
    volatile int unk8;
    RCPtr unkC;
    int unk10;
    FUN_0097B320_t *volatile unk14;
    char unk18;
    char pad19[3];
    char unk1C;
    char pad1D[15];
    char unk2C;
    char pad2D[15];
    char unk3C;
    char pad3D[15];
    int unk4C;
    char unk50;
    char pad51[15];
    int unk60;
    char unk64;
    FUN_0094F470_t(int, const RCPtr &, int, bool, char);
};
// Initializes fields and assigns a reference-counted pointer.
// FUNCTION: 0x0094F470
FUN_0094F470_t::FUN_0094F470_t(int a, const RCPtr &b, int c, bool d, char e)
{
    unk14 = 0;
    unk1C = 0;
    unk2C = 0;
    unk3C = 0;
    unk4C = 0;
    unk50 = 0;
    unk60 = 0;
    unk4 = (d ? 4 : !(b.p + 3)) | 2;
    FUN_0097B320_t *p = unk14;
    if (p && --p->count <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    unk14 = 0;
    unk8 = c;
    unk10 = a;
    unk0 = 0;
    unkC.Assign(b);
    unk64 = 0;
    unk18 = e;
}
