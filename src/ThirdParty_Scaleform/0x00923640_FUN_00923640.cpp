#include "GASFnCall.h"  // verified class header (tools/adopt.py)
// The consolidated headers use the same names for distinct helper types.
#define State GASEnvironmentState
#define GFxLogConstants GASEnvironmentLogConstants
#define GFxLogBase GASEnvironmentLogBase
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef State
struct RefObj { int pad0[3]; int refs; void FUN_009802B0() throw(); };
struct GASString { RefObj* node; ~GASString() throw() { RefObj* p = node; if (--p->refs == 0) p->FUN_009802B0(); } };
struct GASObjectInterface;
GASValue* __fastcall FUN_00983430(const GASFnCall*, void*, unsigned);
struct GASValueEx : GASValue { GASString FUN_00983980(GASEnvironment*, int) const throw(); };
void __cdecl FUN_009A44B0(GASEnvironment*, GASObjectInterface*, const GASString&, int, int) throw();
// Converts the first argument to an event name and broadcasts to the object's listeners.
// FUNCTION: 0x00923640
void FUN_00923640(const GASFnCall& fn) {
    GASString name = ((GASValueEx* (__thiscall *)(const GASFnCall*, unsigned))FUN_00983430)(&fn, 0)->FUN_00983980((GASEnvironment*)fn.unk18, -1);
    GASEnvironment* env = (GASEnvironment*)fn.unk18;
    FUN_009A44B0(env, (GASObjectInterface*)fn.unk08, name, fn.unk1C - 1,
        ((env->stack.pad[0] - env->stack.pad[1]) >> 4) + env->stack.pad[5] * 32 - 0x21);
}


