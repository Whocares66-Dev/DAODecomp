struct FUN_004244C0_Class { void Init(); };
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); void Init(); };
struct FeslState { virtual void f0(); virtual void f4(); virtual int f8(); };
FeslState* FUN_0041E260();
struct FeslOutput { virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC(FeslFields*); };
struct FeslService { virtual FeslOutput* f0(); virtual void f4(); virtual void f8(); virtual void fC(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(FeslFields*, void*, void**, int); };
struct FeslManager { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5C(); virtual FeslService* f60(); };
extern FeslManager* DAT_00C1D9E4;
struct FUN_00436FA0_Class { char pad[0x24]; char unk24[0x24]; char unk48[1]; void FUN_00436FA0(); };
// Serializes the two fields and submits them when the service is in state 4 or 5.
// FUNCTION: 0x00436FA0
void FUN_00436FA0_Class::FUN_00436FA0() {
 if (FUN_0041E260() && (FUN_0041E260()->f8() == 5 || FUN_0041E260()->f8() == 4)) {
  int buffer[64]; FeslFields fields;
  fields.FUN_00424460((unsigned char*)buffer, 256);
  void* p = unk24;
  DAT_00C1D9E4->f60()->f34(&fields, unk48, &p, 1);
  DAT_00C1D9E4->f60()->f0()->fC(&fields);
  ((FUN_004244C0_Class*)&fields)->Init();
 }
}

