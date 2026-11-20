struct FeslObject {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1C;
    void FUN_0041EAE0(unsigned char value, int data);
};

// FUNCTION: 0x0041EAE0
void FeslObject::FUN_0041EAE0(unsigned char value, int data)
{
    unk1C = value;
    unk08 = data;
}
