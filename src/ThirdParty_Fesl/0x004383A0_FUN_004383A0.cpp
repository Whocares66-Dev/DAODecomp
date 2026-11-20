struct Arg { void* p; __forceinline Arg(void* v): p(v) {} __forceinline Arg(const Arg& a): p(a.p) {} };
struct Obj { int pad; void* unk4; void FUN_004383A0(void* param); };
extern void (*PTR_FUN_00BF1E0C)();
extern void FUN_00437BB0();
extern void FUN_00437500();
extern void FUN_00437E70(Arg, Arg, void (*)());
// Updates the callback while processing the field at offset 4.
// FUNCTION: 0x004383A0
void Obj::FUN_004383A0(void* param) {
    if (param) PTR_FUN_00BF1E0C = (void (*)())param;
    FUN_00437E70(Arg(unk4), Arg(&unk4), FUN_00437BB0);
    PTR_FUN_00BF1E0C = FUN_00437500;
}
