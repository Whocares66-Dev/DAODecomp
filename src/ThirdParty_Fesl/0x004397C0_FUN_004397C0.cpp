#include <string.h>
struct State { virtual void f0(); virtual void f1(); virtual int status(); };
State* FUN_0041E260();
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { void Init(); };
struct FeslObject { void invoke(int,int); };
typedef void (__thiscall *Callback)(void*,int,int);
struct FeslContainer { void FUN_00437E20(Callback,int,int); };
struct Errors { int FUN_00437650(int); char pad[0xA0]; FeslContainer callbacks; };
struct Identity { virtual void f0(); virtual void f1(); virtual __int64 get(); };
struct Account { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual Identity* identity(); };
struct Accounts { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual Identity* account(); };
struct Request { virtual void f0(); virtual void f1(); virtual void submit(void*,void*,int,int); };
struct Id;
struct Service { virtual Request* request(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void build(FeslFields*,Id*,void**,int,int,int); };
struct Manager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual Errors* errors(); virtual void f16(); virtual void f17(); virtual Accounts* accounts(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual Service* service(); };
extern Manager* DAT_00C1D9E4;
void FUN_004320B0(); void FUN_00437B40();
struct FUN_004397C0_Class;
typedef void (FUN_004397C0_Class::*Method)(int,int);
struct FUN_004397C0_Class { int unk0; int unk4; void FUN_00439160(int,int); void FUN_004397C0(int); };
struct MethodStorage { int pad0[2]; int data[4]; MethodStorage(Method m) { memset(data,0,sizeof(data)); memcpy(data,&m,sizeof(m)); } };
struct CallbackData { void (*fn2)(); void* self; int data[4]; CallbackData(void* p, Method m) { MethodStorage storage(m); memcpy(data,storage.data,sizeof(data)); fn2=FUN_00437B40; self=p; } };
struct Id { __int64 value; int flag; };
// Dispatches a request through the Fesl service or reports an unavailable state.
// FUNCTION: 0x004397C0
void FUN_004397C0_Class::FUN_004397C0(int arg) {
 bool ready=false; if (FUN_0041E260()) { if (FUN_0041E260()->status()==5) ready=true; else if (FUN_0041E260()->status()==4) ready=true; }
 if (!ready) {
  Errors* e=DAT_00C1D9E4->errors(); int error=e->FUN_00437650(-707);
  Errors* e2=DAT_00C1D9E4->errors(); e2->callbacks.FUN_00437E20((Callback)FUN_004320B0,(int)this,error);
  return;
 }
 int buffer[64]; FeslFields fields; fields.FUN_00424460((unsigned char*)buffer,256);
 void* p=&unk4; Id id={0,0};
 id.value=DAT_00C1D9E4->accounts()->account()->get(); id.flag=1;
 DAT_00C1D9E4->service()->build(&fields,&id,&p,1,arg,0);
 Request* request=DAT_00C1D9E4->service()->request();
 request->submit(&fields,&CallbackData(this,&FUN_004397C0_Class::FUN_00439160),0,10000);
 ((FUN_004244C0_Class*)&fields)->Init();
}




