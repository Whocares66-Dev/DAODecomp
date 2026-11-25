// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <stdlib.h>
#include "gfx/Text/GFxTextCore.h"
#include "gfx/Text/GFxSGMLParser.h"

// The CSS style sheet types: their header (Text/GFxStyleSheet.h) is not in include/, which is built with
// GFC_NO_CSS_SUPPORT. Layouts from the handlers: a token is {type, text, length}; a style is a text format
// (0x2C bytes) followed by a paragraph format (0x58 bytes in all, allocated by the selector handler 0x009AC070).
template <typename Char> struct Token { int Type; const Char* pData; UPInt Length; };
class GFxTextStyle
{
public:
    GFxTextFormat mTextFormat;
    GFxTextParagraphFormat mParagraphFormat;
};

// Applies kerning (true or false) to each style.
// FUNCTION: 0x009A9FD0
void __stdcall FUN_009A9FD0(GTL::garray<GFxTextStyle*>& styles, const GTL::garray<Token<char> >& tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2) return;
    }
    const Token<char>& t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2)) return;
    const char* text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1) { ++text; len -= 2; }
    if (GFxSGMLParser<char>::StrCompare(text, "true", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->mTextFormat.SetKerning(true);
    }
    else if (GFxSGMLParser<char>::StrCompare(text, "false", len < 5 ? len : 5) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->mTextFormat.SetKerning(false);
    }
}
