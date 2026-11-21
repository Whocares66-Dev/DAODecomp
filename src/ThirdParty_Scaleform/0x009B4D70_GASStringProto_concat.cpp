#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void __stdcall Free(void*); }
struct RefObj { const char* text; int unk4, unk8, unkC, unk10, unk14; void FUN_009802B0(); };
struct GASEnvironment;
struct GASValue { unsigned char type; char pad[3]; RefObj* value; void FUN_00983360(); int* FUN_00983980(int*, GASEnvironment*, int) const; };
struct Data { unsigned length, capacity; volatile LONG refs; char text[1]; };
struct RCPtr { Data* p; void FUN_0090F970(const char*); };
void* FUN_0090F320(const char*, unsigned);
struct StringManager { RefObj* FUN_009803E0(const char*, unsigned); };
struct GASEnvironment { char pad[0x78]; char* context; };
struct Args { int unk0; GASValue* result; char* object; char pad[12]; GASEnvironment* env; int count; };
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct State {};
char* __fastcall FUN_00983430(State*, void*, unsigned);
class GASStringProto { public: static void concat(Args*); };
struct View { const char* p; unsigned n; }; __forceinline View GetView(Data* s) { View v; v.n=s->length & 0x7fffffff; v.p=s->text; return v; }
// FUNCTION: 0x009B4D70
void GASStringProto::concat(Args* args) {
 if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args, 8)) { ((FUN_00982E40*)args)->Run("String", 0, 0); return; }
 char* obj = args->object ? args->object - 0x10 : 0;
 RefObj* initial = *(RefObj**)(obj + 0x30);
 RefObj* temp;
 RCPtr str;
 ((void* (__thiscall *)(RCPtr*, const char*, unsigned))FUN_0090F320)(&str, initial->text, initial->unk14);
 for (int i=0; i<args->count; ++i) {

   ((GASValue*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args,i))->FUN_00983980((int*)&temp,args->env,-1);
   str.FUN_0090F970(temp->text);
   RefObj* q = temp; --q->unkC; _ReadWriteBarrier(); if (!q->unkC) q->FUN_009802B0();
 }
 Data* source=str.p; GASEnvironment* env=args->env; View v=GetView(source); RefObj* result=((StringManager*)(env->context+0x23c))->FUN_009803E0(v.p,v.n);
 ++result->unkC;
 GASValue* out = args->result;
 if (out->type >= 5) out->FUN_00983360();
 out->type=5; out->value=result; ++result->unkC; _ReadWriteBarrier();
 --result->unkC; if (!result->unkC) result->FUN_009802B0();
 Data* data=str.p; if (InterlockedExchangeAdd(&data->refs,-1)-1==0) GMemory::Free(data);
}



