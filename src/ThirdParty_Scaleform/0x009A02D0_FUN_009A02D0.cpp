// Candidate for 0x009A02D0 FUN_009A02D0.

struct UnnamedScaleformObject {
    char pad0[0x10];
    unsigned* unk10;

    unsigned* FUN_009A02D0(unsigned* out);
};

// Copies the first word from the object at +0x10 when out is non-null, then returns +4.
// FUNCTION: 0x009A02D0
unsigned* UnnamedScaleformObject::FUN_009A02D0(unsigned* out) {
    if (unk10) {
        if (out) {
            *out = *unk10;
        }
        return unk10 + 1;
    }
    return 0;
}
