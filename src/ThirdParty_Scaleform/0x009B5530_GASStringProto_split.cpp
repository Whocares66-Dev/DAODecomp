#include <intrin.h>
struct RefObj { char* text; int unk4, unk8, unkC; void FUN_009802B0(); };
struct GASEnvironment { char pad[0x78]; struct Context* context; };
struct Context { int pad[4]; RefObj* empty; };
struct Object { int pad[2]; struct ObjectVtable* vtable; };
struct ObjectVtable { int unk0; void (__fastcall *release)(Object*, int); };
struct GASValue { RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const; double FUN_00983A20(GASEnvironment*); void FUN_00984200(Object*); };
struct Args { int unk0; GASValue* result; char* object; char pad[12]; GASEnvironment* env; int count; };
bool __fastcall FUN_00982E20(void*, void*, int);
struct FUN_00982E40 { void Run(const char*, int, int); };
struct State {};
char* __fastcall FUN_00983430(State*, void*, unsigned);
Object** FUN_009B4FA0(Object**, GASEnvironment*, void*, char*, int);
class GASStringProto { public: static void split(Args*); };
// FUNCTION: 0x009B5530
void GASStringProto::split(Args* args) {
 if (!((bool (__thiscall *)(void*, int))FUN_00982E20)(args, 8)) { ((FUN_00982E40*)args)->Run("String", 0, 0); return; }
 union { char* obj; Object* result; } local;
 local.obj = args->object ? args->object - 0x10 : 0;
 char* separator = 0;
 RefObj* ref = args->env->context->empty; ++ref->unkC;
 if (args->count >= 1) {
  RefObj* tmp;
  RefObj* next = *((GASValue*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args, 0))->FUN_00983980(&tmp, args->env, -1);
  ++next->unkC;
  if (--ref->unkC == 0) ref->FUN_009802B0();
  RefObj* q = tmp; --q->unkC; _ReadWriteBarrier(); ref = next; if (q->unkC == 0) q->FUN_009802B0();
  separator = next->text;
 }
 int limit = 0x3fffffff;
 if (args->count >= 2) { limit = (int)((GASValue*)((char* (__thiscall *)(void*, unsigned))FUN_00983430)(args, 1))->FUN_00983A20(args->env); if (limit < 0) limit = 0; }
 
 FUN_009B4FA0(&local.result, args->env, local.obj + 0x30, separator, limit);
 Object* result = local.result;
 args->result->FUN_00984200(result);
 if (result) result->vtable->release(result, 0);
 if (--ref->unkC == 0) ref->FUN_009802B0();
}



