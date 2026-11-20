struct FUN_00424420_Type { int data[16]; FUN_00424420_Type(); };
struct FUN_004244C0_Class { void Init(); };
struct FeslState { virtual void f0(); virtual void f4(); virtual int f8(); };
struct FeslQueue { virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC(FUN_00424420_Type*); };
struct FeslService { virtual FeslQueue* f0(); virtual void f4(); virtual void f8(); virtual void fC(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(FUN_00424420_Type*, int, int, int); };
struct FeslManager { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5C(); virtual FeslService* f60(); };
extern FeslManager* DAT_00C1D9E4;
FeslState* FUN_0041E260();
// Sends a request through the service when the connection is in an accepted state.
// FUNCTION: 0x00437870
void __stdcall FUN_00437870(int a, int b, int c) {
 if (FUN_0041E260() && (FUN_0041E260()->f8() == 5 || FUN_0041E260()->f8() == 4)) {
   int storage[16];
   FUN_00424420_Type* p = (FUN_00424420_Type*)storage;
   p->FUN_00424420_Type::FUN_00424420_Type();
   FeslService* s = DAT_00C1D9E4->f60();
   s->f38(p,a,b,c);
   DAT_00C1D9E4->f60()->f0()->fC(p);
   ((FUN_004244C0_Class*)p)->Init();
 }
}
