// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"
#include "gfx/Text/GFxTextCore.h"

// Returns the text format's font handle if PresentMask_FontHandle is set, else NULL.
// FUNCTION: 0x00991E40 GFxTextFormat::GetFontHandle
GFxFontHandle* (GFxTextFormat::*g_emit_GetFontHandle)() const = &GFxTextFormat::GetFontHandle;
