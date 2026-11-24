// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxTextClipboard.h"

struct Holder { void Reset(); };

// From src/ThirdParty_Scaleform/0x00922880_FUN_00922880.cpp
// FUNCTION: 0x00922880
GFxTextClipboard::GFxTextClipboard() : GFxState(GFxState::State_TextClipboard)
{ unk14 = 0; unk18 = 0; unk1C = 0; unk20 = 0; unk24 = 0; }

// From src/ThirdParty_Scaleform/0x009228C0_FUN_009228C0.cpp
// FUNCTION: 0x009228C0
GFxTextClipboard::~GFxTextClipboard() throw() {
    ((Holder*)this)->Reset();
    unk14.Clear();
}
