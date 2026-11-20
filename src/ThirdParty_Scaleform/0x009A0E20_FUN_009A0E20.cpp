#include <intrin.h>
struct Obj {
    int pad0[7]; Obj* unk1C; unsigned char unk20[8]; unsigned char flags28; unsigned char unk29; unsigned short flags2A;
    void FUN_00924950();
    void FUN_009A0E20(unsigned char value);
};
// Updates a flag and clears the cached object when its value changes.
// FUNCTION: 0x009A0E20
void Obj::FUN_009A0E20(unsigned char value) {
    unsigned short f = flags2A >> 11;
    if ((unsigned char)f & 1) {
        if ((flags28 & 1) != value) {
            if (unk1C) unk1C->FUN_00924950();
            unk1C = 0; _ReadWriteBarrier();
            flags2A &= 0xf7ff;
        }
    }
    if (value) { flags28 |= 1; flags2A |= 0x10; }
    else { flags28 &= 0xfe; flags2A |= 0x10; }
}

