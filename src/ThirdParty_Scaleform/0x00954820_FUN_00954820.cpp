#include <windows.h>
#include <new>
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
    Object *FUN_0090F2A0(const char *);
};
struct RCPtr
{
    Data *p;
};
struct RefObject;
struct Dispatch
{
    void(__thiscall *addref)(RefObject *);
    void(__fastcall *release)(RefObject *, int);
};
struct RefObject
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct GASValue
{
    char pad[16];
    void FUN_00984200(RefObject *);
};
struct FUN_0094F3D0_t
{
    int unk0, unk4;
    char pad8[0x48];
    GASValue unk50;
    RefObject *unk60;
    int unk64;
    FUN_0094F3D0_t(RCPtr *, int, bool, char) throw();
};
struct Interface;
struct InterfaceDispatch
{
    int pad[3];
    RefObject *(__thiscall *get)(Interface *, int);
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual RefObject *get(int);
};
struct LinkHolder
{
    char pad[0x10];
    Interface iface;
    void FUN_00954080(FUN_0094F3D0_t *);
    void FUN_0094D510(FUN_0094F3D0_t *);
    void FUN_00954820(RefObject *, RefObject *, const char *, int);
};
__forceinline RCPtr *makeTemp(Object *o, const char *text, int &flag) throw()
{
    o->FUN_0090F2A0(text);
    flag |= 1;
    return (RCPtr *)o;
}
// Creates a link, assigns its object and adds it to a list selected by an
// interface.
// FUNCTION: 0x00954820
void LinkHolder::FUN_00954820(RefObject *object, RefObject *ref, const char *text, int n)
{
    int constructed = 0;
    Object local;
    local.data = (Data *)constructed;
    FUN_0094F3D0_t *p = new (GMemory::Alloc(0x68)) FUN_0094F3D0_t(makeTemp(&local, text, constructed), n, false, 0);
    if (constructed & 1)
    {
        Data *d = local.data;
        if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
            GMemory::Free(d);
    }
    if (p)
    {
        p->unk4 = 0x10;
        p->unk50.FUN_00984200(object);
        if (ref)
            ref->unk8->addref(ref);
        if (p->unk60)
            p->unk60->unk8->release(p->unk60, 0);
        p->unk60 = ref;
        RefObject *got = iface.get(0x16);
        if (got)
        {
            got->unk8->release(got, 0);
            FUN_00954080(p);
        }
        else
            FUN_0094D510(p);
    }
}
