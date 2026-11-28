struct Out0097DB20
{
    unsigned int unk0;
    unsigned char unk4;
    unsigned char unk5;
    unsigned char pad6[2];
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct This0097DB20
{
    int pad0[0x9f4 / 4];
    unsigned int unk9F4;
    unsigned char unk9F8;
    unsigned char unk9F9;
    unsigned char pad9FA[2];
    float unk9FC;
    float unkA00;
    float unkA04;
    float unkA08;
    float unkA0C;
    float unkA10;
    void FUN_0097DB20(Out0097DB20 *out);
};

// Copies a packed flag and six floats from the object into the caller's
// output.\n// FUNCTION: 0x0097DB20
void This0097DB20::FUN_0097DB20(Out0097DB20 *out)
{
    out->unk0 = unk9F4;
    out->unk4 = unk9F8;
    out->unk5 = unk9F9;
    float temp = unkA00;
    out->unk8 = unk9FC;
    out->unkC = temp;
    temp = unkA08;
    out->unk10 = unkA04;
    out->unk14 = temp;
    temp = unkA10;
    out->unk18 = unkA0C;
    out->unk1C = temp;
}
