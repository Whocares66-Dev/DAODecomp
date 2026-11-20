struct Data {
    int unk00, unk04, unk08, unk0C, unk10;
    int pad14;
    volatile float unk18, unk1C;
    float unk20;
    unsigned short unk24;
    Data* Init();
};
// FUNCTION: 0x00943D40
Data* Data::Init() {
    unk00 = 0;
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    unk1C = 0.0f;
    unk18 = 0.0f;
    unk24 = 0;
    unk20 = 1.0f;
    return this;
}
