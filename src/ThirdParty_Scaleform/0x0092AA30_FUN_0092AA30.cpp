struct FUN_0092AA30_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA30(char value);
};

// Sets or clears flag bit 8 at offset 0xC4.
// FUNCTION: 0x0092AA30
void FUN_0092AA30_Target::FUN_0092AA30(char value)
{
    if (value)
        flags |= 0x100;
    else
        flags &= 0xfeff;
}
