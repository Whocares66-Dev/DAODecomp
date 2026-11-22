#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct GASNumberObject;
void __fastcall FUN_009808A0(int*);
void __fastcall FUN_00980BF0(State*);
struct FUN_00980C80_owner { void* unk0; void* unk4; unsigned char unk8; void FUN_00980E50(const FUN_00980C80_owner&); };
struct GASValue : FUN_00980C80_owner {
 void FUN_00980E00(const GASValue*, unsigned char);
 void FUN_00983ED0(const GASValue*);
};
// Passed on the stack; the callee ignores the other fastcall register.
struct ValueArgument { const Value* p; };
void __fastcall FUN_00983480(Value*, ValueArgument);
struct GASObject {
 void* unk0; void* parent; char pad[0x28]; GASValue value30; GASValue value3c;
 bool vfunction14(GASEnvironment*, int**, GASValue*);
 bool vfunction8(GASEnvironment*, int**, Value*);
};
template<class T, class E> struct GASPrototype : GASObject { bool FUN_009B33F0(GASEnvironment*, int**, GASValue*); };
// Looks up either of two environment-dependent names, returning the corresponding value.
// FUNCTION: 0x009B33F0
bool GASPrototype<GASNumberObject,GASEnvironment>::FUN_009B33F0(GASEnvironment* env, int** name, GASValue* out) {
 int** p = (int**)((char*)(*(int**)env) + 0x128);
 bool first;
 if ((*((unsigned char*)env + 4)) > 6) first = *p == *name;
 else {
  if (!(*name)[2]) FUN_009808A0(*name);
  first = (*p)[2] == (*name)[2];
 }
 if (!first) {
  p = (int**)((char*)(*(int**)env) + 0x124);
  bool second;
  if ((*((unsigned char*)env + 4)) > 6) second = *p == *name;
  else {
   if (!(*name)[2]) FUN_009808A0(*name);
   second = (*p)[2] == (*name)[2];
  }
  if (!second) return GASObject::vfunction14(env,name,out);
 }
 int srcStorage[4]; Value& src = *(Value*)srcStorage; src.type = 0; src.pad[0] = 0;
 int resultStorage[4]; Value& result = *(Value*)resultStorage; result.type = 10;
 if (GASObject::vfunction8(env,name,&src)) { ValueArgument arg = { &src }; FUN_00983480(&result,arg); }
 if (result.type != 10) { ValueArgument arg = { &result }; FUN_00983480((Value*)out,arg); }
 else {
  GASValue state; state.FUN_00980E00(&value30,0);
  if(first) state.FUN_00980E50(value3c);
  else {
   GASValue temp; temp.FUN_00980E00(&value30,0);
   state.FUN_00980E50(temp);
   FUN_00980BF0((State*)&temp);
  }
  if (!state.unk0) {
   void* pparent = parent;
   if (pparent) {
    void* iface = (char*)pparent + 0x10;
    bool r = ((bool (__thiscall *)(void*,GASEnvironment*,int**,GASValue*))(*(void***)iface)[13])(iface,env,name,out);
    FUN_00980BF0((State*)&state);
    if (result.type >= 5) result.FUN_00983360();
    if (src.type >= 5) src.FUN_00983360();
    return r;
   }
  }
  out->FUN_00983ED0(&state);
  FUN_00980BF0((State*)&state);
 }
 if (result.type >= 5) result.FUN_00983360();
 if (src.type >= 5) src.FUN_00983360();
 return true;
}
