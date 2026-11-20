struct FeslObject { virtual void f0(); virtual void f1(); virtual int f2(); };
struct FeslId { virtual void f0(); virtual void f1(); virtual __int64 f2(); };
struct FeslMiddle { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual FeslId* f10(); };
struct FeslRoot { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual FeslMiddle* f18(); };
extern FeslRoot* DAT_00C1D9E4;
extern FeslObject* FUN_0041E260();
// Checks the current state and compares the stored identifier.
// FUNCTION: 0x00436F30
int __fastcall FUN_00436F30(char* self) {
 if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4)) {
  FeslId* id = DAT_00C1D9E4->f18()->f10();
  __int64 value = *(__int64*)(self + 0x48);
  return value == id->f2();
 }
 return 0;
}

