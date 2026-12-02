#include <windows.h>
#include <new>

struct PathData
{
    const char *name;
    int unk04[3];
    unsigned unk10 : 25;
    unsigned flag : 1;
    unsigned unk1A : 6;
    __forceinline bool HasFlag()
    {
        return flag ? true : false;
    }
};
struct PathRef
{
    PathData *data;
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
struct Args
{
    PathRef *path;
    int unk04;
    int unk08;
    int unk0C;
    Value *value;
    unsigned flags;
};
struct Four
{
    int a, b, c, d;
};
struct LocalArgs
{
    PathRef *path;
    int unk04;
    int unk08;
    int unk0C;
    Value *value;
    unsigned flags;
};
bool FUN_00930D20(PathRef *);
struct GASEnvironment
{
    bool FUN_0093CD50(Args *);
    bool FUN_0093D340(LocalArgs *, bool, int *);
    bool GetVariable(Args *);
};
void __cdecl FUN_009333D0(GASEnvironment *, const char *, ...);
void __fastcall FUN_00983480(Value *, void *, const Value *);
// Resolves a variable path and copies the resulting value when available.
// From src/ThirdParty_Scaleform/0x00933650_FUN_00933650.cpp
// FUNCTION: 0x00933650
bool GASEnvironment::GetVariable(Args *args)
{
    if (!args->path->data->HasFlag() && FUN_00930D20(args->path))
    {
        Value result;
        LocalArgs local;
        local.path = args->path;
        local.unk04 = args->unk04;
        local.unk08 = args->unk08;
        local.unk0C = args->unk0C;
        local.value = &result;
        result.type = 0;
        local.flags = args->flags;
        bool ok = FUN_0093D340(&local, false, 0);
        if (!result.type)
        {
            if (!(args->flags & 4))
                FUN_009333D0(this, "Error: GetVariable failed: can't resolve the path \"%s\"\n",
                             args->path->data->name);
            ok = false;
        }
        else if (args->value)
        {
            args->value->FUN_00983480(&result);
        }
        if (result.type >= 5)
            result.FUN_00983360();
        return ok;
    }
    return FUN_0093CD50(args);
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
