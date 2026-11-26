#include "gfx/GFxButton.h"

// Emits GFxButtonCharacterDef::GetResourceTypeCode (returns MakeTypeCode(RT_ButtonDef) = 0x8100, GFxResource slot 2).
#pragma inline_depth(0)
UInt ForceEmit_GFxButtonCharacterDef_GetResourceTypeCode(const GFxButtonCharacterDef* def)
{
    return def->GFxButtonCharacterDef::GetResourceTypeCode();
}
#pragma inline_depth()

// FUNCTION: 0x00972250 GFxButtonCharacterDef::GetResourceTypeCode
