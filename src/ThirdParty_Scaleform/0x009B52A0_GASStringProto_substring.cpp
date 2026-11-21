#include <intrin.h>
struct RefObj { int pad[3]; int unkC; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; RefObj* value; void FUN_00983360(); double FUN_00983A20(void*); void FUN_0091F9A0(int**); };
struct ScaleformStringRef { int GetLengthCached(); };
struct Env { char pad[0x78]; int* unk78; };
struct Args { int unk0; Value* result; char* object; char pad[12]; Env* env; int count; };
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct State {};
char* __fastcall FUN_00983430(State*, void*, unsigned);
int** FUN_009B4790(int**, ScaleformStringRef*, int, int);
class GASStringProto { public: static void substring(Args*); };
// FUNCTION: 0x009B52A0
void GASStringProto::substring(Args* args) {
 if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args, 8)) { ((FUN_00982E40*)args)->Run("String", 0, 0); return; }
 char* obj = args->object ? args->object - 0x10 : 0;
 int start = 0, end = -1;
 if (args->count >= 1) start = (int)((Value*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args, 0))->FUN_00983A20(args->env);
 if (args->count >= 2) {
   end = (int)((Value*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args, 1))->FUN_00983A20(args->env);
   if (end < start) {
     if (start >= ((ScaleformStringRef*)(obj + 0x30))->GetLengthCached()) { args->result->FUN_0091F9A0((int**)(args->env->unk78 + 4)); return; }
     int t = start; start = end; end = t;
   }
   if (start < 0) start = 0;
   end -= start;
 }
 RefObj* h; int** p = FUN_009B4790((int**)&h, (ScaleformStringRef*)(obj + 0x30), start, end);
 Value* result = args->result; if (result->type >= 5) result->FUN_00983360(); result->type = 5; result->value = (RefObj*)*p; ++result->value->unkC;
 RefObj* q = h; --q->unkC; _ReadWriteBarrier(); if (q->unkC == 0) q->FUN_009802B0();
}
