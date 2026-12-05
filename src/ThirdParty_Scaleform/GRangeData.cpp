// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRange.h"
#include "gfx/Text/GFxTextCore.h"

typedef GRangeData<GPtr<GFxTextFormat> > TextFormatRange;

// FUNCTION: 0x00985F10 GRangeData<GPtr<GFxTextFormat> >::operator=
TextFormatRange &(TextFormatRange::*EmitAssignTextFormatRange())(const TextFormatRange &)
{
    return &TextFormatRange::operator=;
}
