#pragma once

#include "gfx/GTLTypes.h"
#include "gfx/Text/GFxCSSValue.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "gfx/Text/GFxSGMLParser.h"
#include "gfx/GFxString.h"

class GFxTextStyle;
class GFxTextStyleManager;

template <class Char> class CSSHandler
{
  public:
    virtual ~CSSHandler()
    {
    }
    // Callback signatures and slot order from the matched wide CSS parser.
    virtual void OnSelector(GFxCSSValue<Char> *selector, GTL::garray<GFxTextStyle *> *styles) = 0;
    virtual void OnEndRule(GTL::garray<GFxTextStyle *> *styles) = 0;
    virtual void OnDeclaration(GFxCSSValue<Char> *property, GTL::garray<GFxCSSValue<Char> > *values,
                               GTL::garray<GFxTextStyle *> *styles) = 0;

};

// The text style manager's CSS handlers (RTTI .?AV?$TextStyleParserHandler@D@@ and
// @_W@@, vftables 0x00B507E0 / 0x00B507F4): CSSHandler<Char> at +0, then this
// non-polymorphic base at +4.
class GFxTextStyleParserHandlerBase
{
  public:
    GFxTextStyleManager *pManager;
};

template <class Char> class TextStyleParserHandler : public CSSHandler<Char>, public GFxTextStyleParserHandlerBase
{
  public:
    typedef GFxCSSValue<Char> Token;
    typedef GTL::garray<GFxTextStyle *> Styles;
    typedef GTL::garray<GFxCSSValue<Char> > Tokens;

    TextStyleParserHandler(::GFxTextStyleManager *pmanager)
    {
        pManager = pmanager;
    }
    // The scalar deleting destructor folds with CSSHandler<Char>'s (0x009A9170 / 0x009A8AA0).
    virtual ~TextStyleParserHandler()
    {
    }
    virtual void OnSelector(Token *selector, Styles *styles);                    // 0x009AC070 / 0x009AC1B0
    virtual void OnEndRule(Styles *styles);                                      // 0x009AB890
    virtual void OnDeclaration(Token *property, Tokens *values, Styles *styles); // 0x009AA9E0 / 0x009AAC10

    // The per-property parsers OnDeclaration dispatches to, in the order it tests the property names.
    void ParseColor(Styles &styles, const Tokens &tokens);
    void ParseDisplay(Styles &styles, const Tokens &tokens);
    void ParseFontFamily(Styles &styles, const Tokens &tokens);
    void ParseFontSize(Styles &styles, const Tokens &tokens);
    void ParseFontStyle(Styles &styles, const Tokens &tokens);
    void ParseFontWeight(Styles &styles, const Tokens &tokens);
    void ParseKerning(Styles &styles, const Tokens &tokens);
    void ParseLetterSpacing(Styles &styles, const Tokens &tokens);
    void ParseMarginLeft(Styles &styles, const Tokens &tokens);
    void ParseMarginRight(Styles &styles, const Tokens &tokens);
    void ParseTextAlign(Styles &styles, const Tokens &tokens);
    void ParseTextDecoration(Styles &styles, const Tokens &tokens);
    void ParseTextIndent(Styles &styles, const Tokens &tokens);
};

template <class Char>
bool GFxCSSParser<Char>::Parse(const Char *text, UPInt length, CSSHandler<Char> *handler,
                               GTL::garray<GFxTextStyle *> *formats)
{
    GFxCSSLexer<Char> lex;
    lex.begin = text;
    lex.end = text + length;
    lex.current.Type = 11;
    lex.current.pData = 0;
    lex.current.Length = 0;
    lex.line = 1;
    lex.column = 1;
    lex.prevLine = 0;
    lex.prevColumn = 0;
    bool pending = false;
    int state;
    GFxCSSValue<Char> t;
reset:
    state = 0;
    while (state != 4)
    {
        t = lex.GetNextToken();
        if (t.Type == 10)
            state = 3;
        switch (state)
        {
        case 0:
            switch (t.Type)
            {
            case 0:
                if (!partialSelector)
                {
                    selector = t;
                    t = lex.GetNextToken();
                    if (t.Type == 9)
                    {
                        selector.Length += t.Length;
                        partialSelector = true;
                        break;
                    }
                    pending = true;
                }
                else
                    selector.Length += t.Length;
                handler->OnSelector(&selector, formats);
                if (!pending)
                    t = lex.GetNextToken();
                else
                    pending = false;
                if (t.Type == 2)
                    t = lex.GetNextToken();
                switch (t.Type)
                {
                case 5:
                    partialSelector = false;
                    goto reset;
                case 6:
                    state = 1;
                    partialSelector = false;
                    break;
                default:
                    state = 4;
                    break;
                }
                break;
            case 2:
                if (partialSelector)
                    state = 4;
                break;
            default:
                state = 4;
                break;
            }
            break;
        case 1:
            switch (t.Type)
            {
            case 0:
                property = t;
                t = lex.GetNextToken();
                if (t.Type == 2)
                    t = lex.GetNextToken();
                state = t.Type == 9 ? 2 : 4;
                break;
            case 2:
                break;
            case 7:
                handler->OnEndRule(formats);
                state = 0;
                break;
            default:
                state = 4;
                break;
            }
            break;
        case 2:
            switch (t.Type)
            {
            case 7:
                handler->OnDeclaration(&property, &values, formats);
                handler->OnEndRule(formats);
                readingValue = false;
                state = 0;
                break;
            case 8:
                handler->OnDeclaration(&property, &values, formats);
                readingValue = false;
                state = 1;
                break;
            default:
                if (!readingValue)
                {
                    values.resize(0);
                    readingValue = true;
                    if (t.Type == 2)
                        t = lex.GetNextToken();
                    line = lex.line;
                    column = lex.column;
                }
                values.push_back(t);
                break;
            }
            break;
        default:
            goto done;
        }
    }
done:
    if (state == 3)
        return true;
    return false;
}

