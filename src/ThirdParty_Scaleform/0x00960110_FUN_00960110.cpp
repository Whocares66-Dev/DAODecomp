struct FontData { char pad0[0x34]; int field_0x6c; double FUN_0095ED40(unsigned a, unsigned b); };
struct GFxFontDataCompactedSwf { char pad[0x38]; FontData GFxFont_data; float vfunction10(unsigned a, unsigned b); };
// FUNCTION: 0x00960110
float GFxFontDataCompactedSwf::vfunction10(unsigned a, unsigned b) {
    double f = GFxFont_data.FUN_0095ED40(a, b) * 1024.0;
    float n = (float)(unsigned)GFxFont_data.field_0x6c;
    return (float)(f / n);
}
