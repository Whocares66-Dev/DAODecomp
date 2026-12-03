// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

#include "gfx/Text/GFxTextStyleParserHandler.h"
#include "gfx/Text/GFxSGMLParser.h"
#include <stdlib.h>
#include <string.h>
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <new>
#include <windows.h>
#include "CSSHandler.h" // verified class header (tools/adopt.py)

// FUNCTION: 0x009A9120 std::ghash_set::const_iterator::operator++
template void GFxTextStyleManager::StyleHash::container::const_iterator::operator++();

// Applies a "#rrggbb" colour to each style.
// FUNCTION: 0x009A9190
template <>
void TextStyleParserHandler<char>::FUN_009A9190(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 4 || t.Length != 7)
        return;
    char *volatile end = 0;
    const char *text = t.pData + 1;
    UInt32 color = strtol(text, (char **)&end, 16);
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->TextFormat.SetColor32(color);
}

// Applies a numeric letter spacing to each style.
// FUNCTION: 0x009A93B0
template <>
void TextStyleParserHandler<char>::FUN_009A93B0(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 3)
        return;
    char *end = 0;
    const char *text = t.pData;
    Float value = (Float)strtod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetLetterSpacing(value);
}

// Applies a numeric left margin to each style.
// FUNCTION: 0x009A9450
template <>
void TextStyleParserHandler<char>::FUN_009A9450(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 3)
        return;
    char *end = 0;
    const char *text = t.pData;
    Float value = (Float)strtod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetLeftMargin((UInt)value);
}

// Applies a numeric right margin to each style.
// FUNCTION: 0x009A9500
template <>
void TextStyleParserHandler<char>::FUN_009A9500(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 3)
        return;
    char *end = 0;
    const char *text = t.pData;
    Float value = (Float)strtod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetRightMargin((UInt)value);
}

// Applies a numeric indent to each style.
// FUNCTION: 0x009A95B0
template <>
void TextStyleParserHandler<char>::FUN_009A95B0(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 3)
        return;
    char *end = 0;
    const char *text = t.pData;
    Float value = (Float)strtod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetIndent((SInt)value);
}

// Applies a "#rrggbb" colour to each style.
// FUNCTION: 0x009A9650
template <>
void TextStyleParserHandler<wchar_t>::FUN_009A9650(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t> &t = tokens[i];
    if (t.Type != 4 || t.Length != 7)
        return;
    wchar_t *volatile end = 0;
    const wchar_t *text = t.pData + 1;
    UInt32 color = wcstol(text, (wchar_t **)&end, 16);
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->TextFormat.SetColor32(color);
}

// Applies a numeric letter spacing to each style.
// FUNCTION: 0x009A9870
template <>
void TextStyleParserHandler<wchar_t>::FUN_009A9870(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t> &t = tokens[i];
    if (t.Type != 3)
        return;
    wchar_t *end = 0;
    const wchar_t *text = t.pData;
    Float value = (Float)wcstod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetLetterSpacing(value);
}

// Applies a numeric left margin to each style.
// FUNCTION: 0x009A9910
template <>
void TextStyleParserHandler<wchar_t>::FUN_009A9910(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t> &t = tokens[i];
    if (t.Type != 3)
        return;
    wchar_t *end = 0;
    const wchar_t *text = t.pData;
    Float value = (Float)wcstod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetLeftMargin((UInt)value);
}

// Applies a numeric right margin to each style.
// FUNCTION: 0x009A99C0
template <>
void TextStyleParserHandler<wchar_t>::FUN_009A99C0(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t> &t = tokens[i];
    if (t.Type != 3)
        return;
    wchar_t *end = 0;
    const wchar_t *text = t.pData;
    Float value = (Float)wcstod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetRightMargin((UInt)value);
}

// Applies a numeric indent to each style.
// FUNCTION: 0x009A9A70
template <>
void TextStyleParserHandler<wchar_t>::FUN_009A9A70(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<wchar_t> &t = tokens[i];
    if (t.Type != 3)
        return;
    wchar_t *end = 0;
    const wchar_t *text = t.pData;
    Float value = (Float)wcstod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetIndent((SInt)value);
}

// Applies a display mode (inline, block or none) to each style.
// FUNCTION: 0x009A9CE0 std::ghashset_entry<GFxTextStyleKey>::ghashset_entry
typedef GTL::ghash_node<GFxTextStyleKey, GFxTextStyle *, GFxTextStyleKey::HashFunctor> GFxTextStyleNode;
template GTL::ghashset_entry<GFxTextStyleNode, GFxTextStyleNode::node_hashf>::ghashset_entry(
    const GTL::ghashset_entry<GFxTextStyleNode, GFxTextStyleNode::node_hashf> &);

