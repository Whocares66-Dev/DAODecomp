extern "C" int __cdecl printf(const char*, ...);
struct FeslData { int unk0, unk4, unk8, unkC; char unk10; void* unk14; int unk18; short unk1C; };
extern void* PTR_FUN_00ae19d0;
struct FeslObject;
struct FeslCallback;
struct FeslFilter { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual char f10(FeslObject*); };
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(int, int); };
extern FeslAllocator* DAT_00c1d9e0;
extern unsigned char FUN_004208C0(FeslData*, FeslObject*);
extern void FUN_0042F070(FeslData*, int);
extern int FUN_0042F420(FeslObject*, int, FeslCallback*);
struct FeslOwner { char pad0[0x24]; FeslCallback* callback; FeslFilter* filter; char pad2C[0x3398]; int count; int FUN_00424F10(const FeslObject&); int FUN_00429C00(FeslObject*); int FUN_0042FB90(FeslObject*, int); };
// Processes an object through the filter or callback and queues it when needed.
// FUNCTION: 0x0042FB90
int FeslOwner::FUN_0042FB90(FeslObject* obj, int arg) {
 if (filter->f10(obj)) {
  FeslData data;
  data.unk0=0; data.unk4=0; data.unk8=0; data.unkC=0; data.unk10=0; data.unk14=&PTR_FUN_00ae19d0; data.unk18=0; data.unk1C=0;
  unsigned char allocated=FUN_004208C0(&data,obj);
  FUN_0042F070(&data,arg);
  if (allocated) { if (!DAT_00c1d9e0) printf("no FESL allocator defined\n"); DAT_00c1d9e0->f8(data.unk8,2); }
  return FUN_00429C00(obj);
 }
 if (count) return FUN_00424F10(*obj);
 if (FUN_0042F420(obj,arg,callback)<0) return FUN_00424F10(*obj);
 return 0;
}

