#include <stddef.h>
#include <string.h>
__forceinline void* operator new(size_t, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned) throw(); }
struct RefObj { int unk0[3]; int refs; void FUN_009802B0() throw(); };
struct GASEnvironment;
struct Entry : RefObj {};
struct GString {
 Entry* p;
 GString() throw() {}
 const GString& Init(Entry* x) { p=x; ++x->refs; return *this; }
 GString(const GString& s) throw():p(s.p) {}
 GString(Entry* x) throw():p(x) { ++p->refs; }
 void Release() const { Entry* r=p; if(--r->refs==0) r->FUN_009802B0(); }
};
struct GASValue {
 unsigned char type; int data[3];
 GASValue() {}
 const GASValue& SetType(unsigned char t) { type=t; return *this; }
 const GASValue& Init(const int* s) { type=5; Entry* p=*(Entry**)s; data[0]=(int)p; ++p->refs; return *this; }
 const GASValue& InitNumber(double x) { *(double*)data=x; return *this; }
 const GASValue& Init(double x) { *(double*)data=x; type=3; return *this; }
 const GASValue& Init(bool b) { *(bool*)data=b; type=2; return *this; }
 GASValue(const int* s) { type=5; Entry* p=*(Entry**)s; data[0]=(int)p; ++p->refs; }
 GASValue(double x) throw() { *(double*)data=x; type=3; }
 GASValue(bool b) throw() { *(bool*)data=b; type=2; }
 void Release() const { if(type>=5) const_cast<GASValue*>(this)->FUN_00983360(); }
 int* FUN_00983980(int*,GASEnvironment*,int) const;
 double FUN_00983A20(GASEnvironment*) const throw();
 bool FUN_00982F20(GASEnvironment*) const throw();
 void FUN_00983360() throw(); void FUN_00984200(void*);
};
struct PropFlags { unsigned char flags; PropFlags() throw(){} const PropFlags& Init() { flags=0; return *this; } };
struct GASObjectInterface {
 virtual void a(); virtual void b(); virtual int GetType(); virtual void d();
 virtual void Set(GASEnvironment*,const GString&,const GASValue&,const PropFlags&) throw();
 virtual void f(); virtual void g(); virtual void h(); virtual void i(); virtual void j(); virtual void k(); virtual void l(); virtual void m(); virtual void n(); virtual void o(); virtual void p(); virtual void q(); virtual void r(); virtual bool Check();
};
typedef void (__thiscall *Setter)(GASObjectInterface*,GASEnvironment*,const GString&,const GASValue&,const PropFlags&);
struct RefOps { void (__thiscall *add)(void*); void (__fastcall *release)(void*,int); };
struct GASTextFormatObject { int unk0,unk4; RefOps* unk8; int unkC; GASObjectInterface iface; GASTextFormatObject(GASEnvironment*) throw(); };
struct State { int unk0; GASValue* result; GASObjectInterface* obj; int unkC,unk10,unk14; GASEnvironment* env; int count; GASValue* FUN_00983430(unsigned) throw(); };
struct Store { Entry* FUN_00980310(const char*,int,unsigned) throw(); };
struct Context { int pad[0x22c/4]; Store store; };
struct Env { int pad[0x78/4]; char* context; };
struct GStringContext { GString FUN_0091FA80(const char*) throw(); };
static __forceinline const GString& CreateKey(GStringContext* sc,GString* out,const char* key) { return *new(out) GString(sc->FUN_0091FA80(key)); }
static __forceinline Entry* InternKey(GStringContext* sc,const char* key) {
 Context* context=(Context*)(*(char**)sc+0x10); int len=strlen(key);
 return context->store.FUN_00980310(key,len,0);
}
static __forceinline Entry* InternNumberKey(GStringContext* sc,const char* key,GASValue& v) {
 Context* context=(Context*)(*(char**)sc+0x10); int len=strlen(key);
 v.type=3;
 return context->store.FUN_00980310(key,len,0);
}
typedef void (GASObjectInterface::*MemberSetter)(GASEnvironment*,const GString&,const GASValue&,const PropFlags&);
static __forceinline MemberSetter ReadSetter(Setter* slot) {
 union { Setter direct; MemberSetter member; } u;
 u.direct=*slot; return u.member;
}
static __forceinline void SetProperty(GASObjectInterface* obj, GASEnvironment* env, const GString& key, const GASValue& value, const PropFlags& flags) {
 obj->Set(env,key,value,flags);
 key.Release(); value.Release();
}
static __forceinline void InitializeProperties(GASTextFormatObject* obj,State* state) {
 PropFlags flags0; GASValue v0; GString key0;
 PropFlags flags1; GASValue v1; GString key1;
 PropFlags flags2; GASValue v2; GString key2;
 PropFlags flags3; GASValue v3; GString key3;
 PropFlags flags4; GASValue v4; GString key4;
 PropFlags flags5; GASValue v5; GString key5;
 PropFlags flags6; GASValue v6; GString key6;
 PropFlags flags7; GASValue v7; GString key7;
 PropFlags flags8; GASValue v8; GString key8;
 PropFlags flags9; GASValue v9; GString key9;
 PropFlags flags10; GASValue v10; GString key10;
 PropFlags flags11; GASValue v11; GString key11;
 PropFlags flags12; GASValue v12; GString key12;
 if(state->count>=1) {
  GStringContext* env=(GStringContext*)&((Env*)state->env)->context;
  GASObjectInterface* iface=&obj->iface;
  GString str0;
  iface->Set(state->env,key0.Init(InternKey(env,"font")),v0.Init(state->FUN_00983430(0)->FUN_00983980((int*)&str0,state->env,-1)),flags0.Init());
  key0.Release(); v0.Release();
  str0.Release();
  if(state->count<2) goto done;
  iface->Set(state->env,key1.Init(InternNumberKey(env,"size",v1)),v1.InitNumber(state->FUN_00983430(1)->FUN_00983A20(state->env)),flags1.Init());
  key1.Release(); v1.Release();
  if(state->count<3) goto done;
  flags2.Init(); v2.InitNumber(state->FUN_00983430(2)->FUN_00983A20(state->env));
  Setter* setter2 = *(Setter**)iface;
  v2.SetType(3);
  setter2 += 4;
  (iface->*ReadSetter(setter2))(state->env,CreateKey(env,&key2,"color"),v2,flags2);
  key2.Release(); v2.Release();
  if(state->count<4) goto done;
  flags3.Init(); bool b3=state->FUN_00983430(3)->FUN_00982F20(state->env);
  Setter* setter3 = *(Setter**)iface;
  v3.Init(b3);
  setter3 += 4;
  (iface->*ReadSetter(setter3))(state->env,CreateKey(env,&key3,"bold"),v3,flags3);
  key3.Release(); v3.Release();
  if(state->count<5) goto done;
  flags4.Init(); bool b4=state->FUN_00983430(4)->FUN_00982F20(state->env);
  Setter* setter4 = *(Setter**)iface;
  v4.Init(b4);
  setter4 += 4;
  (iface->*ReadSetter(setter4))(state->env,CreateKey(env,&key4,"italic"),v4,flags4);
  key4.Release(); v4.Release();
  if(state->count<6) goto done;
  flags5.Init(); bool b5=state->FUN_00983430(5)->FUN_00982F20(state->env);
  Setter* setter5 = *(Setter**)iface;
  v5.Init(b5);
  setter5 += 4;
  (iface->*ReadSetter(setter5))(state->env,CreateKey(env,&key5,"underline"),v5,flags5);
  key5.Release(); v5.Release();
  if(state->count<7) goto done;
  GString str6;
  flags6.Init(); v6.Init(state->FUN_00983430(6)->FUN_00983980((int*)&str6,state->env,-1));
  Setter* setter6 = *(Setter**)iface + 4;
  (iface->*ReadSetter(setter6))(state->env,CreateKey(env,&key6,"url"),v6,flags6);
  key6.Release(); v6.Release();
  str6.Release();
  if(state->count<8) goto done;
  GString str7;
  flags7.Init(); v7.Init(state->FUN_00983430(7)->FUN_00983980((int*)&str7,state->env,-1));
  Setter* setter7 = *(Setter**)iface + 4;
  (iface->*ReadSetter(setter7))(state->env,CreateKey(env,&key7,"target"),v7,flags7);
  key7.Release(); v7.Release();
  str7.Release();
  if(state->count<9) goto done;
  GString str8;
  flags8.Init(); v8.Init(state->FUN_00983430(8)->FUN_00983980((int*)&str8,state->env,-1));
  Setter* setter8 = *(Setter**)iface + 4;
  (iface->*ReadSetter(setter8))(state->env,CreateKey(env,&key8,"align"),v8,flags8);
  key8.Release(); v8.Release();
  str8.Release();
  if(state->count<10) goto done;
  flags9.Init(); v9.InitNumber(state->FUN_00983430(9)->FUN_00983A20(state->env));
  Setter* setter9 = *(Setter**)iface;
  v9.SetType(3);
  setter9 += 4;
  (iface->*ReadSetter(setter9))(state->env,CreateKey(env,&key9,"leftMargin"),v9,flags9);
  key9.Release(); v9.Release();
  if(state->count<11) goto done;
  flags10.Init(); v10.InitNumber(state->FUN_00983430(10)->FUN_00983A20(state->env));
  Setter* setter10 = *(Setter**)iface;
  v10.SetType(3);
  setter10 += 4;
  (iface->*ReadSetter(setter10))(state->env,CreateKey(env,&key10,"rightMargin"),v10,flags10);
  key10.Release(); v10.Release();
  if(state->count<12) goto done;
  flags11.Init(); v11.InitNumber(state->FUN_00983430(11)->FUN_00983A20(state->env));
  Setter* setter11 = *(Setter**)iface;
  v11.SetType(3);
  setter11 += 4;
  (iface->*ReadSetter(setter11))(state->env,CreateKey(env,&key11,"indent"),v11,flags11);
  key11.Release(); v11.Release();
  if(state->count<13) goto done;
  flags12.Init(); v12.InitNumber(state->FUN_00983430(12)->FUN_00983A20(state->env));
  Setter* setter12 = *(Setter**)iface;
  v12.SetType(3);
  setter12 += 4;
  (iface->*ReadSetter(setter12))(state->env,CreateKey(env,&key12,"leading"),v12,flags12);
  key12.Release(); v12.Release();
 }
done:;
}
// Constructs a text format object and initializes its properties from arguments.
// FUNCTION: 0x009A3150
void FUN_009A3150(State* state) {
 GASTextFormatObject* obj;
 if(state->obj && state->obj->GetType()==30 && !state->obj->Check()) {
  GASTextFormatObject* p=state->obj ? (GASTextFormatObject*)((char*)state->obj-16):0;
  if(p) p->unk8->add(p);
  obj=p;
 } else {
  void* mem=GMemory::Alloc(0x88);
  if(mem) { ((int*)mem)[1]=0x56471e89; ((int*)mem)[2]=0x9fe1234a;  } GASTextFormatObject* created=mem ? new(mem) GASTextFormatObject(state->env) : 0; obj=created;
 }
 InitializeProperties(obj,state);
done:
 state->result->FUN_00984200(obj); if(obj) obj->unk8->release(obj,0);
}
