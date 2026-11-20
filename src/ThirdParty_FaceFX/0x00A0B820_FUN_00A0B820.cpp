namespace OC3Ent { namespace Face {
struct FxName {
    int** name;
    static int** NullName;
    FxName();
    ~FxName();
};
}}

struct FxObjectState {
    OC3Ent::Face::FxName first;
    OC3Ent::Face::FxName second;
    int unk08;
    double unk10;
    float unk18;
    float unk1C;
    unsigned char unk20;
    unsigned char unk21;
    int unk24;
    FxObjectState();
};

// FUNCTION: 0x00A0B820
FxObjectState::FxObjectState() {
    unk10 = -2147483648.0;
    unk08 = 0;
    unk20 = 0;
    unk18 = -2147483648.0f;
    unk21 = 0;
    unk1C = -2147483648.0f;
    unk24 = 2;
}
