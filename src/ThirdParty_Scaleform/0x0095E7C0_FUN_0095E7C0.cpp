class GFxFontDataCompactedGfx {
public:
    char pad0[0x44];
    int unk44;
    bool vfunction16();
};

// FUNCTION: 0x0095E7C0
bool GFxFontDataCompactedGfx::vfunction16()
{
    return unk44 != 0;
}
