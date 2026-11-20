struct FUN_0096EBD0_Target {
    int pad[0x23];
    unsigned short flags;
    void FUN_0096EBD0(char value);
};

// Sets or clears flag bit 13 at offset 0x8c.
// FUNCTION: 0x0096EBD0
void FUN_0096EBD0_Target::FUN_0096EBD0(char value)
{
    if (value)
        flags |= 0x2000;
    else
        flags &= 0xdfff;
}
