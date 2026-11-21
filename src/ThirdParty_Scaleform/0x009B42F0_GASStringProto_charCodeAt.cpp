#include <intrin.h>
#pragma pack(push, 4)
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); double FUN_00983A20(void*); __forceinline void SetNumber(double n) { if(type>=5) FUN_00983360(); type=3; number=n; } };
#pragma pack(pop)
struct ScaleformStringRef { int GetLengthCached(); };
struct Object { unsigned FUN_0097FD20(int); };
struct Args { int unk0; Value* result; char* object; char pad[12]; void* env; int count; };
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct State {};
char* __fastcall FUN_00983430(State*, void*, unsigned);
struct GASNumberCtorFunction { static double NaN(); };
class GASStringProto { public: static void charCodeAt(Args*); };
// FUNCTION: 0x009B42F0
void GASStringProto::charCodeAt(Args* args) {
 if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args, 8)) { ((FUN_00982E40*)args)->Run("String", 0, 0); return; }
 char* obj = args->object ? args->object - 0x10 : 0;
 ScaleformStringRef* str = (ScaleformStringRef*)(obj + 0x30);
 int index;
 if(args->count>=1 && (index=(int)((Value*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args,0))->FUN_00983A20(args->env))>=0 && index<str->GetLengthCached()) {
 args->result->SetNumber((double)((Object*)str)->FUN_0097FD20(index));
 } else { args->result->SetNumber(GASNumberCtorFunction::NaN()); }
 }
 