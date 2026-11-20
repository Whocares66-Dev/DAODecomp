struct GRefCountBaseImpl { GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int unk4, unk8; int* unkC; };
struct GFxTextureGlyphData : GRefCountBaseImpl {
    int unk10, unk14; volatile int unk18, unk1C;
    struct Data { volatile int unk0; int unk4; int unk8;  __forceinline void Init() { unk0=0; unk4=0; unk8=0; } void FUN_00911600(unsigned) throw(); } data;
    volatile int unk2C;
    unsigned char unk30;
    GFxTextureGlyphData(unsigned value, unsigned char flag);
};
// Initializes texture glyph data and its embedded collection.
// FUNCTION: 0x00911BC0
GFxTextureGlyphData::GFxTextureGlyphData(unsigned value, unsigned char flag) {
    unk18 = 0x400;
    unk1C = 0x400;
    unk10 = 0x30;
    unk14 = 3;
    data.Init();
    unk2C = 0;
    unk30 = flag;
    data.FUN_00911600(value);
}

