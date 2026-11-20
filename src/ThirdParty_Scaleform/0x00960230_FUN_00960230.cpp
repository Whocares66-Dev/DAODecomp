struct GFxFont_data { float FUN_0095EEF0(unsigned a, unsigned b); };
struct GFxFontDataCompactedGfx { char pad0[0x30]; GFxFont_data data; char pad64[0x64 - 0x30 - sizeof(GFxFont_data)]; unsigned unk64; float FUN_00960230(unsigned a, unsigned b); };
// Scales the compacted font value by its units per em.
// FUNCTION: 0x00960230
float GFxFontDataCompactedGfx::FUN_00960230(unsigned a, unsigned b) {
    return (float)(data.FUN_0095EEF0(a, b) * 1024.0 / (float)unk64);
}
