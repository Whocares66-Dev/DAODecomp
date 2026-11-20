extern float DAT_AE1998;
extern char DAT_00BF149C;
class FeslObject {
public:
    virtual ~FeslObject();
    int unk04;
    void* unk08;
    int unk0C;
    int unk10;
    volatile float unk14;
    volatile float unk18;
    int unk1C;
    int pad20;
    int unk24;
    int unk28;
    FeslObject();
};
// Initializes a Fesl object's vtable and default fields.
// FUNCTION: 0x0042EF70
FeslObject::FeslObject() : unk14(1.0f), unk18(DAT_AE1998) {


    unk0C = 1;
    unk08 = &DAT_00BF149C;
    unk10 = 0;
    unk1C = 0;
    unk24 = 0;
    unk28 = -1;
}


