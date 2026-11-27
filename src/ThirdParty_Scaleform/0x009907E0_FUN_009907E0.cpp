// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

// Parses UTF-8 HTML into styled text paragraphs via ParseHtmlImpl<char>.
// FUNCTION: 0x009907E0
bool GFxStyledText::ParseHtml(const char* phtml, UPInt htmlSize, HTMLImageTagInfoArray* pimgInfoArr,
    bool multiline, bool condenseWhite, const GFxTextStyleManager* pstyleMgr)
{
    return ParseHtmlImpl(phtml, htmlSize, pimgInfoArr, multiline, condenseWhite, pstyleMgr);
}
