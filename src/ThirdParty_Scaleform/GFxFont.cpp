#include "../../include/GFxFont.h"

extern const char DAT_00ADFF52[];

// From src/ThirdParty_Scaleform/0x0095E350_FUN_0095E350.cpp
// FUNCTION: 0x0095E350
void* GFxFont::vfunction17(void* value)
{
    ((GFxFont*)value)->FUN_0090F2A0(DAT_00ADFF52);
    return value;
}

GFxFont::GFxFont() : unk10(0), unk14(0), unk18(0), unk1C(0)
{
    SetRefCountMode(1);
}
