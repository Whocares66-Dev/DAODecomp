// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxStyledText.h"

struct GFxTextLinkFormat
{
    GPtr<GFxTextFormat> pFormat;
    UInt32 unk4;
    UInt32 unk8;

    bool operator==(const GFxTextLinkFormat& o) const
    {
        return pFormat == o.pFormat && unk4 == o.unk4 && unk8 == o.unk8;
    }
};

// FUNCTION: 0x00927730 GRangeDataArray<GFxTextLinkFormat>::SetRange
template void GRangeDataArray<GFxTextLinkFormat>::SetRange(const GTypedRangeData& range);
