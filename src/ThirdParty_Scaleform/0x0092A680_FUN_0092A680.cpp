struct FUN_0092A680_Target {
    int pad[0x23];
    unsigned short flags;
    void FUN_0092A680(char value);
};

// Sets or clears flag bit 11 at offset 0x8C.
// FUNCTION: 0x0092A680
void FUN_0092A680_Target::FUN_0092A680(char value)
{
    if (value)
        flags |= 0x800;
    else
        flags &= 0xf7ff;
}
