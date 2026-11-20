struct GFxFontDataCompactedSwf {
    int pad00[0x13];
    int unk4C;
    int pad50[7];
    int unk6C;
    float FUN_009606C0(unsigned index);
    float vfunction11(unsigned index);
};
extern double DAT_00AEBBF8;
extern float DAT_00AE095C;
extern float DAT_00B4CC84;
// Returns a scaled value for a valid index, or 512 for an invalid index.
// FUNCTION: 0x00960F70
float GFxFontDataCompactedSwf::vfunction11(unsigned index) {
    if (index != 0xffffffff && index < (unsigned)unk4C) {
        unsigned count = unk6C;
        long double value = ((GFxFontDataCompactedSwf*)((char*)this + 0x38))->FUN_009606C0(index);
        value *= DAT_00AEBBF8;
        float denominator = (float)count;
        return (float)(value / denominator);
    }
    return DAT_00B4CC84;
}



