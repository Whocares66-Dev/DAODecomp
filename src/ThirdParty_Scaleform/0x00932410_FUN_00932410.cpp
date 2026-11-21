#include <windows.h>
class RefObj { public: const char* text; int unk4[2]; int refs; unsigned flags; int length; void FUN_009802B0(); };
class Value { public: unsigned char type; char pad[3]; RefObj* obj; void FUN_00983360(); };
class Lookup { public: RefObj* FUN_009803E0(const char*, unsigned); };
class GASEnvironment { public: char pad[0x78]; void* unk78; };
class GASValue { public: RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const; };
struct State { int unk0; Value* value; int pad8[4]; GASEnvironment* env; int unk1c; GASValue* FUN_00983430(unsigned); };
struct StringNode { unsigned flags; int unk4; LONG refs; char text[1]; };
class ScaleformStringRef { public: RefObj* node; int GetLengthCached(); };
class Output;
int** __fastcall FUN_0090F280(int**);
void FUN_0090FED0(const char*, unsigned, Output*);
class GMemory { public: static void __stdcall Free(void*); };
// Converts the current value to text, decodes XML entities, and interns the result.
// FUNCTION: 0x00932410
void FUN_00932410(State* state)
{
    State* self = state;
    Value* value = self->value;
    value->FUN_00983360();
    value->type = 0;
    if (self->unk1c == 1) {
        RefObj* str;
        StringNode* output;
        self->FUN_00983430(0)->FUN_00983980(&str, self->env, -1);
        FUN_0090F280((int**)&output);
        const char* text = str->text;
        FUN_0090FED0(text, ((ScaleformStringRef*)&str)->GetLengthCached(), (Output*)&output);
        StringNode* input = output;
        unsigned flags = input->flags;
        void* lookup = self->env->unk78;
        flags &= 0x7fffffff;
        const char* __restrict chars = input->text;
        RefObj* obj = ((Lookup*)((char*)lookup + 0x23c))->FUN_009803E0(chars, flags);
        ++obj->refs;
        value = self->value;
        if (value->type >= 5) value->FUN_00983360();
        value->type = 5;
        value->obj = obj;
        ++*(volatile int*)&obj->refs;
        if (--*(volatile int*)&obj->refs == 0) obj->FUN_009802B0();
        StringNode* node = output;
        if (InterlockedExchangeAdd(&node->refs, -1) - 1 == 0) GMemory::Free(node);
        RefObj* p = str;
        if (--p->refs == 0) p->FUN_009802B0();
    }
}

