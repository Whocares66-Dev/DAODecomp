struct GFxFontDataCompactedGfx {
    int pad0[16];
    struct Data { int pad[2]; unsigned char* volatile bytes; } *unk40;
    int pad44;
    volatile unsigned unk48;
    int pad4C[6];
    unsigned unk64;
    float FUN_009601C0(int index);
};
// Reads a compacted font value and scales it by the font size.
// FUNCTION: 0x009601C0
float GFxFontDataCompactedGfx::FUN_009601C0(int index) {
    if (index == -1) return 512.0f;
    unsigned char* p = (unsigned char*)(unk48 + index * 8 + 2);
    p += (unsigned)unk40->bytes;
    unsigned value = (short)(p[1] << 8) | p[0];
    return (float)((float)value * 1024.0 / (float)unk64);
}



