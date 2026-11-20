#include <intrin.h>
struct Obj {
    int unk00[7]; Obj* unk1C; unsigned char unk20[10]; unsigned short unk2A;
    void FUN_00924950();
    void FUN_009A0E80(unsigned char enabled);
};
// Updates a flag and clears the cached object when its value changes.
// FUNCTION: 0x009A0E80
void Obj::FUN_009A0E80(unsigned char enabled)
{
    unsigned char shiftedFlag = (unsigned char)(unk2A >> 11);
    if ((shiftedFlag & 1) != 0) {
        if (((unk20[8] >> 1) & 1) != enabled) {
            if (unk1C != 0) unk1C->FUN_00924950();
            unk1C = 0; _ReadWriteBarrier();
            unk2A &= 0xF7FF;
        }
    }
    if (enabled) { unk20[8] |= 2; unk2A |= 0x20; return; }
    unk20[8] &= 0xFD;
    unk2A |= 0x20;
}