template <class Char> void TextStyleParserHandler<Char>::ParseColor(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 4 || t.Length != 7)
        return;
    Char *end = 0;
    const Char *text = t.pData + 1;
    UInt32 color = GFxCSSToLong(text, (Char **)&end, 16);
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->TextFormat.SetColor32(color);
}

template <class Char> void TextStyleParserHandler<Char>::ParseDisplay(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const Char *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    GFxTextParagraphFormat::DisplayType display = GFxTextParagraphFormat::Display_Inline;
    if (GFxSGMLParser<Char>::StrCompare(text, "inline", len < 6 ? len : 6) == 0)
        display = GFxTextParagraphFormat::Display_Inline;
    else if (GFxSGMLParser<Char>::StrCompare(text, "block", len < 5 ? len : 5) == 0)
        display = GFxTextParagraphFormat::Display_Block;
    else if (GFxSGMLParser<Char>::StrCompare(text, "none", len < 4 ? len : 4) == 0)
        display = GFxTextParagraphFormat::Display_None;
    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->ParagraphFormat.SetDisplay(display);
}

template <class Char> void TextStyleParserHandler<Char>::ParseFontFamily(Styles &styles, const Tokens &tokens)
{
    UPInt count = tokens.size();
    UPInt i = 0;
    GFxString families;

    while (i < count)
    {
        if (families.GetSize() > 0)
            families.AppendChar(',');

        if (tokens[i].Type == 2)
        {
            ++i;
            if (count < i + 1)
                return;
        }

        int type = tokens[i].Type;
        if (type != 0 && (type != 1 || tokens[i].Length <= 2))
            return;

        const Char *text = tokens[i].pData;
        UPInt length = tokens[i].Length;
        if (type == 1)
        {
            ++text;
            length -= 2;
        }
        families.AppendString(text, (SPInt)length);

        while (i < count && tokens[i++].Type != 5)
        {
        }
    }

    for (UPInt j = 0; j < styles.size(); ++j)
    {
        styles[j]->TextFormat.SetFontList(families.ToCStr());
    }
}

template <class Char> void TextStyleParserHandler<Char>::ParseFontSize(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 3)
        return;
    Char *end = 0;
    const Char *text = t.pData;
    Float value = (Float)GFxCSSToDouble(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetFontSize(value);
}

template <class Char> void TextStyleParserHandler<Char>::ParseFontStyle(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const Char *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<Char>::StrCompare(text, "normal", len < 6 ? len : 6) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetItalic(false);
    }
    else if (GFxSGMLParser<Char>::StrCompare(text, "italic", len < 6 ? len : 6) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetItalic(true);
    }
}

template <class Char> void TextStyleParserHandler<Char>::ParseFontWeight(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    UPInt len = t.Length;
    const Char *text = t.pData;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    UPInt n = len < 6 ? len : 6;
    if (GFxSGMLParser<Char>::StrCompare(text, "normal", n) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetBold(false);
    }
    else
    {
        if (len >= 4)
            len = 4;
        if (GFxSGMLParser<Char>::StrCompare(text, "bold", len) == 0)
            for (UPInt j = 0; j < styles.size(); ++j)
                styles[j]->TextFormat.SetBold(true);
    }
}

template <class Char> void TextStyleParserHandler<Char>::ParseKerning(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    const Char *text = t.pData;
    UPInt len = t.Length;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<Char>::StrCompare(text, "true", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetKerning(true);
    }
    else if (GFxSGMLParser<Char>::StrCompare(text, "false", len < 5 ? len : 5) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetKerning(false);
    }
}

template <class Char> void TextStyleParserHandler<Char>::ParseLetterSpacing(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 3)
        return;
    Char *end = 0;
    const Char *text = t.pData;
    Float value = (Float)GFxCSSToDouble(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetLetterSpacing(value);
}

template <class Char> void TextStyleParserHandler<Char>::ParseMarginLeft(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 3)
        return;
    Char *end = 0;
    const Char *text = t.pData;
    Float value = (Float)GFxCSSToDouble(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetLeftMargin((UInt)value);
}

template <class Char> void TextStyleParserHandler<Char>::ParseMarginRight(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 3)
        return;
    Char *end = 0;
    const Char *text = t.pData;
    Float value = (Float)GFxCSSToDouble(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetRightMargin((UInt)value);
}

