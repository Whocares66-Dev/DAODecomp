#include <intrin.h>
#define State GASEnvironmentState
#define GFxLogConstants GASEnvironmentLogConstants
#define GFxLogBase GASEnvironmentLogBase
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef State
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)

struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
int* __fastcall FUN_00983980(const GASValue*, void*, int*, GASEnvironment*, int);
GASValue* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);

struct Object {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28();
 virtual unsigned char vf2C(void*, int*, int);
};
// Evaluates a string argument through virtual slot 11 and stores the boolean result.
// FUNCTION: 0x0099B010
void FUN_0099B010(const GASFnCall& args) {
 RefObj* str;
 GASFnCall* self = (GASFnCall*)&args;
 GASEnvironment* env = (GASEnvironment*)self->unk18; __assume(env != 0);
 void* context = env ? (char*)env + 0x78 : 0;
 int* vtable = *(int**)((Object*)self->unk08);
 unsigned char result = ((unsigned char (__thiscall *)(Object*, void*, int*, int))vtable[11])(((Object*)self->unk08), context, ((int* (__thiscall *)(const GASValue*, int*, GASEnvironment*, int))FUN_00983980)(((GASValue* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(self, 0), (int*)&str, env, -1), 0);
 Value* out = (Value*)self->unk04;
 out->FUN_00983360();
 out->pad[3] = result;
 out->type = 2;
 RefObj* ref = str;
 --ref->refs;
 _ReadWriteBarrier();
 if (ref->refs == 0) ref->FUN_009802B0();
}




