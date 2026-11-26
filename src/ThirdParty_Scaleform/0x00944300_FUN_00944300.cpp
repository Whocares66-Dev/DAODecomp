// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxText.h"

// Returns MakeTypeCode(RT_TextDef) (0x8200) for GFxStaticTextCharacterDef.
// FUNCTION: 0x00944300 GFxStaticTextCharacterDef::GetResourceTypeCode
#pragma inline_depth(0)
UInt EmitGFxStaticTextCharacterDef_GetResourceTypeCode(const GFxStaticTextCharacterDef* p)
{
    return p->GFxStaticTextCharacterDef::GetResourceTypeCode();
}
#pragma inline_depth()
