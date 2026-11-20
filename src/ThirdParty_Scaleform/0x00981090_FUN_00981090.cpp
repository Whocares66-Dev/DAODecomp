struct State;
void __fastcall FUN_00980BF0(State*) throw();
void __fastcall FUN_00981020(State*) throw();
struct GASValue { int a,b,c; };
struct GASFnCall {
 virtual ~GASFnCall() throw();
 int unk4, unk8; GASValue unkC; int unk18,unk1C,unk20;
 GASFnCall(int,int,int,int,int) throw();
};
inline GASFnCall::~GASFnCall() throw() { FUN_00980BF0((State*)&unkC); }
struct GASObjectInterface {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual void v16(); virtual bool v17();
 int pad4[9]; int unk28;
};
template<class T> struct GRefCountBase { virtual ~GRefCountBase() throw(); int pad4[3]; };
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {};
struct GASCFunctionObject {
 char pad0[0x30]; void (__cdecl *unk30)(GASFnCall*) throw();
 void FUN_00981090(GASFnCall*,int,int);
};
// Dispatches a native function with an adjusted call context when needed.
// FUNCTION: 0x00981090
void GASCFunctionObject::FUN_00981090(GASFnCall* args,int,int) {
 if (unk30) {
  GASObjectInterface* obj = (GASObjectInterface*)args->unk8;
  if (obj && obj->v17()) {

   GASObject* object = static_cast<GASObject*>(obj);
   int storage[9];
   GASFnCall* call = (GASFnCall*)storage;
   call->GASFnCall::GASFnCall(args->unk4,object->unk28,args->unk18,args->unk1C,args->unk20);
   unk30(call);
   FUN_00981020((State*)object);
   call->GASFnCall::~GASFnCall();
  } else unk30(args);
 }
}






