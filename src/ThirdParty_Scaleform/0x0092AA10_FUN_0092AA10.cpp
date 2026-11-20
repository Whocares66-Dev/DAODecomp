struct FUN_0092AA10_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA10(char value);
};

// Sets or clears flag bit 3 at offset 0xC4.
// FUNCTION: 0x0092AA10
void FUN_0092AA10_Target::FUN_0092AA10(char value)
{
    if (value)
        flags |= 8;
    else
        flags &= 0xfff7;
}
