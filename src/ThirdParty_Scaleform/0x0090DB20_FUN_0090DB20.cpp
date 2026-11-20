#include <windows.h>
struct RefObject { int unk0, unk4; LONG refs; };
struct Value {
    int unk0;
    RefObject* unk4;
    RefObject* unk8;
    float unkC;
    int unk10;
    Value* FUN_0090DB20(const Value& other);
};
// Copies the fields and increments both referenced objects' counts.
// FUNCTION: 0x0090DB20
Value* Value::FUN_0090DB20(const Value& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = other.unk8;
    InterlockedExchangeAdd(&unk8->refs, 1);
    unkC = other.unkC;
    unk10 = other.unk10;
    return this;
}
