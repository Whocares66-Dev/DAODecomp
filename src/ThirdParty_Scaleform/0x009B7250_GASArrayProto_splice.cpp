#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#define State EnvironmentState
#define GFxLogConstants EnvironmentLogConstants
#define GFxLogBase EnvironmentLogBase
#include "GASEnvironment.h"
#undef GFxLogBase
#undef GFxLogConstants
#undef State
struct GASObject;
struct GASArrayObject;
struct GASString { void* node; };
struct Dispatch { void* retain; void (__fastcall *release)(GASArrayObject*, int); };
struct GASEnvironment;
struct GASArrayObject { int unk0, unk4; Dispatch* unk8; char pad[0x28]; void** values; int size; void FUN_009B6F70(const void*); void FUN_009B6FB0(); void FUN_009B68D0(int,int); void FUN_009B69D0(int,int); void FUN_009B6000(int,GASValue*); };
// Operations absent from the verified data declarations.
struct CallOperations { bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); GASValue* FUN_00983430(unsigned); };
struct ValueOperations { double FUN_00983A20(GASEnvironment*); void FUN_00984200(GASArrayObject*); void FUN_00983360(); };
GASArrayObject* __fastcall FUN_0093ACF0(GASEnvironment*, void*, GASObject*, const GASString&, int, int);
__forceinline GASObject* GetConstructor(GASEnvironment* env) { return (GASObject*)(reinterpret_cast<GASGlobalContext*>(reinterpret_cast<unsigned&>(env->unk78)))->o290; }
__forceinline GASArrayObject* MakeArray(GASEnvironment* e, const GASString& name) { GASObject* constructor = GetConstructor(e); return FUN_0093ACF0(e, constructor, constructor, name, 0, -1); }
class GASArrayProto { public: static void splice(GASFnCall*); };
// FUNCTION: 0x009B7250
void GASArrayProto::splice(GASFnCall* fn) {
 if (!((CallOperations*)fn)->FUN_00982E20(7)) { ((CallOperations*)fn)->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = fn->unk08 ? (GASArrayObject*)((char*)fn->unk08 - 16) : 0;
 if (!fn->unk1C) { GASValue* value = ((GASValue*)fn->unk04); ((ValueOperations*)value)->FUN_00983360(); value->type=0; return; }
 int start = (int)((ValueOperations*)((CallOperations*)fn)->FUN_00983430(0))->FUN_00983A20(((GASEnvironment*)fn->unk18));
 if (start < 0) { start += array->size; if (start < 0) start = 0; }
 if (start > array->size) start = array->size;
 int count = array->size - start;
 if (fn->unk1C >= 2) { count = (int)((ValueOperations*)((CallOperations*)fn)->FUN_00983430(1))->FUN_00983A20(((GASEnvironment*)fn->unk18)); if (count < 0) count=0; if (count + start >= array->size) count=array->size-start; }
 GASGlobalContext* c=(GASGlobalContext*)((GASEnvironment*)fn->unk18)->unk78;
 GASArrayObject* result=MakeArray(((GASEnvironment*)fn->unk18),*(GASString*)(c->pad14 + 4));
 if (!result) return;
 for (int i=0;i<count;++i) { void* v=array->values[start+i]; if (v) result->FUN_009B6F70(v); else result->FUN_009B6FB0(); }
 ((ValueOperations*)fn->unk04)->FUN_00984200(result);
 if (count) array->FUN_009B68D0(start,count);
 if (fn->unk1C >= 3) { array->FUN_009B69D0(start,fn->unk1C-2); for(int i=2;i<fn->unk1C;++i) array->FUN_009B6000(start+i-2,((CallOperations*)fn)->FUN_00983430(i)); }
 result->unk8->release(result,0);
}

