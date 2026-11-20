struct Decoder { int pad0[5]; float FUN_0095ECE0(int index); };
struct GFxFontDataCompactedSwf {
    int pad0[14];
    Decoder decoder;
    unsigned int count;
    int pad50[7];
    unsigned int denominator;
    float vfunction9(unsigned int index);
};
// Returns a scaled decoded value, or the default for an invalid index.
// FUNCTION: 0x009600C0
float GFxFontDataCompactedSwf::vfunction9(unsigned int index) {
    if (index != 0xffffffff && index < count)
        return (float)(decoder.FUN_0095ECE0(index) * 1024.0 / (float)denominator);
    return 512.0f;
}

