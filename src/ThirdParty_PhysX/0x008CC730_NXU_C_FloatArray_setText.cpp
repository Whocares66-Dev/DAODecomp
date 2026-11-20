namespace NXU {
extern int DAT_00AE5538;
class C_Array {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

class C_FloatArray : public C_Array {
public:
    int unk18;
    int unk1C;
    int unk20;
    void setText(int unused, const char* text);
};

int Asc2Bin(const char*, int, const int*, int);
}

// FUNCTION: 0x008CC730
void NXU::C_FloatArray::setText(int unused, const char* text)
{
    int count = this->unk14;
    if (count != 0 && this->unk20 == 0)
        this->unk20 = Asc2Bin(text, count, &DAT_00AE5538, 0);
}
