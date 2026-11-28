struct
{
    int pad0[6];
    int unk18;
    int unk1C[32];

    // Appends a value if the 32-entry buffer has space.
    // FUNCTION: 0x008B7060
    __declspec(noinline) void FUN_008B7060(int value)
    {
        if (unk18 < 32)
        {
            unk1C[unk18] = value;
            ++unk18;
        }
    }
} object008B7060;

void emit_FUN_008B7060(int value)
{
    object008B7060.FUN_008B7060(value);
}
