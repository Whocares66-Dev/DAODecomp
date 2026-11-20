// Candidate for 0x0041F130. Sets or clears bit 2 in the object's flags at +4.
struct FeslObject {
    int pad0;
    unsigned int unk4;
    void FUN_0041F130(bool enabled);
};

// FUNCTION: 0x0041F130
void FeslObject::FUN_0041F130(bool enabled)
{
    if (enabled) {
        unk4 |= 4;
        return;
    }
    unk4 &= 0xfffffffb;
}
