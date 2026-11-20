struct ScaleformObject {
    char pad0[0x40];
    float value;
    char pad44[0x20];
    union { unsigned char flagByte; unsigned short flags; };
    void FUN_00998740(bool first, bool second);
};

// Clears the value and updates two state bits.
// FUNCTION: 0x00998740
void ScaleformObject::FUN_00998740(bool first, bool second)
{
    if ((flagByte & 1) == 0 && first)
        flags |= 8;
    else
        flags &= 0xfff7;
    value = 0.0f;
    if (second)
        flags |= 0x10;
}
