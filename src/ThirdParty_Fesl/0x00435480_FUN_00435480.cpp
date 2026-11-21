#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FUN_00435480_Class;
typedef void (FUN_00435480_Class::*MemberCallback)();
struct FUN_00424420_Type { int data[16]; FUN_00424420_Type(); void Init(); };
struct FUN_004244C0_Class { void Init(); };
struct Result { void FUN_00433700(FUN_00424420_Type*, void*, MemberCallback, int, int); };
struct Scheduler { virtual Result* Run(); };
struct Provider;
struct Service { virtual void f0(); virtual Scheduler* GetScheduler(); char pad[0x68]; Provider* provider; };
struct Provider { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void Make(FUN_00424420_Type*, void*, void*, void*, int, int); };
struct FUN_004380E0_Class { int data[16]; void FUN_004380E0(void (*)(), int, int, int); };
struct Context { char pad0[0x30]; FUN_004380E0_Class fallback; FUN_004380E0_Class* other; char pad74[12]; Service* service; __forceinline FUN_004380E0_Class* GetEvent() { return other ? other : &fallback; } };
void FUN_00437BA0();
struct FUN_00435480_Class { char pad0[4]; Context* context; char pad8[0x10]; char unk18[0x80]; char unk98[0x20]; char unkB8[1]; void FUN_00435480(int); void FUN_00434480(); };
__forceinline void Schedule(Scheduler* scheduler, FUN_00424420_Type* local, void* self, MemberCallback cb, int flags, int timeout) {
 scheduler->Run()->FUN_00433700(local,self,cb,flags,timeout);
}
// Builds and schedules a request, or reports a missing argument.
// FUNCTION: 0x00435480
void FUN_00435480_Class::FUN_00435480(int arg) {
 if (arg) {
  FUN_00424420_Type local;
  if (unkB8[0]) context->service->provider->Make(&local, 0, 0, unkB8, arg, 0);
  else context->service->provider->Make(&local, unk18, unk98, 0, arg, 0);
  Schedule(context->service->GetScheduler(), &local, this, &FUN_00435480_Class::FUN_00434480, 0, 10000);
  ((FUN_004244C0_Class*)&local)->Init();
 } else {
  context->GetEvent()->FUN_004380E0(FUN_00437BA0, 0x15, 0, 0);
 }
}

