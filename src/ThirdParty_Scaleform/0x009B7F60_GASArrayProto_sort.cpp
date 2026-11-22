#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
struct State { int a,b,c; void FUN_00980BA0(void*, unsigned char); void FUN_00980BF0(); void FUN_00980E00(const State*, unsigned char); void FUN_00980E50(const State&); bool FUN_00980F10(int); };
struct GASObject;
struct GASArrayObject;
struct GASString { void* node; };
GASArrayObject* __fastcall FUN_0093ACF0(GASEnvironment*, void*, GASObject*, const GASString&, int, int);
class GASArrayObject;
class GASFnCall {
public:
 int unk0; GASValue* result; GASObjectInterface* object; int unkC, unk10, unk14; GASEnvironment* env; int nargs;
 bool FUN_00982E20(int); void FUN_00982E40(const char*,int,int);
 GASValue* FUN_00983430(unsigned);
};
struct GASGlobalContext { char pad[0x18]; GASString arrayName; char pad1C[0x274]; GASObject* receiver; };
struct GASStringContext { GASGlobalContext* global; };
__forceinline GASStringContext& Context(GASEnvironment* env) { return *(GASStringContext*)((char*)env + 0x78); }
__forceinline GASArrayObject* MakeArray(GASEnvironment* env, const GASString& name) {
    GASObject* constructor = Context(env).global->receiver;
    return FUN_0093ACF0(env,constructor,constructor,name,0,-1);
}
class GASArrayObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
 char pad[0x18]; int unk30; GASValue** values; int size;
 void FUN_009B6870(const GASArrayObject&);
 void FUN_009B5ED0(); void FUN_009B6E20();
 void FUN_009B7E90(void*);
};
struct Comparator {
 GASObjectInterface* ptr; int flags; State func; GASEnvironment* env; int count;
 __forceinline Comparator(GASObjectInterface* p, int f, State& s, GASEnvironment* e, int c) { ptr=p; flags=f; func.FUN_00980E00(&s,0); env=e; count=c; }
 int FUN_009B73F0(GASValue*, GASValue*);
};
class GASArrayProto { public: static void sort(GASFnCall*); };
void FUN_00983A20();
typedef double (__thiscall *ToNumber)(GASValue*,GASEnvironment*);
void FUN_00984200();
typedef void (__thiscall *SetObject)(GASValue*, GASArrayObject*);
__forceinline bool IsFunction(GASValue* v) { if (v->type == 8) return true; if (v->type == 11) return true; return false; }
__forceinline void ParseSortArgs(GASFnCall* fn, State& func, int& flags) {
 if (fn->nargs >= 1) {
  GASValue* v = fn->FUN_00983430(0);
  if (IsFunction(v)) {
   State tmp;
   func.FUN_00980E50(*(State*)fn->FUN_00983430(0)->FUN_00983020((GASValue*)&tmp,(unsigned)fn->env));
   tmp.FUN_00980BF0();
  } else {
   flags = (int)((ToNumber)FUN_00983A20)(fn->FUN_00983430(0),fn->env);
  }
 }
}
// FUNCTION: 0x009B7F60
void GASArrayProto::sort(GASFnCall* fn) {
 if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = static_cast<GASArrayObject*>(fn->object);
 State func;
 func.FUN_00980BA0(0,0);
 int flags = 0;
 ParseSortArgs(fn,func,flags);
 if (func.FUN_00980F10(0) && fn->nargs >= 2)
  flags = (int)((ToNumber)FUN_00983A20)(fn->FUN_00983430(1),fn->env);
 GASGlobalContext* global = Context(fn->env).global;
 GASArrayObject* sorted = MakeArray(fn->env,global->arrayName);
 if (!sorted) { func.FUN_00980BF0(); return; }
 {
  sorted->FUN_009B6870(*array);
  Comparator cmp(static_cast<GASObjectInterface*>(sorted),flags,func,fn->env,array->unk30);
  sorted->FUN_009B7E90(&cmp);
  if (flags & 4) {
   for (int i=1; i<sorted->size; ++i) {
    GASValue* current = sorted->values[i];
    GASValue* prev = sorted->values[i-1];
    if (cmp.FUN_009B73F0(prev, current) == 0) {
     GASValue* result = fn->result;
     if (result->type >= 5) result->FUN_00983360();
     result->type=4; result->data0=0;
     sorted->FUN_009B6E20();
     goto done;
    }
   }
  }
  if (flags & 8) {
   sorted->FUN_009B5ED0();
   ((SetObject)FUN_00984200)(fn->result,sorted);
  } else {
   array->FUN_009B6870(*sorted);
   sorted->FUN_009B6E20();
   ((SetObject)FUN_00984200)(fn->result,array);
  }
 done:
  cmp.func.FUN_00980BF0();
  GASObjectInterface::Data* p = (GASObjectInterface::Data*)sorted;
  p->unk8->release(p,0);
 }
 func.FUN_00980BF0();
}