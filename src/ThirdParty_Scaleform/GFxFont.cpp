#include "../../include/GFxFont.h"

extern const char DAT_00ADFF52[];

// From src/ThirdParty_Scaleform/0x0095E350_FUN_0095E350.cpp
// FUNCTION: 0x0095E350
void* GFxFont::vfunction17(void* value)
{
    ((GFxFont*)value)->FUN_0090F2A0(DAT_00ADFF52);
    return value;
}

GFxFont::GFxFont() {}

