#include <windows.h>
#include <stdlib.h>
#include <stddef.h>

struct Ref
{
    int unk0, unk4;
    LONG count;
};
namespace GMemory
{
void __stdcall Free(void *);
}
struct RefSlot
{
    Ref *p;
    int FUN_0090EEA0();
};
int **__fastcall FUN_0090F280(int **);
struct Data
{
    char pad0[16];
    Data *unk10;
    void FUN_0091DDC0(void *, void *);
};
struct Value
{
    int FUN_00983120(unsigned);
};
struct Handler;
typedef void(__thiscall *HandlerCall1)(Handler *, void *, int);
typedef void(__thiscall *HandlerCall2)(Handler *, unsigned, int);
struct HandlerCallbacks
{
    void *unk0;
    HandlerCall1 f1;
    HandlerCall2 f2;
};
struct Handler
{
    HandlerCallbacks *callbacks;
};
struct Input
{
    char pad0[12];
    RefSlot ref;
    char pad10[0x40];
    Value unk50;
    char pad54[12];
    Handler *handler;
};
struct Device
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual unsigned f5c();
};
struct Context
{
    char pad0[0x24];
    Device *device;
    void FUN_0094E3B0(Input *, Data *, Ref **);
};
// Copies references and dispatches data through the input handler.
// From src/ThirdParty_Scaleform/0x0094E3B0_FUN_0094E3B0.cpp
// FUNCTION: 0x0094E3B0
void Context::FUN_0094E3B0(Input *input, Data *data, Ref **ref)
{
    Input *original = input;
    if (original->ref.FUN_0090EEA0())
    {
        struct
        {
            int type;
            Ref *a;
            Ref *b;
        } locals;
        locals.type = 6;
        locals.a = original->ref.p;
        InterlockedExchangeAdd(&locals.a->count, 1);
        locals.b = *ref;
        InterlockedExchangeAdd(&locals.b->count, 1);
        FUN_0090F280((int **)&input);
        data->FUN_0091DDC0(&input, &locals.type);
        original->handler->callbacks->f1(original->handler, (char *)input + 12, (int)data->unk10->unk10);
        unsigned n = device->f5c();
        Handler *h = original->handler;
        HandlerCall2 &f = h->callbacks->f2;
        f(h, n, original->unk50.FUN_00983120(n));
        Ref *c = reinterpret_cast<Ref *>(input);
        if (InterlockedExchangeAdd(&c->count, -1) - 1 == 0)
            GMemory::Free(c);
        {
            Ref *x = locals.b;
            if (InterlockedExchangeAdd(&x->count, -1) - 1 == 0)
                GMemory::Free(x);
        }
        {
            Ref *x = locals.a;
            if (InterlockedExchangeAdd(&x->count, -1) - 1 == 0)
                GMemory::Free(x);
        }
    }
}

class ScaleformTarget;
struct Dispatch;
struct Result
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct Dispatch
{
    void(__thiscall *first)(Result *);
    void(__fastcall *second)(Result *, int);
};
class ScaleformOwner
{
  public:
    Result *Method(ScaleformTarget *);
};
class ScaleformTarget
{
  public:
    char pad0[0xacc];
    ScaleformOwner *unkACC;
    Result *FUN_0094EB00();
};
// Looks up an object and invokes its two dispatch entries.
// From src/ThirdParty_Scaleform/0x0094EB00_FUN_0094EB00.cpp
// FUNCTION: 0x0094EB00
Result *ScaleformTarget::FUN_0094EB00()
{
    if (unkACC)
    {
        Result *result = unkACC->Method(this);
        if (result)
        {
            result->unk8->first(result);
            result->unk8->second(result, 0);
            return result;
        }
    }
    return 0;
}

unsigned __int64 FUN_0041A9D0();
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
int **__fastcall FUN_0090F280(int **);
namespace GMemory
{
void __stdcall Free(void *);
}
typedef void *(__thiscall *GetFn)(void *, int);
typedef void(__fastcall *ResetFn)(void *, int);
typedef void(__thiscall *ReadFn)(void *, const char *, int **);
typedef void(__thiscall *WriteFn)(void *, const char *, const char *);
// Reads or records an elapsed timer value.
// From src/ThirdParty_Scaleform/0x0094EB80_FUN_0094EB80.cpp
// FUNCTION: 0x0094EB80
unsigned __int64 __fastcall FUN_0094EB80(char *self)
{
    unsigned __int64 result;
    char buf[64];
    void *p = (*(GetFn **)(self + 0x10))[3](self + 0x10, 0x20);
    if (p)
    {
        (*(ResetFn **)((char *)p + 8))[1](p, 0);
        if (!*(int *)((char *)p + 0x14))
        {
            result = FUN_0041A9D0() / 1000 - *(unsigned __int64 *)(self + 0xa98);
            FUN_0090B0D0(buf, 64, "%lld", result);
            (*(WriteFn **)p)[2](p, "timer", buf);
        }
        else
        {
            int *s;
            FUN_0090F280(&s);
            (*(ReadFn **)p)[1](p, "timer", &s);
            result = _strtoui64((char *)s + 12, 0, 10);
            int *data = s;
            if (InterlockedExchangeAdd((LONG *)data + 2, -1) - 1 == 0)
                GMemory::Free(data);
        }
    }
    else
    {
        result = FUN_0041A9D0() / 1000 - *(unsigned __int64 *)(self + 0xa98);
    }
    return result;
}
