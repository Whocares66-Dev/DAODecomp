struct FeslState { virtual void f0(); virtual void f1(); virtual int f2(); };
struct FeslEntry { bool FUN_00439950(char*, char*, unsigned); };
struct FeslContainer { FeslEntry* FUN_00439C00(void*); };
struct FeslManager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual FeslContainer* f15(); };
extern FeslManager* DAT_00C1D9E4;
FeslState* FUN_0041E260();
// Looks up an entry when the Fesl state permits it and forwards the arguments.
// FUNCTION: 0x0043A200
bool __fastcall FUN_0043A200(void* self, void*, char* a, char* b, unsigned c) {
    if (FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4)) {
        FeslContainer* container = DAT_00C1D9E4->f15();
        FeslEntry* entry = container->FUN_00439C00((char*)self + 4);
        if (entry) return entry->FUN_00439950(a,b,c);
    }
    return false;
}

