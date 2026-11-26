struct FeslUnknown_00437630 {
    char pad00[0x44];
    int unk44;
    int FUN_00437630();
};

// Returns unk44 * 0x60 + 0x80 when nonzero, else 0.
// FUNCTION: 0x00437630
int FeslUnknown_00437630::FUN_00437630()
{
    int size = unk44 * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}
