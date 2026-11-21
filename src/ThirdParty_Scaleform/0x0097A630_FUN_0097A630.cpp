class GFxFontResource;

struct GlyphEntry {
    GFxFontResource* font;
    char pad4[0x24];
};

struct GlyphArray {
    GlyphEntry* data;
    unsigned size;
    __forceinline const GlyphEntry& operator[](unsigned index) const {
        return data[index];
    }
};

struct PackingConfig {
    char pad0[0x24];
    bool separateFonts;
};

// The caller at 0x0097ACF0 constructs this 356-byte object on the stack.
struct Buffer356 {
    PackingConfig* config;
    int FUN_0097A2C0(GlyphArray* glyphs, unsigned begin, unsigned end, int textureCount);
    int FUN_0097A630(GlyphArray* volatile input);
};

__forceinline int ProcessRange(Buffer356* packer, GlyphArray* glyphs,
                               unsigned begin, unsigned end, int textureCount)
{
    return packer->FUN_0097A2C0(glyphs, begin, end, textureCount);
}

// Packs glyphs together or in consecutive runs by font and returns the texture count.
// FUNCTION: 0x0097A630
int Buffer356::FUN_0097A630(GlyphArray* volatile input)
{
    int count = 0;
    if (config->separateFonts) {
        GlyphArray* glyphs = input;
        unsigned begin = 0;
        unsigned i = 1;
        if (i < glyphs->size) {
            do {
                if ((*glyphs)[i - 1].font != (*glyphs)[i].font) {
                    count = FUN_0097A2C0(glyphs, begin, i, count);
                    begin = i;
                }
                ++i;
            } while (i < glyphs->size);
        }
        unsigned end = glyphs->size;
        return ProcessRange(this, glyphs, begin, end, count);
    } else {
        GlyphArray* glyphs = input;
        return ProcessRange(this, glyphs, 0, glyphs->size, 0);
    }
}

