// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"

// Binary search of the sorted 6-byte kerning records (char1, char2, adjustment) of a compacted font.
// FUNCTION: 0x0095EEF0
template<class ContainerType>
Float GFxCompactedFont<ContainerType>::GetKerningAdjustment(UInt lastCode, UInt thisCode) const
{
    int end = (int)NumKerningPairs - 1;
    int beg = 0;
    while (beg <= end)
    {
        int  mid   = (end + beg) / 2;
        UInt pos   = KerningTablePos + mid * (2+2+2);
        UInt char1 = Decoder.ReadUInt16fixlen(pos);
        UInt char2 = Decoder.ReadUInt16fixlen(pos + 2);
        if (char1 == lastCode && char2 == thisCode)
        {
            return Float(Decoder.ReadSInt16fixlen(pos + 4));
        }
        else
        {
            bool pairLess = (lastCode != char1) ? (lastCode < char1) : (thisCode < char2);
            if (pairLess) end = mid - 1;
            else          beg = mid + 1;
        }
    }
    return 0;
}

template Float GFxCompactedFont<GPodVector<UByte> >::GetKerningAdjustment(UInt lastCode, UInt thisCode) const;