template <class Char> void TextStyleParserHandler<Char>::ParseTextAlign(Styles &styles, const Tokens &tokens)
{
    UPInt idx = 0;
    if (tokens[0].Type == 2)
    {
        idx = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &val = tokens[idx];
    if (val.Type != 0 && (val.Type != 1 || val.Length <= 2))
        return;
    UPInt len = val.Length;
    const Char *text = val.pData;
    if (val.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<Char>::StrCompare(text, "left", len < 4 ? len : 4) == 0)
    {
        for (UPInt i = 0; i < styles.size(); ++i)
            styles[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Left);
    }
    else if (GFxSGMLParser<Char>::StrCompare(text, "center", len < 6 ? len : 6) == 0)
    {
        for (UPInt i = 0; i < styles.size(); ++i)
            styles[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Center);
    }
    else if (GFxSGMLParser<Char>::StrCompare(text, "right", len < 5 ? len : 5) == 0)
    {
        for (UPInt i = 0; i < styles.size(); ++i)
            styles[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Right);
    }
    else if (GFxSGMLParser<Char>::StrCompare(text, "justify", len < 7 ? len : 7) == 0)
    {
        for (UPInt i = 0; i < styles.size(); ++i)
            styles[i]->ParagraphFormat.SetAlignment(GFxTextParagraphFormat::Align_Justify);
    }
}

template <class Char> void TextStyleParserHandler<Char>::ParseTextDecoration(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 0 && (t.Type != 1 || t.Length <= 2))
        return;
    UPInt len = t.Length;
    const Char *text = t.pData;
    if (t.Type == 1)
    {
        ++text;
        len -= 2;
    }
    if (GFxSGMLParser<Char>::StrCompare(text, "none", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(false);
    }
    else if (GFxSGMLParser<Char>::StrCompare(text, "underline", len < 9 ? len : 9) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetUnderline(true);
    }
}

template <class Char> void TextStyleParserHandler<Char>::ParseTextIndent(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    if (tokens[0].Type == 2)
    {
        i = 1;
        if (tokens.size() < 2)
            return;
    }
    const GFxCSSValue<Char> &t = tokens[i];
    if (t.Type != 3)
        return;
    Char *end = 0;
    const Char *text = t.pData;
    Float value = (Float)GFxCSSToDouble(text, &end);
    if (value != 0.0f)
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->ParagraphFormat.SetIndent((SInt)value);
}

template <class Char> void TextStyleParserHandler<Char>::OnDeclaration(Token *property, Tokens *values, Styles *styles)
{
    GFxString name;
    name.AppendString(property->pData, property->Length);
    if (values->size() < 1)
        return;
    if (name == "color")
        ParseColor(*styles, *values);
    else if (name == "display")
        ParseDisplay(*styles, *values);
    else if (name == "font-family")
        ParseFontFamily(*styles, *values);
    else if (name == "font-size")
        ParseFontSize(*styles, *values);
    else if (name == "font-style")
        ParseFontStyle(*styles, *values);
    else if (name == "font-weight")
        ParseFontWeight(*styles, *values);
    else if (name == "kerning")
        ParseKerning(*styles, *values);
    else if (name == "letter-spacing")
        ParseLetterSpacing(*styles, *values);
    else if (name == "margin-left")
        ParseMarginLeft(*styles, *values);
    else if (name == "margin-right")
        ParseMarginRight(*styles, *values);
    else if (name == "text-align")
        ParseTextAlign(*styles, *values);
    else if (name == "text-decoration")
        ParseTextDecoration(*styles, *values);
    else if (name == "text-indent")
        ParseTextIndent(*styles, *values);
}

template <class Char> void TextStyleParserHandler<Char>::OnSelector(Token *selector, Styles *styles)
{
    GFxString name;
    GFxTextStyleKey::KeyType type = GFxTextStyleKey::CSS_Tag;
    if (selector->Length > 0 && selector->pData[0] == '.')
    {
        type = GFxTextStyleKey::CSS_Class;
        name.AppendString(selector->pData + 1, selector->Length - 1);
    }
    else
        name.AppendString(selector->pData, selector->Length);
    GFxTextStyleKey key(type, name);
    GFxTextStyle **ppstyle = pManager->Styles.get(key);
    GFxTextStyle *style = ppstyle ? *ppstyle : 0;
    if (!style)
    {
        style = new GFxTextStyle;
        GFxTextStyle *p = style;
        pManager->Styles.add(key, p);
    }
    else
        style->Reset();
    styles->push_back(style);
}

template <class Char> void TextStyleParserHandler<Char>::OnEndRule(Styles *styles)
{
    styles->clear();
}

template <typename Char> bool GFxTextStyleManager::ParseCSSImpl(const Char *buffer, UPInt len)
{
    GFxCSSParser<Char> p;
    GTL::garray<GFxTextStyle *> arr;
    TextStyleParserHandler<Char> handler(this);
    return p.Parse(buffer, len, &handler, &arr);
}

