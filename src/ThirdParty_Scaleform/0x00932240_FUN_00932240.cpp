#include <windows.h>
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; RefObj* ref; void FUN_00983360(); };
struct RCPtr { int* p; };
struct StringData { unsigned flags; int unk4; LONG refs; char text[1]; };
struct Text { char* p; }; struct Container { RefObj* FUN_009803E0(Text, unsigned); };
struct Context { char pad[0x23c]; Container container; };
struct GASEnvironment { char pad[0x78]; Context* context; };
struct GASValue { int* FUN_00983980(int*, GASEnvironment*, int) const; };
struct State { int unk0; Value* value; char pad[0x10]; GASEnvironment* env; int count; GASValue* FUN_00983430(unsigned); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
int** __fastcall FUN_0090F280(int**);
void FUN_00930B10(unsigned char*, int, RCPtr*);
namespace GMemory { void __stdcall Free(void*); }
__forceinline RefObj* Find(Context* c, RCPtr r) { StringData* d = (StringData*)r.p; unsigned n = d->flags & 0x7fffffff; char* t = d->text; Text v = {t}; return c->container.FUN_009803E0(v,n); }
// Decodes a string argument and assigns its interned value to the result.
// FUNCTION: 0x00932240
void FUN_00932240(State* state) {
    Value* value = state->value;
    value->FUN_00983360();
    value->type = 0;
    if (state->count == 1) {
        int* str;
        state->FUN_00983430(0)->FUN_00983980((int*)&str, state->env, -1);
        RCPtr result;
        FUN_0090F280(&result.p);
        FUN_00930B10((unsigned char*)str[0], str[5], &result);
        Context* context = state->env->context;
        RefObj* ref = Find(context, result);
        ++ref->refs;
        Value* out = state->value;
        if (out->type >= 5) out->FUN_00983360();
        out->type = 5;
        out->ref = ref; ++*(volatile int*)&ref->refs;
        if (--ref->refs == 0) ref->FUN_009802B0();
        StringData* data = (StringData*)result.p;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
        RefObj* s = (RefObj*)str;
        if (--s->refs == 0) s->FUN_009802B0();
    }
}





