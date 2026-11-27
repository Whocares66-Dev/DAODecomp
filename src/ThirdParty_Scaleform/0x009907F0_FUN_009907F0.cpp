// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyledText.h"

// Parses wide-character HTML into styled text paragraphs via ParseHtmlImpl<wchar_t>.
// FUNCTION: 0x009907F0
bool GFxStyledText::ParseHtml(const wchar_t* phtml, UPInt htmlSize, HTMLImageTagInfoArray* pimgInfoArr,
    bool multiline, bool condenseWhite, const GFxTextStyleManager* pstyleMgr)
{
    return ParseHtmlImpl(phtml, htmlSize, pimgInfoArr, multiline, condenseWhite, pstyleMgr);
}
