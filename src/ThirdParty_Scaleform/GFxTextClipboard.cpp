// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxTextClipboard.h"

// From src/ThirdParty_Scaleform/0x00922880_FUN_00922880.cpp
// FUNCTION: 0x00922880
GFxTextClipboard::GFxTextClipboard() : GFxState(GFxState::State_TextClipboard), pStyledText(0)
{ }

// From src/ThirdParty_Scaleform/0x009228C0_FUN_009228C0.cpp
// FUNCTION: 0x009228C0
GFxTextClipboard::~GFxTextClipboard() {
    ReleaseStyledText();
}
