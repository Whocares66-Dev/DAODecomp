struct FeslData { int data[16]; };
struct FeslFields : FeslData { void* FUN_00424460(unsigned char*, int); };
void __fastcall FUN_0041F960(FeslData*);
struct A; struct B; struct C; struct D; struct E; struct F; struct G;
struct A { virtual void* f0(); virtual void f1(); virtual void f2(); virtual B* f3(); };
struct B { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual C* f22(); };
struct C { virtual D* f0(); };
struct D { int x, y, type; };
struct E { virtual void f0(); virtual F* f1(); virtual void f2(); virtual G* f3(); };
struct F { virtual void f0(); virtual int f1(); virtual void f2(); virtual int f3(); };
struct G { virtual void f0(); virtual int f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual int f7(); };
struct H { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(FeslFields*, int, int, char*, int, const char*, const char*, int); };
struct J; struct I { virtual J* f0(); };
struct J { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(FeslData*, void (*)(), I*, int); };
extern E* DAT_00C1DA08;
extern void* DAT_00C1DA20;
char* __fastcall FUN_00431850(void*);
void FUN_0042C2B0();
__forceinline const char* GetPlatform(B* b) {
  int type = b->f22()->f0()->type;
  const char* platform;
  switch(type) { case 0: platform="PC"; break; case 1: platform="XBOX360"; break; case 2: platform="PS3"; break; default: platform="PC"; }
 return platform;
}
struct K { int pad; char flag1, flag2; void FUN_0042E9D0(int,int,int); };
// Handles the connection state and submits a request.
// FUNCTION: 0x0042E9D0
void K::FUN_0042E9D0(int state,int,int) {
 if (state == 3) {
  int buffer[64]; FeslFields fields;
  fields.FUN_00424460((unsigned char*)buffer,256);
  B* b = ((A*)((char*)this-8))->f3(); flag1=0; flag2=0;
  F* f = DAT_00C1DA08->f1();
  int x = DAT_00C1DA08->f3()->f1();
  int y = DAT_00C1DA08->f3()->f7();
  char* z = FUN_00431850(DAT_00C1DA20)+0x44a;
  const char* platform = GetPlatform(b);
  ((H*)((char*)this-12))->f4(&fields,x,f->f3(),z,f->f1(),"4.3.7.1.1",platform,y);
  ((I*)((char*)this-12))->f0()->f4(&fields,FUN_0042C2B0,(I*)((char*)this-12),10000);
  FUN_0041F960(&fields);
 }
}



