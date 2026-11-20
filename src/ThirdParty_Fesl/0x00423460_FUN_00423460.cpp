struct Object48 { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual bool f48(); };
struct ObjectGlobal { virtual void f00(); virtual void f04(); virtual void f08(); virtual Object48* f0c(); };
extern ObjectGlobal* DAT_00c1da08;
struct ObjectCallback { virtual void f00(); virtual void f04(); virtual void f08(int, int*); };
struct ObjectOwner { char pad[0x33c0]; ObjectCallback* unk33c0; };
struct ObjectConnection { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual int f10(void*, int); };
typedef struct { char pad[0xdc]; ObjectConnection* unkDC; ObjectOwner* unkE0; int unkE4; int unkE8; short unkEC; void FUN_00423460(short, int); } Unknown;
// Stores connection details and reports the connection result.
// FUNCTION: 0x00423460
void Unknown::FUN_00423460(short a, int b) {
 if (b) {
  unkE8 = b; unkEC = a;
  unkE0->unk33c0->f08(2, 0);
  *(bool*)&b = !DAT_00c1da08->f0c()->f48();
  int result = unkDC->f10(&unkE4, b);
  if (!result) return;
  b = result;
 } else b = -203;
 unkE0->unk33c0->f08(0, &b);
}


