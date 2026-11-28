#include <new>
#include <windows.h>

struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};

struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};

struct RefPtr
{
    Ref *unk0;

    __forceinline RefPtr &operator=(const RefPtr &other)
    {
        if (other.unk0)
            other.unk0->unk8->add(other.unk0);
        if (unk0)
            unk0->unk8->release(unk0, 0);
        unk0 = other.unk0;
        return *this;
    }
};

struct State
{
    char pad0[0x14];
    RefPtr unk14;
    char pad18[0x18];
    RefPtr unk30;
    Ref *unk34;
};

// Updates the current and previous references and synchronizes the reference at
// offset 0x14.
// From src/ThirdParty_Scaleform/0x00933E20_FUN_00933E20.cpp
// FUNCTION: 0x00933E20
void __fastcall FUN_00933E20(State *self, void *, Ref *value)
{
    if (value != self->unk30.unk0)
    {
        Ref *first = (Ref *volatile &)self->unk30.unk0;
        if (first)
            first->unk8->add(first);
        if (self->unk34)
            self->unk34->unk8->release(self->unk34, 0);
        self->unk34 = self->unk30.unk0;
        if (value)
            value->unk8->add(value);
        if (self->unk30.unk0)
            self->unk30.unk0->unk8->release(self->unk30.unk0, 0);
        self->unk30.unk0 = value;
        self->unk14 = self->unk30;
    }
}

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct Data
{
    int unk0, unk4;
    volatile long refs;
};
struct Object
{
    Data *data;
    Object(const char *);
    Object *FUN_0090F2A0(const char *);
    ~Object() throw()
    {
        Data *p = data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
struct RCPtr
{
    Data *p;
};
struct GASValue
{
    void FUN_00984200(Object *);
};
struct FUN_0094F3D0_t
{
    char pad[0x2c];
    GASValue value;
    char pad30[0x38];
    FUN_0094F3D0_t(RCPtr *, int, bool, char);
};
struct Result;
struct Handler
{
    void *unk0;
    void(__fastcall *call)(Result *, int);
};
struct Result
{
    int pad[2];
    Handler *handler;
};
struct Interface
{
    virtual void a();
    virtual void b();
    virtual void c();
    virtual Result *get(int);
};
struct LinkHolder
{
    char pad[0x10];
    Interface iface;
    void FUN_00954080(FUN_0094F3D0_t *);
    void FUN_0094D510(int *);
    void FUN_00954760(Object *, const char *, int);
};
// Creates a link, assigns its value, and attaches it to the holder.
// From src/ThirdParty_Scaleform/0x00954760_FUN_00954760.cpp
// FUNCTION: 0x00954760
void LinkHolder::FUN_00954760(Object *object, const char *text, int arg)
{
    int flag = 0;
    RCPtr p = {0};
    FUN_0094F3D0_t *link = (FUN_0094F3D0_t *)GMemory::Alloc(0x68);
    if (link)
    {
        ((Object *)&p)->FUN_0090F2A0(text);
        flag = 1;
        link = ::new (link, inPlace) FUN_0094F3D0_t(&p, arg, true, 0);
    }
    else
    {
        link = 0;
    }
    if (flag & 1)
    {
        Data *d = p.p;
        if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
            GMemory::Free(d);
    }
    if (link)
    {
        link->value.FUN_00984200(object);
        Result *r = iface.get(0x16);
        if (r)
        {
            r->handler->call(r, 0);
            FUN_00954080(link);
            return;
        }
        FUN_0094D510((int *)link);
    }
}
