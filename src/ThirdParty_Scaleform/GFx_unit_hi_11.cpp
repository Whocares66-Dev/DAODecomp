// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "gfx/Text/GFxSGMLParser.h"
#include "CSSHandler.h"
#include <string.h>

// Applies normal or bold styling to each object based on the supplied entry.
// From src/ThirdParty_Scaleform/0x009AA4E0_FUN_009AA4E0.cpp
// FUNCTION: 0x009AA4E0
template <> void TextStyleParserHandler<wchar_t>::FUN_009AA4E0(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    UPInt len = t.Length;
    const wchar_t *text = t.pData;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    UPInt n = len < 6 ? len : 6;
    if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "normal", n) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetBold(false);
    }
    else
    {
        if (len >= 4)
            len = 4;
        if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "bold", len) == 0)
        {
            for (UPInt j = 0; j < styles.size(); ++j)
                styles[j]->TextFormat.SetBold(true);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009ABCF0_FUN_009ABCF0.cpp
// FUNCTION: 0x009ABCF0
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len) const
{
    if (len == GFC_MAX_UPINT)
        len = strlen(name);
    GFxString key(name, len);
    return GetStyle(type, key);
}
