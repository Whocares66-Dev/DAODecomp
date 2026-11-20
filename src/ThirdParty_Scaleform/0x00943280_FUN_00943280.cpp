class GFxStaticTextCharacterDef {
public:
    int pad0[4];
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int vfunction5(float* bounds, int unk1, int unk2);
};

// FUNCTION: 0x00943280
int GFxStaticTextCharacterDef::vfunction5(float* bounds, int, int) {
    if (bounds[0] <= unk18 && bounds[0] >= unk10 && bounds[1] <= unk1C && bounds[1] >= unk14)
        return 1;
    return 0;
}


