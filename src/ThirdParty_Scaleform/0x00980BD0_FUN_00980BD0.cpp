struct Unknown980BD0 {
    int value;
    int unk4;
    unsigned char unk8;
    void FUN_00980BD0(int value, unsigned char flag);
};

// FUNCTION: 0x00980BD0
void Unknown980BD0::FUN_00980BD0(int value, unsigned char flag)
{
    unk8 = flag;
    this->value = value;
    unk4 = 0;
}
