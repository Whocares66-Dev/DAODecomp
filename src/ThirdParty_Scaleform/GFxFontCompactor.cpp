#include "gfx/GFxFontCompactor.h"

// FUNCTION: 0x009D8730
GFxFontCompactor::GFxFontCompactor(ContainerType *container) : Encoder(*container), Decoder(*container)
{
}

// FUNCTION: 0x009D87C0
GFxFontCompactor::~GFxFontCompactor() throw()
{
}

// Writes the font header: the name, flags, nominal size and metrics, then
// room for the glyph count and the glyph-table position, and empties the
// per-font tables.
// FUNCTION: 0x009DA6E0
void GFxFontCompactor::StartFont(const char *name, UInt flags, UInt nominalSize, int ascent, int descent, int leading)
{
    while (*name)
        Encoder.WriteChar(*name++);
    Encoder.WriteChar(0);

    FontStartPos = Encoder.GetSize();
    Encoder.WriteUInt16fixlen(flags);
    Encoder.WriteUInt16fixlen(nominalSize);
    Encoder.WriteSInt16fixlen(ascent);
    Encoder.WriteSInt16fixlen(descent);
    Encoder.WriteSInt16fixlen(leading);

    FontNumGlyphs = 0;
    FontTotalGlyphBytes = 0;
    FontMetricsPos = Encoder.GetSize();
    Encoder.WriteUInt32fixlen(0);
    Encoder.WriteUInt32fixlen(0);

    GlyphCodes.clear();
    GlyphInfoTable.removeAll();
    KerningTable.removeAll();
}
