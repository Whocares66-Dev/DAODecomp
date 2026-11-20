struct FeslBase {
    virtual void vf00();
    int unk04, unk08, unk0C;
    FeslBase(int value) { unk04 = value; unk08 = -1; unk0C = 0; }
};
struct FeslObject : FeslBase {
    virtual void vf00();
    int unk10, unk14;
    unsigned char unk18;
    char pad19[0x98 - 0x19];
    unsigned char unk98;
    char pad99[0xB8 - 0x99];
    unsigned char unkB8;
    char padB9[0x4B8 - 0xB9];
    unsigned char unk4B8;
    int unk4BC;
    unsigned char unk4C0;
    char pad4C1[3];
    unsigned char unk4C4;
    FeslObject(int value);
};
// FUNCTION: 0x00432A00
FeslObject::FeslObject(int value) : FeslBase(value) {
    unk10 = 4; unk14 = 2;
    unk18 = 0; unk98 = 0; unkB8 = 0; unk4B8 = 0; unk4C0 = 0; unk4BC = 0; unk4C4 = 0;
}
