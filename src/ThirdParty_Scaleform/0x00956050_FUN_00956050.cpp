namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0097B320_t
{
    int count;
    void ReleasePair();
};
struct RefObj
{
    int pad[3];
    int unkC;
    void FUN_009802B0();
};
struct Array
{
    void *data;
    void FUN_00924320(int);
};
struct Counted
{
    int count;
};
struct State
{
    int pad[3];
    Counted *unkC;
    int unk10;
    Counted *unk14;
    int unk18;
    RefObj *unk1C;
    Array unk20;
    int pad24[5];
    FUN_0097B320_t *unk38;
    void FUN_00956050();
};
void __fastcall FUN_00980BF0(State *);
// Releases owned references and storage, then clears the state.
// FUNCTION: 0x00956050
void State::FUN_00956050()
{
    FUN_0097B320_t *p = unk38;
    if (p && --p->count <= 0)
    {
        p->ReleasePair();
        GMemory::Free(p);
    }
    unk20.FUN_00924320(0);
    if (unk20.data)
        GMemory::Free(unk20.data);
    RefObj *ref = unk1C;
    if (--ref->unkC == 0)
        ref->FUN_009802B0();
    Counted *q = unk14;
    if (q && --q->count == 0)
        GMemory::Free(q);
    q = unkC;
    if (q && --q->count == 0)
        GMemory::Free(q);
    FUN_00980BF0(this);
}
