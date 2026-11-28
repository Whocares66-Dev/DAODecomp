struct Object;
struct Methods
{
    void(__fastcall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Array
{
    void FUN_0096B1B0(Object **);
    void FUN_0096B5A0(unsigned);
};

struct Inner
{
    char pad[0xa8c];
    Array array;
};
struct FUN_0097B320_t
{
    int count;
    void ReleasePair();
};
namespace GMemory
{
void __stdcall Free(void *);
}
struct Outer
{
    char pad[0x1c0];
    Object *unk1C0;
    FUN_0097B320_t *FUN_0097DC20();
};
struct Object
{
    int unk0, unk4;
    Methods *unk8;
    char padC[0x90];
    Inner *unk9C;
    char padA0[0x11c];
    FUN_0097B320_t *unk1BC;
    Object *unk1C0;
    Outer *FUN_00966BF0();
    int FUN_00966C20();
    void FUN_0096BB70(Outer *);
};
__forceinline void AddRef(Object *p)
{
    if (p)
        p->unk8->addref(p);
}
// Widen the pointer test so VC8 preserves the original redundant null check.
struct Ptr
{
    Object *p;
    __forceinline Ptr(Object *v)
    {
        if (((unsigned __int64)(unsigned)v << 32) != 0)
            v->unk8->addref(v);
        p = v;
    }
};
// Updates the associated owner and maintains its reference in the owner's
// array.
// FUNCTION: 0x0096BB70
void Object::FUN_0096BB70(Outer *owner)
{
    Outer *old = FUN_00966BF0();
    if (old)
        old->unk1C0 = 0;
    int index = FUN_00966C20();
    if (owner)
    {
        FUN_0097B320_t *p = owner->FUN_0097DC20();
        if (p)
            ++p->count;
        FUN_0097B320_t *q = unk1BC;
        if (q && --q->count <= 0)
        {
            q->ReleasePair();
            GMemory::Free(q);
        }
        unk1BC = p;
        if (index == -1)
        {
            Ptr self(this);
            unk9C->array.FUN_0096B1B0(&self.p);
            unk8->release(this, 0);
        }
        owner->unk1C0 = this;
    }
    else
    {
        FUN_0097B320_t *q = unk1BC;
        if (q && --q->count <= 0)
        {
            q->ReleasePair();
            GMemory::Free(q);
        }
        unk1BC = 0;
        if (index > -1)
            unk9C->array.FUN_0096B5A0(index);
    }
}
