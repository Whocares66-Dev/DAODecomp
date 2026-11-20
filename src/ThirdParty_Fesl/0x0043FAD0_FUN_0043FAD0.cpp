struct Ref {
    void* p;
    __forceinline Ref(void* v) : p(v) {}
    __forceinline Ref(const Ref& v) : p(v.p) {}
};
namespace Fesl {
struct FeslDate {
    int unk0;
    void* unk4;
    static void __cdecl FeslDate_Constructor_or_Destructor(Ref, Ref, void (*)());
    void FUN_0043FAD0(void*);
};
}
extern void (*DAT_00BF1E04)();
void FUN_004373a0();
void FUN_0043cd40();
// Resets the callback after processing the object at offset 4.
// FUNCTION: 0x0043FAD0
void Fesl::FeslDate::FUN_0043FAD0(void* p) {
    if (p) DAT_00BF1E04 = (void (*)())p;
    FeslDate_Constructor_or_Destructor(Ref(unk4), Ref(&unk4), FUN_0043cd40);
    DAT_00BF1E04 = FUN_004373a0;
}
