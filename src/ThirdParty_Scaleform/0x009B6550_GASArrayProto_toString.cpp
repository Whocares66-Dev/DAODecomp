#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#define State EnvironmentState
#define GFxLogConstants EnvironmentLogConstants
#define GFxLogBase EnvironmentLogBase
#include "GASEnvironment.h"
#undef State
#undef GFxLogConstants
#undef GFxLogBase  // verified class header (tools/adopt.py)
class RefObj { public: char* text; int unk4, unk8, refs; void FUN_009802B0() throw(); };
class FUN_009804B0Receiver { public: RefObj* FUN_009804B0(const char*) throw(); };
class GASStringContext { public: char pad[0x10]; RefObj* empty; char pad14[0x228]; FUN_009804B0Receiver receiver; };
class GASValueOperations { public: void FUN_00983360() throw(); };
class GASArrayObject { public: bool FUN_009B6520() throw(); const char* FUN_009B5F30(GASEnvironment*, const char*) throw(); };
class GASFnCallOperations { public: bool FUN_00982E20(int); void FUN_00982E40(const char*,int,int); };
class FUN_009B5D70 { public: GASArrayObject* ptr; FUN_009B5D70(GASArrayObject*) throw(); void FUN_009B5D80() throw(); ~FUN_009B5D70() throw() { FUN_009B5D80(); } };
class GASArrayProto { public: static void toString(GASFnCall*); };
// FUNCTION: 0x009B6550
void GASArrayProto::toString(GASFnCall* fn) {
 if (!((GASFnCallOperations*)fn)->FUN_00982E20(7)) { ((GASFnCallOperations*)fn)->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = fn->unk08 ? (GASArrayObject*)((char*)fn->unk08 - 16) : 0;
 FUN_009B5D70 guard(array);
 if (array->FUN_009B6520()) {
  GASStringContext* context = ((GASStringContext*)((GASEnvironment*)fn->unk18)->unk78);
  GASValue* result = (GASValue*)fn->unk04;
  if (result->type >= 5) ((GASValueOperations*)result)->FUN_00983360();
  result->type = 5; (*(RefObj**)(result->pad + 3)) = context->empty; ++(*(RefObj**)(result->pad + 3))->refs; return;
 } else {
  const char* text = array->FUN_009B5F30((GASEnvironment*)fn->unk18, ",");
  RefObj* str = ((GASStringContext*)((GASEnvironment*)fn->unk18)->unk78)->receiver.FUN_009804B0(text);
  ++*(volatile int*)&str->refs;
  GASValue* result = (GASValue*)fn->unk04;
  if (result->type >= 5) ((GASValueOperations*)result)->FUN_00983360();
  result->type = 5; (*(RefObj**)(result->pad + 3)) = str; ++*(volatile int*)&str->refs;
  if (--*(volatile int*)&str->refs == 0) str->FUN_009802B0();
 }
}




