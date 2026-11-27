// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

// Parses a UTF-8 CSS stylesheet buffer via ParseCSSImpl<char>.
// FUNCTION: 0x009AC050
bool GFxTextStyleManager::ParseCSS(const char* buffer, UPInt len)
{
    return ParseCSSImpl(buffer, len);
}

// Parses a wide-character CSS stylesheet buffer via ParseCSSImpl<wchar_t>.
// FUNCTION: 0x009AC060
bool GFxTextStyleManager::ParseCSS(const wchar_t* buffer, UPInt len)
{
    return ParseCSSImpl(buffer, len);
}
