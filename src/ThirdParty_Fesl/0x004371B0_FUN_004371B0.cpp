struct Object2 { virtual void f0(); virtual void f1(); virtual int get(); };
struct ObjectId { virtual void f0(); virtual void f1(); virtual __int64 get(); };
struct Object10 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual ObjectId* get(); };
struct Object18 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual Object10* get(); };
extern Object18* DAT_00C1D9E4;
extern Object2* __cdecl FUN_0041E260();
struct Context { char pad[0x68]; __int64 value; };
// Checks the current service state and compares its identifier with the stored identifier.
// FUNCTION: 0x004371B0
int __fastcall FUN_004371B0(Context* self) {
 if (FUN_0041E260() && (FUN_0041E260()->get() == 5 || FUN_0041E260()->get() == 4)) {
  ObjectId* obj = DAT_00C1D9E4->get()->get();
  __int64 value = self->value;
  return value == obj->get();
 }
 return 0;
}

