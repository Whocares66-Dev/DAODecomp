#include "gfx/GMemory.h"
#include <windows.h>
#include <new>
struct Data
{
    int unk0, unk4;
    volatile LONG refs;
};
struct Object
{
    Data *p;
    void FUN_0090F2A0(const char *) throw();
};
struct RCPtr
{
    Data *p;
    __forceinline RCPtr(const char *s) throw()
    {
        ((Object *)this)->FUN_0090F2A0(s);
    }
    ~RCPtr() throw()
    {
        Data *q = p;
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
};
int **__fastcall FUN_0090F280(int **) throw();
struct FUN_0097B320_t;
struct Object;
struct GASValue
{
    char pad[16];
    __forceinline GASValue()
    {
        pad[0] = 0;
    }
    void FUN_00984200(Object *);
};
struct MemberRCPtr
{
    int *p;
    __forceinline MemberRCPtr()
    {
        FUN_0090F280(&p);
    }
};
struct FUN_0094F470_t
{
    static __forceinline void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
    int unk0, unk4, unk8;
    MemberRCPtr unkC;
    int unk10;
    FUN_0097B320_t *unk14;
    char unk18;
    char pad19[3];
    GASValue unk1C;
    GASValue unk2C;
    GASValue unk3C;
    int unk4C;
    GASValue unk50;
    int unk60;
    char unk64;
    void FUN_0094F360(int, FUN_0097B320_t *, int, const RCPtr &, int, unsigned char) throw();
    FUN_0094F470_t(int, const RCPtr &, int, bool, char) throw();
    __forceinline FUN_0094F470_t(int a, FUN_0097B320_t *b, int c, const RCPtr &d, int e, unsigned char f) throw()
        : unk14(0), unk4C(0), unk60(0)
    {
        FUN_0094F360(!(d.p + 1), b, c, d, e, f);
    }
};
struct Outer
{
    char pad[0x1a8];
    int unk1A8;
};
struct Inner
{
    Outer *ToOuter() throw();
};
struct Source
{
    char pad[0x6c];
    Inner inner;
    FUN_0097B320_t *FUN_0097DC20() throw();
};
struct Manager
{
    void FUN_00954470(FUN_0094F470_t *);
    void FUN_00955770(Source *, const char *, int, Object *);
};
// Creates an entry for a source and attaches its object.
// FUNCTION: 0x00955770
void Manager::FUN_00955770(Source *source, const char *name, int arg, Object *object)
{
    if (source == NULL)
    {
        return;
    }
    Outer *outer = source->inner.ToOuter();
    FUN_0094F470_t *entry;
    int index = outer ? outer->unk1A8 : -1;
    if (index == -1)
    {
        entry = new FUN_0094F470_t(0, source->FUN_0097DC20(), -1, RCPtr(name), arg, 0);
    }
    else
    {
        entry = new FUN_0094F470_t(index, RCPtr(name), arg, 0, 0);
    }
    if (entry)
    {
        entry->unk1C.FUN_00984200(object);
        FUN_00954470(entry);
    }
}
