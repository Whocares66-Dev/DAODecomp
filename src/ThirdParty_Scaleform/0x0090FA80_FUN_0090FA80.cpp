#include <windows.h>
struct RefData { int unk0; int unk4; LONG unk8; };
struct Wrapper {
    RefData* unk0;
    void FUN_0090F880(void*);
    Wrapper* FUN_0090FA80(Wrapper* out, void* arg);
};
// Copies the reference and initializes the destination with the argument.
// FUNCTION: 0x0090FA80
Wrapper* Wrapper::FUN_0090FA80(Wrapper* out, void* arg) {
    out->unk0 = unk0;
    InterlockedExchangeAdd(&out->unk0->unk8, 1);
    out->FUN_0090F880(arg);
    return out;
}
