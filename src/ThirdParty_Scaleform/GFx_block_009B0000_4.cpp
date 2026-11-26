#include <windows.h>

class GMemory { public: static void __stdcall Free(void*); };
struct RefObj { char pad[12]; volatile int refs; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; RefObj* obj; void FUN_00983360(); double FUN_00983A20(void*); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
struct Context { char pad[0x23c]; FUN_009804B0Receiver receiver; };
struct Env { char pad[0x78]; Context* context; };
struct State { char pad[4]; Value* result; char* obj; char padc[12]; Env* env; int count; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); Value* FUN_00983430(unsigned); };
struct ScaleformObject { const char* FUN_009B2FF0(int**, int); };
int** __fastcall FUN_0090F280(int**);
bool __fastcall FUN_00982E20(void*, void*, int);
void __fastcall FUN_00982E40(void*, void*, const char*, int, int);
Value* __fastcall FUN_00983430(State*, void*, unsigned);
__forceinline void ReleaseText(int* p) { if (InterlockedExchangeAdd((LONG*)p + 2, -1) - 1 == 0) GMemory::Free(p); }
// Converts an optional numeric argument and returns a Number object.

class GASObject { public: GASObject(int); };
struct GASNumberObject : GASObject {
    int pad[12];
    double value;
    int pad38[2];
    static void* vftable;
    static void* vftable_at_10;
    GASNumberObject(int);
};
int** __fastcall FUN_0090F280(int** p);
struct Source;
struct FUN_009B2FA0_Class { void FUN_009B2FA0(Source*); };

struct Inner { int pad[4]; void FUN_009B3B70(int,int,int,int,int); };
struct Obj { int pad0[4]; Inner inner; int pad1[399]; void FUN_009B3D60(int,int,int); };

// From src/ThirdParty_Scaleform/0x009B3010_FUN_009B3010.cpp
// FUNCTION: 0x009B3010
void FUN_009B3010(State* state) {
    if (!state->FUN_00982E20(9)) { state->FUN_00982E40("Number", 0, 0); return; }
    ScaleformObject* object = state->obj ? (ScaleformObject*)(state->obj - 16) : 0;
    int* text;
    int number = 10;
    FUN_0090F280(&text);
    if (state->count > 0) number = (int)state->FUN_00983430(0)->FUN_00983A20(state->env);
    const char* result = object->FUN_009B2FF0(&text, number);
    RefObj* ref = state->env->context->receiver.FUN_009804B0(result);
    ++ref->refs;
    Value* value = state->result;
    if (value->type >= 5) value->FUN_00983360();
    value->type = 5;
    value->obj = ref;
    ++ref->refs;
    if (--ref->refs == 0) ref->FUN_009802B0();
    ReleaseText(text);
}

// From src/ThirdParty_Scaleform/0x009B32A0_FUN_009B32A0.cpp
// FUNCTION: 0x009B32A0
GASNumberObject::GASNumberObject(int arg) : GASObject(0) {
    value = 0.0;
    *(void**)this = &GASNumberObject::vftable;
    *(void**)((char*)this + 0x10) = &GASNumberObject::vftable_at_10;
    FUN_0090F280((int**)((char*)this + 0x38));
    ((FUN_009B2FA0_Class*)this)->FUN_009B2FA0((Source*)arg);
}

// From src/ThirdParty_Scaleform/0x009B3D60_FUN_009B3D60.cpp
// FUNCTION: 0x009B3D60
void Obj::FUN_009B3D60(int id, int a, int b) {
    if ((unsigned)id <= 0xe4) {
        int byteIndex = id >> 3;
        int scaled = byteIndex << 3;
        int bitIndex = id - scaled;
        ((unsigned char*)this)[0x65c + byteIndex] &= (unsigned char)~(1 << bitIndex);
        inner.FUN_009B3B70(id, a, 0, 6, b);
    }
}
