#include <intrin.h>
struct RefObj { int pad[3]; int unkC; void FUN_009802B0(); };
struct ScaleformThing { RefObj** FUN_00980650(RefObj**, unsigned); };
struct Value { unsigned char type; char pad[3]; RefObj* value; void FUN_00983360(); double FUN_00983A20(void*); };
struct ScaleformStringRef { int GetLengthCached(); };
struct Object { unsigned FUN_0097FD20(int); };
struct Context { char pad[0x10]; RefObj* empty; };
struct Env { char pad[0x78]; Context* context; };
struct Args { int unk0; Value* result; char* object; char pad[12]; Env* env; int count; };
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct State {};
char* __fastcall FUN_00983430(State*, void*, unsigned);
class GASStringProto { public: static void charAt(Args*); };
// FUNCTION: 0x009B4C60
void GASStringProto::charAt(Args* args) {
 if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args, 8)) { ((FUN_00982E40*)args)->Run("String", 0, 0); return; }
 char* obj = args->object ? args->object - 0x10 : 0;
 ScaleformStringRef* str = (ScaleformStringRef*)(obj + 0x30);
 RefObj* h = args->env->context->empty; ++h->unkC;
 int index = (int)((Value*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args,0))->FUN_00983A20(args->env);
 if(index >= 0 && index < str->GetLengthCached()) {
  RefObj* temp; RefObj** p = ((ScaleformThing*)&h)->FUN_00980650(&temp, ((Object*)str)->FUN_0097FD20(index));
  RefObj* v = *p; ++v->unkC;
  RefObj* old = h; --old->unkC; _ReadWriteBarrier(); if (!old->unkC) old->FUN_009802B0();
  old = temp; h = v; --old->unkC; _ReadWriteBarrier(); if (!old->unkC) old->FUN_009802B0();
 }
 Value* result = args->result; if(result->type >= 5) result->FUN_00983360(); result->type = 5; result->value = h; ++h->unkC;
 RefObj* q = h; --q->unkC; _ReadWriteBarrier(); if (!q->unkC) q->FUN_009802B0();
}
