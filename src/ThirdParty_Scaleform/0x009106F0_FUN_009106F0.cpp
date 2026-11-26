// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeCharacterDef.h"

// Returns MakeTypeCode(RT_ShapeDef) == 0x8500 for GFxShapeCharacterDef / GFxConstShapeCharacterDef slot 2.
// FUNCTION: 0x009106F0
UInt GFxShapeCharacterDef::GetResourceTypeCode() const
{
    return MakeTypeCode(RT_ShapeDef);
}
