// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontManager.h"

// GFxTextFormat::operator== calls the inline GFxFontHandle::operator== out of line; its copy is emitted here.
// From src/ThirdParty_Scaleform/0x00985930_FUN_00985930.cpp
// FUNCTION: 0x00985930 GFxFontHandle::operator==
bool (GFxFontHandle::*EmitFontHandleEquals)(const GFxFontHandle &) const = &GFxFontHandle::operator==;
