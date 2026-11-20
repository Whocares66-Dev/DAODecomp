struct FUN_0092AA50_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA50(char value);
};

// Sets or clears flag bit 9 at offset 0xC4.
// FUNCTION: 0x0092AA50
void FUN_0092AA50_Target::FUN_0092AA50(char value)
{
    if (value)
        flags |= 0x200;
    else
        flags &= 0xfdff;
}
