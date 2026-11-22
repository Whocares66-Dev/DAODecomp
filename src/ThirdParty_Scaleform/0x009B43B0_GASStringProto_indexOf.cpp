#include <intrin.h>
struct RefObj { char* text; int pad[2]; int refs; void FUN_009802B0(); };
struct ScaleformStringRef { RefObj* p; int GetLengthCached(); };
#pragma pack(push,4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); double FUN_00983A20(void*); int* FUN_00983980(int*, void*, int) const; void Set(int); __forceinline void SetNumber(double n) { if(type>=5) FUN_00983360(); type=3; number=n; } };
#pragma pack(pop)
struct Args { int unk0; Value* result; char* object; char pad[12]; void* env; int count; };
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct State {};
char* __fastcall FUN_00983430(State*, void*, unsigned);
int __stdcall FUN_0090E7B0(char**);
class GASStringProto { public: static void indexOf(Args*); };
// FUNCTION: 0x009B43B0
void GASStringProto::indexOf(Args* args) {
 if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args,8)) { ((FUN_00982E40*)args)->Run("String",0,0); return; }
 char* needle;
 char* obj = args->object ? args->object - 0x10 : 0;
 if (args->count < 1) { args->result->SetNumber(-1.0); return; }
 RefObj* h;
 ((Value*)((char* (__thiscall *)(void*,unsigned))FUN_00983430)(args,0))->FUN_00983980((int*)&h,args->env,-1);
 if (((ScaleformStringRef*)&h)->GetLengthCached() == 0) { args->result->SetNumber(0.0); RefObj* q=h; --q->refs; _ReadWriteBarrier(); if(*(int*)((char*)q+12)==0) q->FUN_009802B0(); return; }
 else {
  needle = h->text;
  char* haystack = (*(RefObj**)(obj+0x30))->text;
  int start = 0;
  if (args->count > 1) start = (int)((Value*)((char* (__thiscall *)(void*,unsigned))FUN_00983430)(args,1))->FUN_00983A20(args->env);
  int first = FUN_0090E7B0(&needle);
  int index = 0;
  int ch = FUN_0090E7B0(&haystack);
  while (ch) {
   if (index >= start && ch == first) {
    char* a = haystack; char* b = needle;
    int x = FUN_0090E7B0(&a); int y = FUN_0090E7B0(&b);
    while (x) { if (!y) goto found; if (x != y) break; x = FUN_0090E7B0(&a); y = FUN_0090E7B0(&b); }
    if (!y) { found: args->result->Set(index); RefObj* q=h; --q->refs; _ReadWriteBarrier(); if(*(int*)((char*)q+12)==0) q->FUN_009802B0(); _ReadWriteBarrier(); return; }
    if (!x) { args->result->Set(-1); RefObj* q=h; --q->refs; _ReadWriteBarrier(); if(*(int*)((char*)q+12)==0) q->FUN_009802B0(); _ReadWriteBarrier(); return; }
   }
   ++index; ch = FUN_0090E7B0(&haystack);
  }
  args->result->SetNumber(-1.0);
 }
 done: RefObj* q=h; --q->refs; _ReadWriteBarrier(); if(*(int*)((char*)q+12)==0) q->FUN_009802B0(); _ReadWriteBarrier();
}
