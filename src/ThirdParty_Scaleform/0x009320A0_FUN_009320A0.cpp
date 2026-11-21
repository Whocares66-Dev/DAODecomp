#include <stddef.h>
namespace GMemory { void* __stdcall Alloc(unsigned); }
__forceinline void* operator new(size_t n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1] = 0x56471e89; ((int*)p)[2] = 0x9fe1234a; } return p; }
struct Value { char type; void FUN_00983360(); unsigned FUN_00983CF0(void*); };
struct GASValue { void FUN_00983ED0(const GASValue*); };
struct State { int pad; GASValue* result; int pad8[4]; void* context; int count; };
char* __fastcall FUN_00983430(State*, void*, unsigned);
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);
void __fastcall FUN_00980BF0(State*);
void FUN_00932040();
struct GASFunctionObject { int pad; int unk4; int unk8; GASFunctionObject() : unk4(0x56471e89), unk8(0x9fe1234a) {} };
struct GASCFunctionObject : GASFunctionObject { char padC[40]; GASCFunctionObject(int*) throw(); };
typedef void (__fastcall *Release)(GASCFunctionObject*, int);
// These helpers ignore EDX: their effective ABI is ECX plus stack arguments.
typedef char* (__thiscall *GetArgument)(State*, unsigned);
typedef void (__thiscall *InitFunctionValue)(char*, void*, unsigned char);
// Sets the result to a callback function object when the arguments are 800 and 2.
// FUNCTION: 0x009320A0
void FUN_009320A0(State* s) {
    Value* result = (Value*)s->result;
    result->FUN_00983360();
    result->type = 0;
    if (s->count >= 2) {
        unsigned a = ((Value*)((GetArgument)FUN_00983430)(s, 0))->FUN_00983CF0(s->context);
        unsigned b = ((Value*)((GetArgument)FUN_00983430)(s, 1))->FUN_00983CF0(s->context);
        if (a == 800 && b == 2) {
            GASCFunctionObject* p = new GASCFunctionObject((int*)FUN_00932040);
            {
                int temp[3];
                ((InitFunctionValue)FUN_00980BA0)((char*)temp, p, 0);
                s->result->FUN_00983ED0((GASValue*)temp);
                FUN_00980BF0((State*)temp);
            }
            if (p) return (*(Release**)((char*)p + 8))[1](p, 0);
        }
    }
}


