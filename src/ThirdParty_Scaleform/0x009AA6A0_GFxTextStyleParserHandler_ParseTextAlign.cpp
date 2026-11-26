// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"
#include "gfx/Text/GFxSGMLParser.h"

template <typename Char>
struct GFxCSSValue
{
    int Type;
    const Char* pData;
    UPInt Length;
};

// Parses CSS text-align property and sets alignment on all styles.
// FUNCTION: 0x009AA6A0
void __stdcall FUN_009AA6A0(GTL::garray<GFxTextStyle*>& styles, const GTL::garray<GFxCSSValue<wchar_t> >& tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t>& t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const wchar_t* text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "left", GTL::gmin<UPInt>(len, 4)) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
    }
    else if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "center", GTL::gmin<UPInt>(len, 6)) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
    }
    else if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "right", GTL::gmin<UPInt>(len, 5)) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
    }
    else if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "justify", GTL::gmin<UPInt>(len, 7)) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
    }
}
