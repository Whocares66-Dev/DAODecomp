struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
struct FeslObject { char pad0[0x38]; int unk38; void FUN_0041FA90(unsigned); void FUN_0041FC90(unsigned); int FUN_004244D0(unsigned, unsigned); };
// Allocates a rounded size or forwards the second argument depending on state.
// FUNCTION: 0x004244D0
int FeslObject::FUN_004244D0(unsigned a, unsigned b) {
 if (!unk38) {
  unsigned size = DAT_00C1DA08->f5()->f12();
  if (a > size) size *= a / size + 1;
  FUN_0041FA90(size);
 } else FUN_0041FC90(b);
 return 0;
}
