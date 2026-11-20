#include <intrin.h>
struct RefObj { int pad[3]; int unkC; void FUN_009802B0(); };
struct Handle { RefObj* value; };
struct Wrapper { Handle* FUN_00980B30(Handle*); };
struct Value { unsigned char type; char pad[3]; RefObj* value; void FUN_00983360(); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Args { int unk0; Value* result; char* object; };
bool __fastcall FUN_00982E20(void*, void*, int);
class GASStringProto { public: static void toLowerCase(Args*); };
// FUNCTION: 0x009B4950
void GASStringProto::toLowerCase(Args* args) {
    if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args, 8)) {
        ((FUN_00982E40*)args)->Run("String", 0, 0);
        return;
    }
    char* object = args->object ? args->object - 0x10 : 0;
    Handle h;
    Handle* p = ((Wrapper*)(object + 0x30))->FUN_00980B30(&h);
    Value* result = args->result;
    if (result->type >= 5) result->FUN_00983360();
    result->type = 5;
    result->value = p->value;
    ++result->value->unkC;
    RefObj* q = h.value; --q->unkC; _ReadWriteBarrier(); if (q->unkC == 0) q->FUN_009802B0();
}



