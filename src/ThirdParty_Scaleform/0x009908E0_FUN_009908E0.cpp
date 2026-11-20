struct ScaleformObject {
    unsigned flags;
    char pad04[0x16];
    unsigned short unk1A;
    char pad1C[0xa];
    unsigned short unk26;
    void FUN_009908E0(float value);
};
// Converts a float into one of two fields selected by the high flag bit.
// FUNCTION: 0x009908E0
void ScaleformObject::FUN_009908E0(float value)
{
    if ((unsigned char)(flags >> 31) & 1)
        unk1A = (unsigned short)value;
    else
        unk26 = (unsigned short)value;
}



