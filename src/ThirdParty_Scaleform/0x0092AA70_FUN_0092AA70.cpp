struct FUN_0092AA70_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0092AA70(char value);
};

// Sets or clears flag bit 10 at offset 0xC4.
// FUNCTION: 0x0092AA70
void FUN_0092AA70_Target::FUN_0092AA70(char value)
{
    if (value)
        flags |= 0x400;
    else
        flags &= 0xfbff;
}
