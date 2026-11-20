// Candidate for 0x0041F110. Updates flag bit 0 at +4 based on the argument.
struct FUN_0041F110_Context {
    int pad0;
    unsigned int unk4;
    void SetFlag(bool enabled);
};

// FUNCTION: 0x0041F110
void FUN_0041F110_Context::SetFlag(bool enabled)
{
    if (enabled) {
        unk4 |= 1;
        return;
    }
    unk4 &= 0xfffffffe;
}
