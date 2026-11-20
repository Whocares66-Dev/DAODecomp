struct Unknown94D2A0 {
    int pad[35];
    unsigned short unk8C;
    void FUN_0094D2A0(bool value);
};

// FUNCTION: 0x0094D2A0
void Unknown94D2A0::FUN_0094D2A0(bool value)
{
    if (value)
        unk8C |= 4;
    else
        unk8C &= 0xfffb;
}
