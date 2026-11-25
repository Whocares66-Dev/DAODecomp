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

// Applies a numeric right margin to each style.
// FUNCTION: 0x009A99C0
void __stdcall FUN_009A99C0(GTL::garray<GFxTextStyle*>& styles, const GTL::garray<Token<wchar_t> >& tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2) return;
    }
    const Token<wchar_t>& t = tokens[i];
    if (t.Type != 3) return;
    wchar_t* end = 0;
    const wchar_t* text = t.pData;
    Float value = (Float)wcstod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->mParagraphFormat.SetRightMargin((UInt)value);
}
