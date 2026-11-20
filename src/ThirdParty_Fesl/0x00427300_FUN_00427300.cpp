struct Obj { int pad[6]; int unk18; void FUN_0041fe20(); void FUN_00424690(const char*, void*); };
extern void* DAT_00bf1880;
// FUNCTION: 0x00427300
void __stdcall FUN_00427300(Obj* p) {
    void* context = DAT_00bf1880;
    p->FUN_0041fe20();
    p->unk18 = 0x66737973;
    p->FUN_00424690("TXN", context);
}
