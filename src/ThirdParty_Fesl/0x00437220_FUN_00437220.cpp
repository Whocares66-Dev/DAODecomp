struct FUN_004244C0_Class { void Init(); };
struct FeslFields : FUN_004244C0_Class { int data[16]; void* FUN_00424460(unsigned char*, int); };
struct FeslState { virtual void f0(); virtual void f1(); virtual int f2(); };
FeslState* FUN_0041E260();
struct FeslSink { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(FeslFields*); };
struct FeslService { virtual FeslSink* f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(FeslFields*, void*, void**, int); };
struct FeslManager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual FeslService* f24(); };
extern FeslManager* DAT_00C1D9E4;
struct FUN_00437220_Class { int unk0; char unk4[100]; int unk68; void FUN_00437220(); };
// Builds and dispatches fields when the service state is 4 or 5.
// FUNCTION: 0x00437220
void FUN_00437220_Class::FUN_00437220() {
 if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4)) {
  int buffer[64]; FeslFields fields;
  fields.FUN_00424460((unsigned char*)buffer, 256);
  void* p = &unk4;
  DAT_00C1D9E4->f24()->f14(&fields, &unk68, &p, 1);
  DAT_00C1D9E4->f24()->f0()->f3(&fields);
  fields.Init();
 }
}

