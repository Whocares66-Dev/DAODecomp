namespace GMemory { void* __stdcall Alloc(unsigned); }
__forceinline void* operator new(unsigned, void* p) { return p; }
struct Arg;
struct Object { bool FUN_00920270(Arg*, const char*, int); };
struct GASObject { int pad0; unsigned unk4, unk8, unkC; Object object; GASObject(int); };
#pragma pack(push, 4)
struct Value { unsigned char type; unsigned char pad1, pad2, pad3; double number; int rest; void FUN_00983360(); };
struct GASValue : Value { GASValue() {} GASValue(int*); GASValue(double v) { number = v; type = 3; }  };
#pragma pack(pop)
void FUN_0092FFD0();
void FUN_00930010();
void FUN_00930060();
void FUN_009300B0();
void FUN_00930100();
void FUN_00930150();
void FUN_009301A0();
void FUN_009301F0();
void FUN_00930240();
void FUN_00931990();
void FUN_00930540();
void FUN_00930290();
void FUN_009302E0();
void FUN_00930330();
void FUN_00930380();
void FUN_009303F0();
void FUN_00930460();
void FUN_009304D0();
// Creates the Math object and installs constants and functions.
// FUNCTION: 0x009319F0
GASObject* FUN_009319F0(Arg* arg) {
 GASValue v0; GASValue v1; GASValue v2; GASValue v3; GASValue v4; GASValue v5; GASValue v6; GASValue v7; GASValue v8; GASValue v9; GASValue v10; GASValue v11; GASValue v12; GASValue v13; GASValue v14; GASValue v15; GASValue v16; GASValue v17; GASValue v18; GASValue v19; GASValue v20; GASValue v21; GASValue v22; GASValue v23; GASValue v24; GASValue v25;
 GASObject* p = (GASObject*)GMemory::Alloc(0x30);
 if (p) { p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a; p = new (p) GASObject(0); } else p = 0;
 new (&v0) GASValue(2.718281828459045); p->object.FUN_00920270(arg, "E", (int)&v0); if (v0.type >= 5) v0.FUN_00983360();
 new (&v1) GASValue(0.6931471805599453); p->object.FUN_00920270(arg, "LN2", (int)&v1); if (v1.type >= 5) v1.FUN_00983360();
 new (&v2) GASValue(1.4426950408889634); p->object.FUN_00920270(arg, "LOG2E", (int)&v2); if (v2.type >= 5) v2.FUN_00983360();
 new (&v3) GASValue(2.302585092994046); p->object.FUN_00920270(arg, "LN10", (int)&v3); if (v3.type >= 5) v3.FUN_00983360();
 new (&v4) GASValue(0.4342944819032518); p->object.FUN_00920270(arg, "LOG10E", (int)&v4); if (v4.type >= 5) v4.FUN_00983360();
 new (&v5) GASValue(3.141592653589793); p->object.FUN_00920270(arg, "PI", (int)&v5); if (v5.type >= 5) v5.FUN_00983360();
 new (&v6) GASValue(0.7071067811865476); p->object.FUN_00920270(arg, "SQRT1_2", (int)&v6); if (v6.type >= 5) v6.FUN_00983360();
 new (&v7) GASValue(1.4142135623730951); p->object.FUN_00920270(arg, "SQRT2", (int)&v7); if (v7.type >= 5) v7.FUN_00983360();
 new (&v8) GASValue((int*)FUN_0092FFD0); p->object.FUN_00920270(arg, "abs", (int)&v8); if (v8.type >= 5) v8.FUN_00983360();
 new (&v9) GASValue((int*)FUN_00930010); p->object.FUN_00920270(arg, "acos", (int)&v9); if (v9.type >= 5) v9.FUN_00983360();
 new (&v10) GASValue((int*)FUN_00930060); p->object.FUN_00920270(arg, "asin", (int)&v10); if (v10.type >= 5) v10.FUN_00983360();
 new (&v11) GASValue((int*)FUN_009300B0); p->object.FUN_00920270(arg, "atan", (int)&v11); if (v11.type >= 5) v11.FUN_00983360();
 new (&v12) GASValue((int*)FUN_00930100); p->object.FUN_00920270(arg, "ceil", (int)&v12); if (v12.type >= 5) v12.FUN_00983360();
 new (&v13) GASValue((int*)FUN_00930150); p->object.FUN_00920270(arg, "cos", (int)&v13); if (v13.type >= 5) v13.FUN_00983360();
 new (&v14) GASValue((int*)FUN_009301A0); p->object.FUN_00920270(arg, "exp", (int)&v14); if (v14.type >= 5) v14.FUN_00983360();
 new (&v15) GASValue((int*)FUN_009301F0); p->object.FUN_00920270(arg, "floor", (int)&v15); if (v15.type >= 5) v15.FUN_00983360();
 new (&v16) GASValue((int*)FUN_00930240); p->object.FUN_00920270(arg, "log", (int)&v16); if (v16.type >= 5) v16.FUN_00983360();
 new (&v17) GASValue((int*)FUN_00931990); p->object.FUN_00920270(arg, "random", (int)&v17); if (v17.type >= 5) v17.FUN_00983360();
 new (&v18) GASValue((int*)FUN_00930540); p->object.FUN_00920270(arg, "round", (int)&v18); if (v18.type >= 5) v18.FUN_00983360();
 new (&v19) GASValue((int*)FUN_00930290); p->object.FUN_00920270(arg, "sin", (int)&v19); if (v19.type >= 5) v19.FUN_00983360();
 new (&v20) GASValue((int*)FUN_009302E0); p->object.FUN_00920270(arg, "sqrt", (int)&v20); if (v20.type >= 5) v20.FUN_00983360();
 new (&v21) GASValue((int*)FUN_00930330); p->object.FUN_00920270(arg, "tan", (int)&v21); if (v21.type >= 5) v21.FUN_00983360();
 new (&v22) GASValue((int*)FUN_00930380); p->object.FUN_00920270(arg, "atan2", (int)&v22); if (v22.type >= 5) v22.FUN_00983360();
 new (&v23) GASValue((int*)FUN_009303F0); p->object.FUN_00920270(arg, "max", (int)&v23); if (v23.type >= 5) v23.FUN_00983360();
 new (&v24) GASValue((int*)FUN_00930460); p->object.FUN_00920270(arg, "min", (int)&v24); if (v24.type >= 5) v24.FUN_00983360();
 new (&v25) GASValue((int*)FUN_009304D0); p->object.FUN_00920270(arg, "pow", (int)&v25); if (v25.type >= 5) v25.FUN_00983360();
 return p;
}
