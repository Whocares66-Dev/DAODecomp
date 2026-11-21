#include "../../include/GFxTextureGlyphData.h"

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
