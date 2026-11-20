// Sets or clears bit 1 at offset +4.
struct FUN_0041F0F0 {
    int unk0;
    unsigned int unk4;
    void Set(bool enabled);
};

// FUNCTION: 0x0041F0F0
void FUN_0041F0F0::Set(bool enabled)
{
    if (enabled) {
        unk4 |= 2;
        return;
    }
    unk4 &= 0xfffffffd;
}