// FUNCTION: 0x009A9D20
template <>
void TextStyleParserHandler<char>::FUN_009A9D20(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const char *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    GFxTextParagraphFormat::DisplayType display = GFxTextParagraphFormat::Display_Inline;
    if (GFxSGMLParser<char>::StrCompare(text, "inline", len < 6 ? len : 6) == 0)
        display = GFxTextParagraphFormat::Display_Inline;
    else if (GFxSGMLParser<char>::StrCompare(text, "block", len < 5 ? len : 5) == 0)
        display = GFxTextParagraphFormat::Display_Block;
    else if (GFxSGMLParser<char>::StrCompare(text, "none", len < 4 ? len : 4) == 0)
        display = GFxTextParagraphFormat::Display_None;
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->ParagraphFormat.SetDisplay(display);
}

// Applies font-style ("normal" or "italic") to each style.
// FUNCTION: 0x009A9E10
template <>
void TextStyleParserHandler<char>::FUN_009A9E10(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const char *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<char>::StrCompare(text, "normal", len < 6 ? len : 6) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetItalic(false);
    }
    else if (GFxSGMLParser<char>::StrCompare(text, "italic", len < 6 ? len : 6) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetItalic(true);
    }
}

// Applies kerning (true or false) to each style.
// FUNCTION: 0x009A9FD0
template <>
void TextStyleParserHandler<char>::FUN_009A9FD0(GTL::garray<GFxTextStyle *> &styles,
                                                const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const char *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<char>::StrCompare(text, "true", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetKerning(true);
    }
    else if (GFxSGMLParser<char>::StrCompare(text, "false", len < 5 ? len : 5) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetKerning(false);
    }
}

// Applies CSS text-align property ("left", "center", "right", "justify") to
// each GFxTextStyle.
// FUNCTION: 0x009AA0B0
template <>
void TextStyleParserHandler<char>::ParseTextAlign(GTL::garray<GFxTextStyle *> *styles,
                                                  GTL::garray<GFxCSSValue<char> > *values)
{
    UPInt idx = 0;
    if ((*values)[0].Type == 2)
    {
        idx = 1;
        if (values->size() < 2)
            return;
    }
    GFxCSSValue<char> &val = (*values)[idx];
    if (val.Type != 0 && (val.Type != 1 || val.Length <= 2))
        return;
    UPInt len = val.Length;
    const char *text = val.pData;
    if (val.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLCharIter<char>::StrCompare(text, "left", len < 4 ? len : 4) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
    }
    else if (GFxSGMLCharIter<char>::StrCompare(text, "center", len < 6 ? len : 6) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
    }
    else if (GFxSGMLCharIter<char>::StrCompare(text, "right", len < 5 ? len : 5) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
    }
    else if (GFxSGMLCharIter<char>::StrCompare(text, "justify", len < 7 ? len : 7) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
    }
}

// Applies a display mode (inline, block or none) to each style.
// Applies the text decoration (none or underline) to each style.
// FUNCTION: 0x009AA230
template <>
void TextStyleParserHandler<char>::ParseTextDecoration(GTL::garray<GFxTextStyle *> &styles,
                                                       const GTL::garray<GFxCSSValue<char> > &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    UPInt len = t.Length;
    const char *text = t.pData;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLCharIter<char>::StrCompare(text, "none", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(false);
    }
    else if (GFxSGMLCharIter<char>::StrCompare(text, "underline", len < 9 ? len : 9) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(true);
    }
}

// FUNCTION: 0x009AA310
template <>
void TextStyleParserHandler<wchar_t>::FUN_009AA310(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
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
    const wchar_t *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    GFxTextParagraphFormat::DisplayType display = GFxTextParagraphFormat::Display_Inline;
    if (GFxSGMLParser<wchar_t>::StrCompare(text, "inline", len < 6 ? len : 6) == 0)
        display = GFxTextParagraphFormat::Display_Inline;
    else if (GFxSGMLParser<wchar_t>::StrCompare(text, "block", len < 5 ? len : 5) == 0)
        display = GFxTextParagraphFormat::Display_Block;
    else if (GFxSGMLParser<wchar_t>::StrCompare(text, "none", len < 4 ? len : 4) == 0)
        display = GFxTextParagraphFormat::Display_None;
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->ParagraphFormat.SetDisplay(display);
}

// Applies the font style (normal or italic) to each style.
// FUNCTION: 0x009AA400
template <>
void TextStyleParserHandler<wchar_t>::FUN_009AA400(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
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
    const wchar_t *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<wchar_t>::StrCompare(text, "normal", len < 6 ? len : 6) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetItalic(false);
    }
    else if (GFxSGMLParser<wchar_t>::StrCompare(text, "italic", len < 6 ? len : 6) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetItalic(true);
    }
}

