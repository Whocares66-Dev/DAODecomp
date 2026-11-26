// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <stdlib.h>
#include "gfx/Text/GFxTextCore.h"
#include "gfx/Text/GFxSGMLParser.h"
#include "gfx/GTLTypes.h"
#include "gfx/GFxString.h"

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

// Applies a "#rrggbb" colour to each style.

class GFxTextStyle;

// The CSS style manager: its header (Text/GFxStyleSheet.h) is not in include/, which is built with
// GFC_NO_CSS_SUPPORT. Declared as far as its destructor needs. The key layout {type, name, hash} is the one
// 0x009A90C0 builds (hash = the name's Bernstein hash + type) and 0x009AA900 compares.
class GFxTextStyleKey
{
public:
    int Type;
    GFxString Value;
    UPInt HashValue;

    struct HashFunctor
    {
        UPInt operator()(const GFxTextStyleKey& key) const { return key.HashValue; }
    };
};

class GFxTextStyleManager
{
public:
    typedef GTL::ghash<GFxTextStyleKey, GFxTextStyle*, GFxTextStyleKey::HashFunctor> StyleHash;

    ~GFxTextStyleManager();

    void ClearStyles();

protected:
    StyleHash Styles;
};

// The style hash's clear stays out of line (0x009AA970).
template<> void GFxTextStyleManager::StyleHash::container::clear();

// Deletes the styles, then the style hash.

// From src/ThirdParty_Scaleform/0x009A9190_FUN_009A9190.cpp
// FUNCTION: 0x009A9190
void __stdcall FUN_009A9190(GTL::garray<GFxTextStyle*>& styles, const GTL::garray<Token<char> >& tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2) return;
    }
    const Token<char>& t = tokens[i];
    if (t.Type != 4 || t.Length != 7) return;
    char* volatile end = 0;
    const char* text = t.pData + 1;
    UInt32 color = strtol(text, (char**)&end, 16);
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->mTextFormat.SetColor32(color);
}

// From src/ThirdParty_Scaleform/0x009A9650_FUN_009A9650.cpp
// FUNCTION: 0x009A9650
void __stdcall FUN_009A9650(GTL::garray<GFxTextStyle*>& styles, const GTL::garray<Token<wchar_t> >& tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2) return;
    }
    const Token<wchar_t>& t = tokens[i];
    if (t.Type != 4 || t.Length != 7) return;
    wchar_t* volatile end = 0;
    const wchar_t* text = t.pData + 1;
    UInt32 color = wcstol(text, (wchar_t**)&end, 16);
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->mTextFormat.SetColor32(color);
}

// From src/ThirdParty_Scaleform/0x009ABC50_FUN_009ABC50.cpp
// FUNCTION: 0x009ABC50
GFxTextStyleManager::~GFxTextStyleManager()
{
    ClearStyles();
}
