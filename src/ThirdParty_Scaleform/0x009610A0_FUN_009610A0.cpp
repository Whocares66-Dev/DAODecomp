// Candidate for 0x009610A0 FUN_009610A0. Check: python tools/daocheck.py <this file>

struct GFxFontSub { float FUN_009607E0(int); };

class GFxFontDataCompactedGfx {
public:
    virtual float vfunction11(int);
    char pad0[0x30 - 4];
    GFxFontSub sub;
    char pad1[0x64 - 0x31];
    int unk64;
};

// FUNCTION: 0x009610A0
float GFxFontDataCompactedGfx::vfunction11(int p) {
    if (p == -1)
        return 512.0f;
    int i = unk64;
    double g = sub.FUN_009607E0(p) * 1024.0;
    float d = (float)(unsigned int)i;
    return (float)(g / d);
}
