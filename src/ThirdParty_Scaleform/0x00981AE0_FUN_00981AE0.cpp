namespace GMemory
{
void __stdcall Free(void *);
}
struct RefObj
{
    int pad[3];
    int unkC;
    void FUN_009802B0();
};
struct FUN_0097B320_t
{
    int count;
    void ReleasePair();
};
struct Array54
{
    void *data;
    char pad[12];
    void FUN_00934CD0(int);
};
struct Array40
{
    void *data;
    char pad[16];
    void FUN_00934BF0(int);
};
struct Callback
{
    char pad[8];
    void(__fastcall **functions)(Callback *, int);
};
class GASObject
{
  public:
    char pad[0x30];
    int *unk30;
    int unk34;
    FUN_0097B320_t *unk38;
    Callback *unk3C;
    Array40 unk40;
    Array54 unk54;
    RefObj *unk64;
    ~GASObject();
    void FUN_00981AE0();
};
// Releases the object's references and arrays, then destroys its GASObject
// base.
// FUNCTION: 0x00981AE0
void GASObject::FUN_00981AE0()
{
    Array54 *a = &unk54;
    RefObj *ref = unk64;
    if (--ref->unkC == 0)
        ref->FUN_009802B0();
    a->FUN_00934CD0(0);
    if (a->data)
        GMemory::Free(a->data);
    unk40.FUN_00934BF0(0);
    if (unk40.data)
        GMemory::Free(unk40.data);
    Callback *cb = unk3C;
    if (cb)
        cb->functions[1](cb, 0);
    FUN_0097B320_t *pair = unk38;
    if (pair && --pair->count <= 0)
    {
        pair->ReleasePair();
        GMemory::Free(pair);
    }
    int *p = unk30;
    if (p && --*p == 0)
        GMemory::Free(p);
    this->GASObject::~GASObject();
}
