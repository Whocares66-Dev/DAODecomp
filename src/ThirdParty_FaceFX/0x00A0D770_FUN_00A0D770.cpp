struct Triple { int a,b,c; void FUN_00A0D6C0(const Triple*); void FUN_00A0C980(); Triple* FUN_00A0D770(const Triple*); };
__forceinline void swapword(int& a, int& b) { int x = a; a = b; b = x; }
// Exchanges three words through a temporary object.
// FUNCTION: 0x00A0D770
Triple* Triple::FUN_00A0D770(const Triple* other) {
 Triple temp;
 temp.FUN_00A0D6C0(other);
 swapword(a, temp.a); swapword(b, temp.b); swapword(c, temp.c);
 temp.FUN_00A0C980();
 return this;
}
