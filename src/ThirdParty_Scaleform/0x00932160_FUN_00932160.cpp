#include <windows.h>
// Disambiguate unrelated helper declarations in the two verified headers.
#define State EnvironmentState
#define GFxLogConstants EnvironmentLogConstants
#define GFxLogBase EnvironmentLogBase
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef State
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };

struct RCPtr { int* p; };
struct StringData { unsigned flags; int unk4; LONG refs; char text[1]; };
struct Text { char* p; }; struct Container { RefObj* FUN_009803E0(Text, unsigned); };
struct Context { char pad[0x23c]; Container container; };

struct GASValueEx : GASValue { int* FUN_00983980(int*, GASEnvironment*, int) const; };
char* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
int** __fastcall FUN_0090F280(int**);
void FUN_00930AD0(int, int, RCPtr*);

__forceinline RefObj* Find(Context* c, RCPtr r) { StringData* d = (StringData*)r.p; unsigned n = d->flags & 0x7fffffff; char* t = d->text; Text v = {t}; return c->container.FUN_009803E0(v,n); }
// Decodes a string argument and assigns its interned value to the result.
// FUNCTION: 0x00932160
void FUN_00932160(GASFnCall* state) {
    Value* value = (Value*)state->unk04;
    value->FUN_00983360();
    value->type = 0;
    if (state->unk1C == 1) {
        int* str;
        ((GASValueEx* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(state, 0)->FUN_00983980((int*)&str, (GASEnvironment*)state->unk18, -1);
        RCPtr result;
        FUN_0090F280(&result.p);
        FUN_00930AD0(str[0], str[5], &result);
        Context* context = (Context*)((GASEnvironment*)state->unk18)->unk78;
        RefObj* ref = Find(context, result);
        ++ref->refs;
        Value* out = (Value*)state->unk04;
        if (out->type >= 5) out->FUN_00983360();
        out->type = 5;
        *(RefObj**)(out->pad + 3) = ref; ++*(volatile int*)&ref->refs;
        if (--ref->refs == 0) ref->FUN_009802B0();
        StringData* data = (StringData*)result.p;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
        RefObj* s = (RefObj*)str;
        if (--s->refs == 0) s->FUN_009802B0();
    }
}






