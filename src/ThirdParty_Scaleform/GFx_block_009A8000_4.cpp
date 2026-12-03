// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GFxString.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "CSSHandler.h"
#include <stdlib.h>

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

template <> void GTL::garray<GFxCSSValue<char> >::resize_impl(UPInt new_size);

// Builds a comma-separated font family list and applies it to each text format.
// From src/ThirdParty_Scaleform/0x009A9220_FUN_009A9220.cpp
// FUNCTION: 0x009A9220
template <> void TextStyleParserHandler<char>::FUN_009A9220(Styles &styles, const Tokens &tokens)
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

        const char *text = tokens[i].pData;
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
        const char *text = families.ToCStr();
        _WriteBarrier();
        styles[j]->TextFormat.SetFontList(text, GFC_MAX_UPINT);
    }
}

// Parses a numeric string and applies its nonzero value to each text format.
// From src/ThirdParty_Scaleform/0x009A97F0_FUN_009A97F0.cpp
// FUNCTION: 0x009A97F0
template <> void TextStyleParserHandler<wchar_t>::FUN_009A97F0(Styles &styles, const Tokens &tokens)
{
    UPInt i = 0;
    UPInt index = 0;
    if (tokens[0].Type == 2)
    {
        index = 1;
        if (tokens.size() < 2)
            return;
    }
    if (tokens[index].Type == 3)
    {
        wchar_t *end = 0;
        const wchar_t *text = tokens[index].pData;
        Float value = (Float)wcstod(text, &end);
        if (value != 0.0f)
        {
            for (i = 0; i < styles.size(); ++i)
                styles[i]->TextFormat.SetFontSize(value);
        }
    }
}

// Constructs text and paragraph formatting objects inside GFxTextStyle.
// From src/ThirdParty_Scaleform/0x009AAF10_FUN_009AAF10.cpp
// FUNCTION: 0x009AAF10 GFxTextStyle::GFxTextStyle
GFxTextStyle *EmitGFxTextStyleCtor(void *mem)
{
    return ::new (mem) GFxTextStyle();
}

// Parses CSS tokens and reports them to a handler.
// From src/ThirdParty_Scaleform/0x009AAFA0_FUN_009AAFA0.cpp
// FUNCTION: 0x009AAFA0
template <>
bool GFxCSSParser<char>::Parse(const char *text, UPInt length, CSSHandler<char> *handler,
                               GTL::garray<GFxTextStyle *> *formats)
{
    GFxCSSLexer<char> lex;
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
    GFxCSSValue<char> t;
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
