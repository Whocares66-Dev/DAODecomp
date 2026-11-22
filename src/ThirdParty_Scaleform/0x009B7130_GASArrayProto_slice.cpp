#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#define State EnvironmentState
#define GFxLogConstants EnvironmentLogConstants
#define GFxLogBase EnvironmentLogBase
#include "GASEnvironment.h"
#undef GFxLogBase
#undef GFxLogConstants
#undef State  // verified class header (tools/adopt.py)
struct GASObject;
struct GASArrayObject;
struct GASString { void* node; };
struct Dispatch { void* retain; void (__fastcall *release)(GASArrayObject*, int); };
struct GASArrayObject { int unk0, unk4; Dispatch* unk8; char pad[0x28]; void** values; int size; void FUN_009B6F70(const void*); void FUN_009B6FB0(); };
struct ValueMethods { double FUN_00983A20(GASEnvironment*); void FUN_00984200(GASArrayObject*); };
struct CallMethods { bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); ValueMethods* FUN_00983430(unsigned); };
GASArrayObject* __fastcall FUN_0093ACF0(GASEnvironment*, void*, GASObject*, const GASString&, int, int);
__forceinline GASObject* GetConstructor(GASEnvironment* env) { return (GASObject*)(reinterpret_cast<GASGlobalContext*>(reinterpret_cast<unsigned&>(env->unk78)))->o290; }
__forceinline GASArrayObject* MakeArray(GASEnvironment* e, const GASString& name) { GASObject* constructor = GetConstructor(e); return FUN_0093ACF0(e, constructor, constructor, name, 0, -1); }
class GASArrayProto { public: static void slice(GASFnCall*); };
// FUNCTION: 0x009B7130
void GASArrayProto::slice(GASFnCall* fn) {
 if (!((CallMethods*)fn)->FUN_00982E20(7)) { ((CallMethods*)fn)->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = fn->unk08 ? (GASArrayObject*)((char*)fn->unk08 - 16) : 0;
 int start = 0; int end = array->size;
 if (fn->unk1C >= 1) { start = (int)((CallMethods*)fn)->FUN_00983430(0)->FUN_00983A20(((GASEnvironment*)fn->unk18)); if (start < 0) { start += array->size; if (start < 0) start = 0; } if (start > array->size) start = array->size; }
 if (fn->unk1C >= 2) { end = (int)((CallMethods*)fn)->FUN_00983430(1)->FUN_00983A20(((GASEnvironment*)fn->unk18)); if (end < 0) { end += array->size; if (end < 0) end = 0; } if (end > array->size) end = array->size; }
 GASGlobalContext* c = (GASGlobalContext*)((GASEnvironment*)fn->unk18)->unk78;
 GASArrayObject* result = MakeArray(((GASEnvironment*)fn->unk18), *(GASString*)((char*)c + 0x18));
 if (result) { for (; start < end; ++start) { void* v = array->values[start]; if (v) result->FUN_009B6F70(v); else result->FUN_009B6FB0(); } }
 ((ValueMethods*)fn->unk04)->FUN_00984200(result);
 if (result) result->unk8->release(result, 0);
}

