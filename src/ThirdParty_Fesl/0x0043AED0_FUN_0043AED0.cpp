struct Arg { void* p; __forceinline Arg(void* v): p(v) {} __forceinline Arg(const Arg& a): p(a.p) {} };
struct Obj { int pad; void* unk4; void FUN_0043AED0(void* param); };
extern void (*PTR_FUN_00BF1E00)();
extern void FUN_004395A0();
extern void FUN_004372D0();
extern void FUN_0043A630(Arg, Arg, void (*)());
// Updates the callback while processing the field at offset 4.
// FUNCTION: 0x0043AED0
void Obj::FUN_0043AED0(void* param) {
    if (param) PTR_FUN_00BF1E00 = (void (*)())param;
    FUN_0043A630(Arg(unk4), Arg(&unk4), FUN_004395A0);
    PTR_FUN_00BF1E00 = FUN_004372D0;
}
