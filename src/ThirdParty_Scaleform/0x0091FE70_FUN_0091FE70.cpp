struct FUN_0091FE70_Target {
    int pad[0x31];
    unsigned short flags;
    void FUN_0091FE70(char value);
};

// Sets or clears flag bit 7 at offset 0xC4.
// FUNCTION: 0x0091FE70
void FUN_0091FE70_Target::FUN_0091FE70(char value)
{
    if (value)
        flags |= 0x80;
    else
        flags &= 0xff7f;
}
