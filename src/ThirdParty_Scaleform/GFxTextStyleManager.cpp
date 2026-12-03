// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

#include "gfx/Text/GFxTextStyleParserHandler.h"
#include "gfx/Text/GFxSGMLParser.h"
#include <stdlib.h>
#include <string.h>
#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <windows.h>
#include "CSSHandler.h" // verified class header (tools/adopt.py)
int FUN_00985740(const char *, const char *, size_t);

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
    if (FUN_00985740(text, "left", len < 4 ? len : 4) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
    }
    else if (FUN_00985740(text, "center", len < 6 ? len : 6) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
    }
    else if (FUN_00985740(text, "right", len < 5 ? len : 5) == 0)
    {
        for (UPInt i = 0; i < styles->size(); ++i)
            (*styles)[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
    }
    else if (FUN_00985740(text, "justify", len < 7 ? len : 7) == 0)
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
    if (FUN_00985740(text, "none", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(false);
    }
    else if (FUN_00985740(text, "underline", len < 9 ? len : 9) == 0)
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
template <>
void TextStyleParserHandler<char>::OnDeclaration(Token *property, Tokens *values, Styles *styles)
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
template <>
void TextStyleParserHandler<wchar_t>::OnDeclaration(Token *property, Tokens *values, Styles *styles)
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

unsigned __stdcall FUN_0090F0D0(const unsigned char *, unsigned, unsigned);
// Initializes a result and hashes the referenced data while holding a
// reference.

struct Fields
{
    void FUN_00985A80(float value);
};

struct Token
{
    int type;
    const char *text;
    int unk8;
};
struct TokenList
{
    Token *items;
    unsigned count;
};
struct FieldList
{
    Fields **items;
    unsigned count;
};

// Parses a numeric token and applies it to every field in the list.

struct RefCounted
{
    int unk0;
    int unk4;
    volatile LONG refCount;
};

struct Handle
{
    int unk0;
    RefCounted *obj;
    int unk8;
    Handle(const Handle &o) : unk0(o.unk0), obj(o.obj)
    {
        InterlockedExchangeAdd(&obj->refCount, 1);
        unk8 = o.unk8;
    }
    void FUN_009A9C50(const Handle &other);
};

void FUN_009A9B10(Handle a, Handle b);

// Calls FUN_009A9B10 with by-value (ref-counted) copies of this and other.

// Releases the reference-counted allocation and marks the object as invalid.

struct Obj
{
    void FUN_009A0E20(unsigned char);
};
struct List
{
    Obj **items;
    unsigned count;
};
struct Entry
{
    int type;
    char *text;
    unsigned length;
};
struct Entries
{
    Entry *items;
    unsigned count;
};
int FUN_00985740(const char *, const char *, int);
// Applies normal or bold styling to each object in the list.

struct RCNode
{
    int unk0, unk4;
    volatile LONG refCount;
};
struct RCPtr
{
    RCNode *p;
    void Assign(const RCPtr &);
};
struct Value
{
    unsigned unk0;
    int unk4;
    RCPtr unk8;
    unsigned unkC;
    int unk10;
    Value *FUN_009A9CE0(const Value *);
};
struct Data
{
    unsigned count, mask;
    Value entries[1];
};
struct Input
{
    int unk0;
    RCPtr unk4;
    unsigned unk8;
    int unkC;
};
struct Table
{
    Data *table;
    void FUN_009AB640(unsigned);
    void FUN_009AB8E0(const Input *, volatile unsigned);
};
// Inserts a value into a chained hash table.

struct GStrBuf
{
    int unk0;
    int unk4;
    LONG refCount;
};
struct GStrHolder
{
    GStrBuf *data;
    void Assign(const unsigned short *s, int len);
};

int **__fastcall FUN_0090F280(int **p);
int __cdecl FUN_0091F8A0(const unsigned short *s);

// Parses a style string with a TextStyleParserHandler; returns the parse
// result.

struct BufHolder
{
    void *p;
    BufHolder() : p(0)
    {
    }
    void FUN_009A9BA0(int n) throw();
};

struct StyleParseState
{
    int a, b, c, d, e, f;
    BufHolder buf;
    int g, h;
    bool i, j;
    int pad[2];
    StyleParseState() : a(0xb), b(0), c(0), d(0xb), e(0), f(0), g(0), h(0), i(false), j(false)
    {
    }
    bool FUN_009AB2F0(int p1, int p2, CSSHandler<wchar_t> *h, GTL::garray<GFxTextStyle *> *arr) throw();
};

struct Holder
{
    bool Run(int p1, int p2);
};

// From src/ThirdParty_Scaleform/0x009A90C0_FUN_009A90C0.cpp
// FUNCTION: 0x009A90C0
void *__fastcall FUN_009A90C0(void *self, void *, int value, unsigned *data)
{
    ((int *)self)[0] = value;
    ((unsigned *volatile *)self)[1] = data;
    InterlockedExchangeAdd((volatile LONG *)(data + 2), 1);
    unsigned size = data[0] & 0x7fffffff;
    ((unsigned *)self)[2] = FUN_0090F0D0((unsigned char *)(data + 3), size, 0x1505) + ((int *)self)[0];
    if (InterlockedExchangeAdd((volatile LONG *)(data + 2), -1) - 1 == 0)
        GMemory::Free(data);
    return self;
}

// From src/ThirdParty_Scaleform/0x009A9330_FUN_009A9330.cpp
// FUNCTION: 0x009A9330
void __stdcall FUN_009A9330(FieldList *fields, TokenList *tokens)
{
    Token *t = tokens->items;
    unsigned idx = 0;
    if (t[0].type == 2)
    {
        idx = 1;
        if (tokens->count < 2)
            return;
    }
    Token *tok = &t[idx];
    if (tok->type != 3)
        return;
    char *end = 0;
    const char *s = tok->text;
    float v = (float)strtod(s, &end);
    if (v != 0.0f)
    {
        for (unsigned i = 0; i < fields->count; i++)
            fields->items[i]->FUN_00985A80(v);
    }
}

// From src/ThirdParty_Scaleform/0x009A9C50_FUN_009A9C50.cpp
// FUNCTION: 0x009A9C50
void Handle::FUN_009A9C50(const Handle &other)
{
    FUN_009A9B10(*this, other);
}

// From src/ThirdParty_Scaleform/0x009A9CB0_FUN_009A9CB0.cpp
// FUNCTION: 0x009A9CB0
void __fastcall FUN_009A9CB0(int *p)
{
    int *allocation = (int *)p[2];
    if (InterlockedExchangeAdd((LONG *)&allocation[2], -1) - 1 == 0)
        GMemory::Free(allocation);
    *p = -2;
}

// From src/ThirdParty_Scaleform/0x009A9EF0_FUN_009A9EF0.cpp
// FUNCTION: 0x009A9EF0
void __stdcall FUN_009A9EF0(List *list, Entries *entries)
{
    unsigned index = 0;
    if (entries->items->type == 2)
    {
        index = 1;
        if (entries->count < 2)
            return;
    }
    Entry *entry = &entries->items[index];
    int type = entry->type;
    if (type != 0 && (type != 1 || entry->length <= 2))
        return;
    unsigned length = entry->length;
    char *text = entry->text;
    if (type == 1)
    {
        ++text;
        length -= 2;
    }
    unsigned n = length < 6 ? length : 6;
    if (FUN_00985740(text, "normal", n) == 0)
    {
        for (unsigned i = 0; i < list->count; ++i)
            list->items[i]->FUN_009A0E20(0);
    }
    else
    {
        if (length >= 4)
            length = 4;
        if (FUN_00985740(text, "bold", length) == 0)
            for (unsigned i = 0; i < list->count; ++i)
                list->items[i]->FUN_009A0E20(1);
    }
}

// From src/ThirdParty_Scaleform/0x009AB8E0_FUN_009AB8E0.cpp
// FUNCTION: 0x009AB8E0
void Table::FUN_009AB8E0(const Input *input, volatile unsigned hash)
{
    if (!table)
        FUN_009AB640(8);
    else if (table->count * 5 > (table->mask + 1) * 4)
        FUN_009AB640((table->mask + 1) * 2);
    Data *initial = table;
    unsigned index = hash;
    index &= initial->mask;
    ++initial->count;
    Data *data = table;
    Value *entry = &data->entries[index];
    if (entry->unk0 == 0xfffffffe)
    {
        entry->unk0 = 0xffffffff;
        entry->unk4 = input->unk0;
        entry->unk8.p = input->unk4.p;
        InterlockedExchangeAdd(&entry->unk8.p->refCount, 1);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        return;
    }
    unsigned next = index;
    do
    {
        next = (next + 1) & data->mask;
    } while (data->entries[next].unk0 != 0xfffffffe);
    unsigned home = entry->unkC & data->mask;
    Value *dest = &data->entries[next];
    if (home == index)
    {
        if (dest)
            dest->FUN_009A9CE0(entry);
        entry->unk4 = input->unk0;
        entry->unk8.Assign(input->unk4);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        (volatile unsigned &)entry->unk0 = next;
    }
    else
    {
        Value *prev = &data->entries[entry->unkC & data->mask];
        while (prev->unk0 != index)
            prev = &data->entries[prev->unk0];
        if (dest)
            dest->FUN_009A9CE0(entry);
        prev->unk0 = next;
        entry->unk4 = input->unk0;
        entry->unk8.Assign(input->unk4);
        entry->unkC = input->unk8;
        entry->unk10 = input->unkC;
        (volatile unsigned &)entry->unk0 = 0xffffffff;
    }
}

namespace
{
struct GFxTextStyleManager
{
    int FUN_009ABC60(int a, GStrHolder *h);
    int GetStyle(int a, const unsigned short *s, int len);
};

// Builds a temporary refcounted string from (s, len) (len -1 = measure) and
// forwards it to FUN_009ABC60.
// From src/ThirdParty_Scaleform/0x009ABD60_FUN_009ABD60.cpp
// FUNCTION: 0x009ABD60
int GFxTextStyleManager::GetStyle(int a, const unsigned short *s, int len)
{
    if (len == -1)
        len = FUN_0091F8A0(s);
    GStrHolder h;
    FUN_0090F280((int **)&h);
    h.Assign(s, len);
    int r = FUN_009ABC60(a, &h);
    GStrBuf *d = h.data;
    if (InterlockedExchangeAdd(&d->refCount, -1) - 1 == 0)
        GMemory::Free(d);
    return r;
}
} // namespace

// From src/ThirdParty_Scaleform/0x009ABFA0_FUN_009ABFA0.cpp
// FUNCTION: 0x009ABFA0
bool Holder::Run(int p1, int p2)
{
    StyleParseState st;
    bool r;
    {
        GTL::garray<GFxTextStyle *> arr;
        TextStyleParserHandler<wchar_t> h(reinterpret_cast< ::GFxTextStyleManager *>(this));
        r = st.FUN_009AB2F0(p1, p2, &h, &arr);
    }
    st.buf.FUN_009A9BA0(0);
    if (st.buf.p)
        GMemory::Free(st.buf.p);
    return r;
}
