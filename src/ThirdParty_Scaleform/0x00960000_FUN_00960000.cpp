// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; function-local static with nonthrowing constructor exactly reproduces all 93 bytes. NAME: 0x00C3FB04 has an empty library name, which cannot be declared in C++; checker incorrectly rejects the compiler-generated local-static name despite the address being unnamed.
struct GRefCountBaseImpl { GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); };
struct GFxTextureGlyph : GRefCountBaseImpl {
    int pad04[3]; int unk10; int unk14; int pad18[2]; int unk20; unsigned unk24; int unk28[2];
    GFxTextureGlyph() throw() : unk10(0), unk14(0) {}
    ~GFxTextureGlyph();
    GFxTextureGlyph* FUN_00960000(unsigned index);
};
// Returns the indexed glyph or a shared fallback glyph.
// FUNCTION: 0x00960000
GFxTextureGlyph* GFxTextureGlyph::FUN_00960000(unsigned index) {
    if (index >= unk24) {
    static GFxTextureGlyph fallback;
    return &fallback; }
    return (GFxTextureGlyph*)((char*)unk20 + index * 0x30);
}

