#include <windows.h>
struct RefCountedData { int unk0; int unk4; volatile LONG refs; };
struct FUN_009BB110_Context {
    int unk0;
    RefCountedData* unk4;
    int unk8;
    int unkC;
    FUN_009BB110_Context* FUN_009BB110(const FUN_009BB110_Context* other);
};
// Copies four fields and increments the shared object's reference count.
// FUNCTION: 0x009BB110
FUN_009BB110_Context* FUN_009BB110_Context::FUN_009BB110(const FUN_009BB110_Context* other) {
    unk0 = other->unk0;
    unk4 = other->unk4;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = other->unk8;
    unkC = other->unkC;
    return this;
}
