struct FUN_0092AA90_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA90(char value);
};

// Sets or clears flag bit 11 at offset 0xC4.
// FUNCTION: 0x0092AA90
void FUN_0092AA90_Target::FUN_0092AA90(char value)
{
    if (value)
        flags |= 0x800;
    else
        flags &= 0xf7ff;
}
