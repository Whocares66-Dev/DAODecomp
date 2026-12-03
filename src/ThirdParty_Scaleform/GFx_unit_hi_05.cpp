// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"

extern bool GFxPairLess(const GFxFontCompactor::KerningPairType &a, const GFxFontCompactor::KerningPairType &b);

// Serializes the glyph info table and sorted kerning table at the end of a compacted font.
// From src/ThirdParty_Scaleform/0x009DA220_FUN_009DA220.cpp
// FUNCTION: 0x009DA220
void GFxFontCompactor::EndFont()
{
    UInt i;
    for (i = 0; i < GlyphInfoTable.size(); ++i)
    {
        const GlyphInfoType &gi = GlyphInfoTable[i];
        UInt a = gi.GlyphCode;
        Encoder.WriteChar(UByte(a));
        a >>= 8;
        Encoder.WriteChar(UByte(a));
        SInt b = (SInt16)gi.AdvanceX;
        Encoder.WriteChar(UByte(b));
        b >>= 8;
        Encoder.WriteChar(UByte(b));
        Encoder.WriteUInt32fixlen(gi.GlobalOffset);
    }
    GAlg::QuickSort(KerningTable, GFxPairLess);
    Encoder.WriteUInt30(KerningTable.size());
    for (i = 0; i < KerningTable.size(); ++i)
    {
        const KerningPairType &kp = KerningTable[i];
        UInt a = kp.Char1;
        Encoder.WriteChar(UByte(a));
        a >>= 8;
        Encoder.WriteChar(UByte(a));
        UInt b = kp.Char2;
        Encoder.WriteChar(UByte(b));
        b >>= 8;
        Encoder.WriteChar(UByte(b));
        SInt c = kp.Adjustment;
        Encoder.WriteChar(UByte(c));
        c >>= 8;
        Encoder.WriteChar(UByte(c));
    }
}
