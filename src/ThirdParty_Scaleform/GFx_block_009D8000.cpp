// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"

template <> void GTL::ghash_set<UInt16>::set_raw_capacity(size_t new_size);

// Inserts a two-byte value into a chained hash table.
// From src/ThirdParty_Scaleform/0x009D8080_FUN_009D8080.cpp
// FUNCTION: 0x009D8080 std::ghash_set<unsigned short>::add
template void GTL::ghash_set<UInt16>::add<UInt16>(const UInt16 &, size_t);

// Hash-table lookup: walks the chain of entries starting at slot idx.
// From src/ThirdParty_Scaleform/0x009D8190_FUN_009D8190.cpp
// FUNCTION: 0x009D8190 std::ghash_set<unsigned short>::find_index_core
template SPInt GTL::ghash_set<UInt16>::find_index_core<UInt16>(const UInt16 &, size_t) const;

// From src/ThirdParty_Scaleform/0x009D81E0_FUN_009D81E0.cpp
// FUNCTION: 0x009D81E0
UPInt GFxFontCompactor::computeGlyphHash(UInt pos) const
{
    UPInt result = 0;
    UInt end = navigateToEndGlyph(pos);
    if (pos < end)
    {
        do
        {
            result = (UPInt)(*Decoder.Data)[pos] ^ (result * 33);
            ++pos;
        } while (pos < end);
    }
    return result;
}

// Compares two compacted glyph ranges in paged byte arrays.
// From src/ThirdParty_Scaleform/0x009D8230_FUN_009D8230.cpp
// FUNCTION: 0x009D8230
bool GFxFontCompactor::glyphsEqual(UInt pos1, const GFxFontCompactor *p2, UInt pos2) const
{
    UInt start = pos1;
    UInt end = navigateToEndGlyph(start);
    UInt otherEnd = p2->navigateToEndGlyph(pos2);
    if (end - start != otherEnd - pos2)
        return false;
    if (start < end)
    {
        do
        {
            if ((*Decoder.Data)[start] != (*p2->Decoder.Data)[pos2])
                return false;
            ++start;
            ++pos2;
        } while (start < end);
    }
    return true;
}

// Writes three 16-bit font metric values into paged storage at FontStartPos.
// From src/ThirdParty_Scaleform/0x009D82D0_FUN_009D82D0.cpp
// FUNCTION: 0x009D82D0
void GFxFontCompactor::SetFontMetrics(int ascent, int descent, int leading)
{
    UInt pos = FontStartPos + 4;
    (*Encoder.Data)[pos] = UByte(ascent);
    ++pos;
    (*Encoder.Data)[pos] = UByte(ascent >> 8);
    pos = FontStartPos + 6;
    (*Encoder.Data)[pos] = UByte(descent);
    ++pos;
    (*Encoder.Data)[pos] = UByte(descent >> 8);
    pos = FontStartPos + 8;
    (*Encoder.Data)[pos] = UByte(leading);
    ++pos;
    (*Encoder.Data)[pos] = UByte(leading >> 8);
}

// Hashes two bytes in reverse order and inserts into the U16 hash table.
// From src/ThirdParty_Scaleform/0x009D83A0_FUN_009D83A0.cpp
// FUNCTION: 0x009D83A0 std::ghash_set<unsigned short>::add
template void GTL::ghash_set<UInt16>::add(const UInt16 &);
