#include <intrin.h>
#include <string.h>
struct FUN_00442580 {
    char pad0[0x34];
    char unk34[0x80];
    char padB4[4];
    unsigned unkB8;
    unsigned unkBC;
    void Set(char*, unsigned, unsigned);
};
// Copies a string into the object and stores two values.
// FUNCTION: 0x00442580
void FUN_00442580::Set(char* source, unsigned first, unsigned second) {
    char* dest = unk34;
    if (source == 0) *dest = 0;
    else strncpy(dest, source, 0x80);
    _ReadWriteBarrier();
    unkB8 = first;
    unkBC = second;
}



