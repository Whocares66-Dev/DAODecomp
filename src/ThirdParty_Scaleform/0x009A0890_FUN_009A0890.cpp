struct Holder
{
    char pad0[0x2a];
    unsigned short flags;
    void Release();
    void FUN_009A06C0(unsigned *value);
    void FUN_009A0890(unsigned *value);
};

// Clears or sets the holder's 0x40 flag based on the supplied value.
// FUNCTION: 0x009A0890
void Holder::FUN_009A0890(unsigned *value)
{
    if (value != 0 && *value > 0)
    {
        FUN_009A06C0(value);
        flags |= 0x40;
        return;
    }
    Release();
    flags &= 0xffbf;
}