// FUNCTION: 0x009AA6A0
template <>
void TextStyleParserHandler<wchar_t>::ParseTextAlign(GTL::garray<GFxTextStyle *> &styles,
                                                     const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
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
    const wchar_t *text = t.pData;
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

// Applies the text decoration (none or underline) to each style.
// FUNCTION: 0x009AA820
template <>
void TextStyleParserHandler<wchar_t>::ParseTextDecoration(GTL::garray<GFxTextStyle *> &styles,
                                                          const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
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
    const wchar_t *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<wchar_t>::StrCompare(text, "none", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(false);
    }
    else if (GFxSGMLParser<wchar_t>::StrCompare(text, "underline", len < 9 ? len : 9) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(true);
    }
}

// FUNCTION: 0x009AA970 std::ghash_set::clear
template void GFxTextStyleManager::StyleHash::container::clear();

// FUNCTION: 0x009A9BA0 std::garray<GFxCSSValue<char> >::resize_impl
template void GTL::garray<GFxCSSValue<char> >::resize_impl(UPInt);

// Dispatches a parsed property to its value parser.
// FUNCTION: 0x009AA9E0
template <> void TextStyleParserHandler<char>::OnDeclaration(Token *property, Tokens *values, Styles *styles)
{
    GFxString name;
    name.AppendString(property->pData, property->Length);
    if (values->size() < 1)
        return;
    if (name == "color")
        FUN_009A9190(*styles, *values);
    else if (name == "display")
        FUN_009A9D20(*styles, *values);
    else if (name == "font-family")
        FUN_009A9220(*styles, *values);
    else if (name == "font-size")
        FUN_009A9330(*styles, *values);
    else if (name == "font-style")
        FUN_009A9E10(*styles, *values);
    else if (name == "font-weight")
        FUN_009A9EF0(*styles, *values);
    else if (name == "kerning")
        FUN_009A9FD0(*styles, *values);
    else if (name == "letter-spacing")
        FUN_009A93B0(*styles, *values);
    else if (name == "margin-left")
        FUN_009A9450(*styles, *values);
    else if (name == "margin-right")
        FUN_009A9500(*styles, *values);
    else if (name == "text-align")
        ParseTextAlign(styles, values);
    else if (name == "text-decoration")
        ParseTextDecoration(*styles, *values);
    else if (name == "text-indent")
        FUN_009A95B0(*styles, *values);
}

// Dispatches a parsed property to its value parser.
// FUNCTION: 0x009AAC10
template <> void TextStyleParserHandler<wchar_t>::OnDeclaration(Token *property, Tokens *values, Styles *styles)
{
    GFxString name;
    name.AppendString(property->pData, property->Length);
    if (values->size() < 1)
        return;
    if (name == "color")
        FUN_009A9650(*styles, *values);
    else if (name == "display")
        FUN_009AA310(*styles, *values);
    else if (name == "font-family")
        FUN_009A96E0(*styles, *values);
    else if (name == "font-size")
        FUN_009A97F0(*styles, *values);
    else if (name == "font-style")
        FUN_009AA400(*styles, *values);
    else if (name == "font-weight")
        FUN_009AA4E0(*styles, *values);
    else if (name == "kerning")
        FUN_009AA5C0(*styles, *values);
    else if (name == "letter-spacing")
        FUN_009A9870(*styles, *values);
    else if (name == "margin-left")
        FUN_009A9910(*styles, *values);
    else if (name == "margin-right")
        FUN_009A99C0(*styles, *values);
    else if (name == "text-align")
        ParseTextAlign(*styles, *values);
    else if (name == "text-decoration")
        ParseTextDecoration(*styles, *values);
    else if (name == "text-indent")
        FUN_009A9A70(*styles, *values);
}

// FUNCTION: 0x009AB7B0
void GFxTextStyle::Reset()
{
    TextFormat = GFxTextFormat();
    ParagraphFormat = GFxTextParagraphFormat();
}

// FUNCTION: 0x009ABC50
GFxTextStyleManager::~GFxTextStyleManager()
{
    ClearStyles();
}

// The same code as every other return-this function; the linker keeps one copy.
const GFxTextStyleManager::StyleHash &GFxTextStyleManager::GetStyles() const
{
    return Styles;
}

// FUNCTION: 0x009ABE90
void GFxTextStyleManager::ClearStyle(GFxTextStyleKey::KeyType type, const char *name, UPInt len)
{
    if (len == GFC_MAX_UPINT)
        len = strlen(name);
    GFxString str(name, len);
    ClearStyle(type, str);
}

template <> bool GFxTextStyleManager::ParseCSSImpl<wchar_t>(const wchar_t *buffer, UPInt len);

// FUNCTION: 0x009AC050
bool GFxTextStyleManager::ParseCSS(const char *buffer, UPInt len)
{
    return ParseCSSImpl(buffer, len);
}

// Parses a wide-character CSS stylesheet buffer via ParseCSSImpl<wchar_t>.
// FUNCTION: 0x009AC060
bool GFxTextStyleManager::ParseCSS(const wchar_t *buffer, UPInt len)
{
    return ParseCSSImpl(buffer, len);
}

// FUNCTION: 0x009A90C0
void *__fastcall FUN_009A90C0(GFxTextStyleKey *self, void *, GFxTextStyleKey::KeyType type, GFxString name)
{
    self->Type = type;
    SInt32 *data = *reinterpret_cast<SInt32 **>(&name);
    *reinterpret_cast<SInt32 *volatile *>(&self->Value) = data;
    GAtomicOps<SInt32>::ExchangeAdd_NoSync(data + 2, 1);
    self->HashValue = GFxString::BernsteinHashFunction(name.ToCStr(), name.GetSize(), 0x1505) + self->Type;
    return self;
}

// FUNCTION: 0x009A9330
template <> void TextStyleParserHandler<char>::FUN_009A9330(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 3)
        return;
    char *end = 0;
    const char *text = t.pData;
    Float value = (Float)strtod(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetFontSize(value);
}

bool FUN_009A9B10(GFxTextStyleKey a, GFxTextStyleKey b);

// FUNCTION: 0x009A9C50
bool __fastcall FUN_009A9C50(const GFxTextStyleKey *self, void *, const GFxTextStyleKey &other)
{
    return FUN_009A9B10(*self, other);
}

// FUNCTION: 0x009A9CB0 std::ghashset_entry<std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>,std::ghash_node<GFxTextStyleKey,GFxTextStyle *,GFxTextStyleKey::HashFunctor>::node_hashf>::clear
template void GTL::ghashset_entry<GFxTextStyleNode, GFxTextStyleNode::node_hashf>::clear();

// FUNCTION: 0x009A9EF0
template <> void TextStyleParserHandler<char>::FUN_009A9EF0(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    UPInt len = t.Length;
    const char *text = t.pData;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    UPInt n = len < 6 ? len : 6;
    if (GFxSGMLCharIter<char>::StrCompare(text, "normal", n) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetBold(false);
    }
    else
    {
        if (len >= 4)
            len = 4;
        if (GFxSGMLCharIter<char>::StrCompare(text, "bold", len) == 0)
            for (UPInt j = 0; j < styles.size(); ++j)
                styles[j]->TextFormat.SetBold(true);
    }
}

template <> void GFxTextStyleManager::StyleHash::container::set_raw_capacity(size_t);

// FUNCTION: 0x009AB8E0 std::ghash_set::add
template void GFxTextStyleManager::StyleHash::container::add<GFxTextStyleNode>(const GFxTextStyleNode &, size_t);

// FUNCTION: 0x009ABAC0 std::ghash_set::add
template void GFxTextStyleManager::StyleHash::container::add<GFxTextStyleNode::node_ref>(
    const GFxTextStyleNode::node_ref &, size_t);

__declspec(nothrow) const GFxTextStyle *__fastcall FUN_009ABC60(const GFxTextStyleManager *, void *,
                                                                GFxTextStyleKey::KeyType, const GFxString &);

// FUNCTION: 0x009ABD60
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const wchar_t *name, UPInt len) const
{
    if (len == GFC_MAX_UPINT)
        len = gfc_wcslen(name);
    GFxString key;
    key.AppendString(name, len);
    typedef const GFxTextStyle *(__thiscall * Lookup)(const GFxTextStyleManager *, GFxTextStyleKey::KeyType,
                                                      const GFxString &);
    return reinterpret_cast<Lookup>(FUN_009ABC60)(this, type, key);
}

struct StyleParseState
{
    GFxCSSValue<wchar_t> selector, property;
    GTL::garray<GFxCSSValue<wchar_t> > values;
    bool partialSelector, readingValue;
    unsigned line, column;

    StyleParseState() : partialSelector(false), readingValue(false)
    {
    }
    bool Parse(const wchar_t *text, UPInt length, CSSHandler<wchar_t> *handler, GTL::garray<GFxTextStyle *> *formats);
};

// FUNCTION: 0x009ABFA0
template <> bool GFxTextStyleManager::ParseCSSImpl<wchar_t>(const wchar_t *buffer, UPInt len)
{
    StyleParseState st;
    GTL::garray<GFxTextStyle *> arr;
    TextStyleParserHandler<wchar_t> h(this);
    return st.Parse(buffer, len, &h, &arr);
}
