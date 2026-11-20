struct FUN_00A1C5C0
{
    float x;
    float y;
    float z;
    float w;
    int unk10;
    FUN_00A1C5C0& operator=(const FUN_00A1C5C0& other);
};

// Copies four float components and the trailing 32-bit field.
// FUNCTION: 0x00A1C5C0
FUN_00A1C5C0& FUN_00A1C5C0::operator=(const FUN_00A1C5C0& other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
    unk10 = other.unk10;
    return *this;
}
