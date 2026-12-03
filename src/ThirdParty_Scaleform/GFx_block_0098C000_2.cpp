// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

// FUNCTION: 0x0098D380 GFxStyledText::AppendString
extern UPInt (GFxStyledText::*const EmitStyledTextAppendString)(
    const wchar_t *, UPInt, const GFxTextFormat *, const GFxTextParagraphFormat *) = &GFxStyledText::AppendString;
