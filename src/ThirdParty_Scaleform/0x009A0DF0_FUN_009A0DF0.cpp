#include <intrin.h>
struct Ref { void FUN_00924950(); };
struct Holder {
    int unk00[7]; Ref* unk1C; int unk20; int pad24; short pad28; unsigned short unk2A;
    void Set(int* value);
};
// Forwards ownership replacement and marks the object dirty.
// FUNCTION: 0x009A0DF0
void Holder::Set(int* value) {
    if (value) ++*value;
    if (unk1C) unk1C->FUN_00924950();
    unk1C = (Ref*)value;
    _ReadWriteBarrier();
    unk2A |= 0x0800;
}
