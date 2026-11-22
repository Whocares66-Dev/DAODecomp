#include <windows.h>
#define State GASEnvironmentState
#define GFxLogConstants GASEnvironmentLogConstants
#define GFxLogBase GASEnvironmentLogBase
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef State
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
class RefObj { public: const char* text; int unk4[2]; int refs; unsigned flags; int length; void FUN_009802B0(); };
class Lookup { public: RefObj* FUN_009803E0(const char*, unsigned); };
RefObj** __fastcall FUN_00983980(const GASValue*, void*, RefObj**, GASEnvironment*, int);
GASValue* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);
struct StringNode { unsigned flags; int unk4; LONG refs; char text[1]; };
class ScaleformStringRef { public: RefObj* node; int GetLengthCached(); };
class Output;
int** __fastcall FUN_0090F280(int**);
void FUN_0090FED0(const char*, unsigned, Output*);
// Converts the current value to text, decodes XML entities, and interns the result.
// FUNCTION: 0x00932410
void FUN_00932410(GASFnCall* state)
{
    GASFnCall* self = state;
    Value* value = (Value*)self->unk04;
    value->FUN_00983360();
    value->type = 0;
    if (self->unk1C == 1) {
        RefObj* str;
        StringNode* output;
        ((RefObj** (__thiscall *)(const GASValue*, RefObj**, GASEnvironment*, int))FUN_00983980)(((GASValue* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(self, 0), &str, (GASEnvironment*)self->unk18, -1);
        FUN_0090F280((int**)&output);
        const char* text = str->text;
        FUN_0090FED0(text, ((ScaleformStringRef*)&str)->GetLengthCached(), (Output*)&output);
        StringNode* input = output;
        unsigned flags = input->flags;
        void* lookup = (void*)((GASEnvironment*)self->unk18)->unk78;
        flags &= 0x7fffffff;
        const char* __restrict chars = input->text;
        RefObj* obj = ((Lookup*)((char*)lookup + 0x23c))->FUN_009803E0(chars, flags);
        ++obj->refs;
        value = (Value*)self->unk04;
        if (value->type >= 5) value->FUN_00983360();
        value->type = 5;
        *(RefObj**)((char*)value + 4) = obj;
        ++*(volatile int*)&obj->refs;
        if (--*(volatile int*)&obj->refs == 0) obj->FUN_009802B0();
        StringNode* node = output;
        if (InterlockedExchangeAdd(&node->refs, -1) - 1 == 0) GMemory::Free(node);
        RefObj* p = str;
        if (--p->refs == 0) p->FUN_009802B0();
    }
}

