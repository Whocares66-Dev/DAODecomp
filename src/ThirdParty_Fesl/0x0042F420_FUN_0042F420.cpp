extern "C" int __cdecl printf(const char*, ...);
struct FeslData { int unk0, unk4, unk8, unkC; char unk10; void* unk14; int unk18; short unk1C; };
extern void* PTR_FUN_00ae19d0;
extern unsigned char FUN_004208C0(FeslData*, int);
extern void FUN_0042F070(FeslData*, int);
struct FeslCallback { virtual void f0(); virtual void f1(); virtual void f2(); virtual int f3(FeslData*); };
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(int, int); };
extern FeslAllocator* DAT_00c1d9e0;
// Builds a request, passes it to the callback, and releases its allocation.
// FUNCTION: 0x0042F420
int FUN_0042F420(int a, int b, FeslCallback* callback) {
    FeslData data;
    data.unk0 = 0; data.unk4 = 0; data.unk8 = 0; data.unkC = 0;
    data.unk10 = 0; data.unk14 = &PTR_FUN_00ae19d0; data.unk18 = 0; data.unk1C = 0;
    unsigned char allocated = FUN_004208C0(&data, a);
    FUN_0042F070(&data, b);
    int result = callback->f3(&data);
    if (allocated) {
        if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
        DAT_00c1d9e0->f8(data.unk8, 2);
    }
    return result;
}
