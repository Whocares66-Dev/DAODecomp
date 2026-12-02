#include "GASFnCall.h"

typedef int(__thiscall *VirtualValue)(void *);

struct GASFnCallObj
{
    int pad0[6];
    int unk18;
    void Run(int, int, int);
};
void FUN_009333D0(int, const char *, int);

// FUNCTION: 0x00931680
GASFnCall::GASFnCall(int a, int b, int c, int d, int e) : unk04(a), unk08(b)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = c;
    unk1C = d;
    unk20 = e;
}
// FUNCTION: 0x009316C0
GASFnCall::GASFnCall(int a, GASValue *value, unsigned int flags, int d, int e)
    : unk04(a), unk08(((RefThingCtor *)value)->FUN_00983240(flags))
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = flags;
    unk1C = d;
    unk20 = e;
    if (value->type == 8 || value->type == 11)
    {
        int temp[3];
        unk0C.FUN_00980E50((State *)value->FUN_00983020((GASValue *)temp, flags));
        ((State *)temp)->FUN_00980BF0();
    }
}
// FUNCTION: 0x00931740
GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}
// FUNCTION: 0x00982E10
bool GASFnCall::IsVerboseActionErrors() const
{
    typedef bool(__thiscall * Method)(void *);
    void *object = (void *)unk18;
    return (*(Method **)object)[1](object);
}

// From src/ThirdParty_Scaleform/0x00982E20_FUN_00982E20.cpp
// FUNCTION: 0x00982E20
bool __fastcall FUN_00982E20(void *self, void *, int value)
{
    if (((void **)self)[2] && ((VirtualValue *)(*(void **)((void **)self)[2]))[2](((void **)self)[2]) == value)
        return true;
    return false;
}

// From src/ThirdParty_Scaleform/0x00982E40_FUN_00982E40.cpp
// FUNCTION: 0x00982E40
void GASFnCallObj::Run(int arg1, int arg2, int arg3)
{
    FUN_009333D0(unk18, "Error: Null or invalid 'this' is used for a method of %s class.\n", arg1);
}
