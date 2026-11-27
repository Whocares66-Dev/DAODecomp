// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxString.h"

// From src/ThirdParty_Scaleform/0x0090DA70_GFxString_GFxString.cpp
// FUNCTION: 0x0090DA70 GFxString::GFxString
#pragma inline_depth(0)
GFxString GFxString_Copy(const GFxString &text) { return text; }
#pragma inline_depth()

// From src/ThirdParty_Scaleform/0x0091F8C0_GFxString_operator_equals.cpp
// FUNCTION: 0x0091F8C0 GFxString::operator==
bool (GFxString::*GFxString_EqualsText)(const char *) const =
    &GFxString::operator==;

// From src/ThirdParty_Scaleform/0x00984D90_GFxString_CompareNoCase.cpp
// FUNCTION: 0x00984D90 GFxString::CompareNoCase
int (GFxString::*GFxString_CompareNoCaseString)(const GFxString &) const =
    &GFxString::CompareNoCase;
