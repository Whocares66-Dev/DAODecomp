struct FeslState { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Container { bool FUN_00439A80(int, int, int, int); };
struct FeslRegistry { Container* FUN_00439C00(void*); };
struct FeslManager { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual FeslRegistry* f15(); };
struct FeslObject { virtual void f0(); virtual void f1(); virtual void f2(); virtual int f3(); char unk04[0x74]; int unk78; };
extern FeslManager* DAT_00C1D9E4;
FeslState* FUN_0041E260();
// Looks up a container and forwards the request when the state permits it.
// FUNCTION: 0x0043A370
bool __fastcall FUN_0043A370(FeslObject* self, void*, int a, char* b, int c) {
    if (!FUN_0041E260()) goto fail;
    if (FUN_0041E260()->f2() == 5) goto success;
    if (FUN_0041E260()->f2() != 4) {
    fail:
        return false;
    }
success:
    {
        *b = 0;
        FeslRegistry* registry = DAT_00C1D9E4->f15();
        Container* container = registry->FUN_00439C00(self->unk04);
        if (container) {
            int key = self->f3();
            self->unk78 = key;
            return container->FUN_00439A80(key, a, (int)b, c);
        }
    }
    return false;
}
