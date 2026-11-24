#include "../../include/GASFnCall.h"
// FUNCTION: 0x00931680
GASFnCall::GASFnCall(int a,int b,int c,int d,int e) : unk04(a), unk08(b) { unk0C.FUN_00980BA0(0, 0); unk18=c; unk1C=d; unk20=e; }
// FUNCTION: 0x009316C0
GASFnCall::GASFnCall(int a, GASValue* value, unsigned int flags, int d, int e)
 : unk04(a), unk08(((RefThingCtor*)value)->FUN_00983240(flags))
{
 unk0C.FUN_00980BA0(0,0);
 unk18 = flags; unk1C = d; unk20 = e;
 if (value->type == 8 || value->type == 11) {
  int temp[3];
  unk0C.FUN_00980E50((State*)value->FUN_00983020((GASValue*)temp, flags));
  ((State*)temp)->FUN_00980BF0();
 }
}
// FUNCTION: 0x00931740
GASFnCall::~GASFnCall() { unk0C.FUN_00980BF0(); }
// FUNCTION: 0x00982E10
bool GASFnCall::IsVerboseActionErrors() const
{
    typedef bool (__thiscall *Method)(void*);
    void* object = (void*)unk18;
    return (*(Method**)object)[1](object);
}


