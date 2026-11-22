#include <windows.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)

struct RefObj { char pad[12]; volatile int refs; void FUN_009802B0(); };

struct GASValue { int* FUN_00983980(int*, class GASEnvironment*, int) const; };
struct ScaleformStringRef { RefObj* node; int GetLengthCached(); };
struct Output;
void FUN_0090FE40(const char*, unsigned, Output*);
int** __fastcall FUN_0090F280(int**);
RefObj* __fastcall FUN_009803E0(void*, void*, const char*, unsigned);
struct Context { char pad[0x23c]; };

struct CallState { int pad[1]; Value* value; int pad8[4]; GASEnvironment* env; int count; };
char* __fastcall FUN_00983430(CallState*, void*, unsigned);
struct StringData { unsigned size; int pad; LONG refs; char data[1]; };
__forceinline RefObj* intern(Context* c, const char* data, unsigned length) { return ((RefObj* (__thiscall *)(void*, const char*, unsigned))FUN_009803E0)((char*)c + 0x23c, data, length); }
__forceinline void release(StringData* p) { if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p); }
// Converts the argument to a string and stores its interned value.
// FUNCTION: 0x00932320
void FUN_00932320(CallState* state) {
    { Value* value = state->value;
    value->FUN_00983360();
    value->type = 0; }
    if (state->count == 1) {
        StringData* str;
        ScaleformStringRef ref;
        ((GASValue*)((char* (__thiscall *)(CallState*, unsigned))FUN_00983430)(state, 0))->FUN_00983980((int*)&ref, state->env, -1);
        FUN_0090F280((int**)&str);
        const char* text = *(const char**)ref.node;
        FUN_0090FE40(text, ref.GetLengthCached(), (Output*)&str);
        Context* context = (Context*)state->env->unk78;
        unsigned length = str->size & 0x7fffffff;
        RefObj* obj = intern(context, str->data, length);
        ++obj->refs;
        Value* value = state->value;
        if (value->type >= 5) value->FUN_00983360();
        value->type = 5;
        *(RefObj**)((char*)value + 4) = obj;
        ++obj->refs;
        if (--obj->refs == 0) obj->FUN_009802B0();
        release(str);
        RefObj* node = ref.node;
        node->refs--;
        if (*(int*)&node->refs == 0) node->FUN_009802B0();
    }
}




