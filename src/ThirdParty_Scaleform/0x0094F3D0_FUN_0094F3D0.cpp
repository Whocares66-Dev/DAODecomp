namespace GMemory
{
void __stdcall Free(void *);
}
int **__fastcall FUN_0090F280(int **);
struct RCPtr
{
    int *p;
    void Assign(const RCPtr &);
};
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct FUN_0094F3D0_t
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
    FUN_0094F3D0_t(RCPtr *, int, bool, char);
};
// Initializes the object and assigns its reference-counted pointer.
// FUNCTION: 0x0094F3D0
FUN_0094F3D0_t::FUN_0094F3D0_t(RCPtr *volatile a, int b, bool c, char d)
{
    FUN_0090F280(&unkC.p);
    unk14 = 0;
    unk1C = 0;
    unk2C = 0;
    unk3C = 0;
    unk4C = 0;
    unk50 = 0;
    unk60 = 0;
    unk4 = c ? 4 : !(a->p + 3);
    FUN_0097B320_t *p = unk14;
    if (p && --p->refs <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    unk14 = 0;
    unk8 = b;
    unk10 = -1;
    unk0 = 0;
    unkC.Assign(*a);
    unk18 = d;
    unk64 = 0;
}
