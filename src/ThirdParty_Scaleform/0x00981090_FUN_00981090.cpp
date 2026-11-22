// The call and object headers publish different auxiliary GASValue layouts.
#define GASValue GASFnCallValue
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#undef GASValue
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
void __fastcall FUN_00980BF0(State*) throw();
void __fastcall FUN_00981020(State*) throw();
inline GASFnCall::~GASFnCall() { FUN_00980BF0(&unk0C); }
template<class T> struct GRefCountBase { virtual ~GRefCountBase() throw(); int pad4[3]; };
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface { int pad18[8]; int unk38; };
struct GASCFunctionObject {
 char pad0[0x30]; void (__cdecl *unk30)(GASFnCall*) throw();
 void FUN_00981090(GASFnCall*,int,int);
};
// Dispatches a native function with an adjusted call context when needed.
// FUNCTION: 0x00981090
void GASCFunctionObject::FUN_00981090(GASFnCall* args,int,int) {
 if (unk30) {
  GASObjectInterface* obj = (GASObjectInterface*)args->unk08;
  // This native predicate returns a byte, despite the header's void slot type.
  typedef bool (__thiscall *Predicate)(GASObjectInterface*);
  if (obj && (*reinterpret_cast<Predicate**>(obj))[17](obj)) {
   GASObject* object = static_cast<GASObject*>(obj);
   int storage[9];
   GASFnCall* call = (GASFnCall*)storage;
   call->GASFnCall::GASFnCall(args->unk04,object->unk38,args->unk18,args->unk1C,args->unk20);
   unk30(call);
   FUN_00981020((State*)object);
   call->GASFnCall::~GASFnCall();
  } else unk30(args);
 }
}

