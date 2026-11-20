#include <windows.h>
struct RefData { int unk0; int unk4; LONG unk8; };
struct Object009188C0 {
    int unk0;
    RefData* unk4;
    char unk8;
    Object009188C0(const Object009188C0& other);
};
// Copies the fields and increments the shared reference count.
// FUNCTION: 0x009188C0
Object009188C0::Object009188C0(const Object009188C0& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->unk8, 1);
    unk8 = other.unk8;
}
