struct ScaleformObject
{
    char pad0[0x679];
    unsigned char unk679;
    unsigned char unk67A;
    unsigned char unk67B;
    void SetByte(int offset, unsigned char value);
};

// Writes a byte to one of three fields selected by offset.
// FUNCTION: 0x009B3CD0
void ScaleformObject::SetByte(int offset, unsigned char value)
{
    switch (offset)
    {
    case 0x91:
        unk67B = value;
        return;
    case 0x90:
        unk679 = value;
        return;
    case 0x14:
        unk67A = value;
        return;
    }
}
