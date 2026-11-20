class GFxASCharacter { public:
virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
virtual int* vf40(); int FUN_0097BA10(); };

// Returns the value at offset 0x9d4 of the object supplied by virtual slot 0x40.
// FUNCTION: 0x0097BA10
int GFxASCharacter::FUN_0097BA10() { int* p = vf40(); p += 0x275; return *p; }
