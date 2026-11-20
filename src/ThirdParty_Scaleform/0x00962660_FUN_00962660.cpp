class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    void SetRefCountMode(int mode) throw();
    int pad4[3];
};
class GFxFont : public GRefCountBaseImpl {
public:
    float unk10, unk14, unk18;
    int unk1C; void* unk20;
    __forceinline GFxFont() {
        unk10 = 0.0; unk14 = 0.0; unk18 = 0.0; unk1C = 0;
        SetRefCountMode(1); unk20 = 0;
    }
};
class GFxFontData : public GFxFont {
public:
    volatile int unk24, unk28, unk2C; void* volatile unk30; volatile int unk34; void* volatile unk38; volatile int unk3C, unk40, unk44;
    GFxFontData();
};
// Initializes the font data and its base font.
// FUNCTION: 0x00962660
GFxFontData::GFxFontData() {
    unk24 = 0; unk28 = 0; unk2C = 0; unk30 = 0; unk34 = 0;
    unk38 = 0; unk3C = 0; unk40 = 0; unk44 = 0;
}
