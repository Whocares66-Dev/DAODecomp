// Builds a flag word from the low 24 bits of the object's word at +0x24: bit 31 always, bit 28/29 from the two byte arguments.
// Candidate for 0x00425420 FUN_00425420. Check: python tools/daocheck.py <this file>

struct Obj24 {
    char pad0[0x24];
    unsigned int word24;
};

// FUNCTION: 0x00425420
unsigned int __stdcall FUN_00425420(Obj24* obj, char flagA, char flagB)
{
    unsigned int v = (obj->word24 & 0xffffff) | 0x80000000;
    if (flagB != 0) {
        v |= 0x30000000;
    }
    if (flagA != 0) {
        v |= 0x40000000;
    }
    return v;
}
