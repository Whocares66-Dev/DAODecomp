struct FUN_0097AFA0This
{
    int pad0[35];
    unsigned short unk8C;
    void FUN_0097AFA0(bool enabled);
};

// Sets or clears bit 0x10 in the word at +0x8c.
// FUNCTION: 0x0097AFA0
void FUN_0097AFA0This::FUN_0097AFA0(bool enabled)
{
    if (enabled) {
        unk8C |= 0x10;
        return;
    }

    unk8C &= 0xffef;
}
