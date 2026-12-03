// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GFxString.h"
#include "gfx/Text/GFxStyleSheet.h"
#include <stdlib.h>

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

struct GFxCssFontToken
{
    int Type;
    const char *Text;
    UPInt Length;
};

struct GFxCssFontTokenList
{
    GFxCssFontToken *Data;
    UPInt Count;

    __forceinline const GFxCssFontToken &operator[](UPInt index) const
    {
        return Data[index];
    }
};

struct GFxCssFormatList
{
    GFxTextFormat **Data;
    UPInt Count;
};

struct GFxCssWideToken
{
    UInt Type;
    const wchar_t *Text;
    int Length;
};

struct GFxCssWideTokenList
{
    GFxCssWideToken *Data;
    UPInt Size;
};

struct GFxCssToken
{
    int Type, Start, Length;
};

struct GFxCssLexer
{
    int Start, End, Type, a, b, Line, Col, c, d;
};

void FUN_009A8AC0();
static __forceinline GFxCssToken ReadCssToken(GFxCssLexer &lex)
{
    return ((GFxCssToken(__thiscall *)(GFxCssLexer *))FUN_009A8AC0)(&lex);
}

struct GFxCssHandler
{
    virtual void f0();
    virtual void f1(void *, int);
    virtual void f2(int);
    virtual void f3(GFxCssToken *, GArrayDataBase<GFxCssToken> *, int);
};

struct GFxCssParser
{
    GFxCssToken First, Second;
    GArrayDataBase<GFxCssToken> Tokens;
    char Flag24, Flag25;
    int Line, Col;
    char Parse(int, int, GFxCssHandler *, int);
};

// Builds a comma-separated font family list and applies it to each text format.
// From src/ThirdParty_Scaleform/0x009A9220_FUN_009A9220.cpp
// FUNCTION: 0x009A9220
void __stdcall FUN_009A9220(GFxCssFormatList *objects, GFxCssFontTokenList *entries)
{
    UPInt count = entries->Count;
    UPInt i = 0;
    GFxString families;

    while (i < count)
    {
        if (families.GetSize() > 0)
            families.AppendChar(',');

        if ((*entries)[i].Type == 2)
        {
            ++i;
            if (count < i + 1)
                return;
        }

        int type = (*entries)[i].Type;
        if (type != 0 && (type != 1 || (*entries)[i].Length <= 2))
            return;

        const char *text = (*entries)[i].Text;
        UPInt length = (*entries)[i].Length;
        if (type == 1)
        {
            ++text;
            length -= 2;
        }
        families.AppendString(text, (SPInt)length);

        while (i < count && (*entries)[i++].Type != 5)
        {
        }
    }

    for (UPInt j = 0; j < objects->Count; ++j)
    {
        GFxTextFormat **data = objects->Data;
        const char *text = families.ToCStr();
        _WriteBarrier();
        data[j]->SetFontList(text, GFC_MAX_UPINT);
    }
}

// Parses a numeric string and applies its nonzero value to each text format.
// From src/ThirdParty_Scaleform/0x009A97F0_FUN_009A97F0.cpp
// FUNCTION: 0x009A97F0
void __stdcall FUN_009A97F0(GFxCssFormatList *fields, GFxCssWideTokenList *values)
{
    UPInt i = 0;
    UPInt index = 0;
    if (values->Data[0].Type == 2)
    {
        index = 1;
        if (values->Size < 2)
            return;
    }
    if (values->Data[index].Type == 3)
    {
        wchar_t *end = 0;
        const wchar_t *text = values->Data[index].Text;
        Float value = (Float)wcstod(text, &end);
        if (value != 0.0f)
        {
            for (i = 0; i < fields->Count; ++i)
                fields->Data[i]->SetFontSize(value);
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
char GFxCssParser::Parse(int start, int size, GFxCssHandler *handler, int arg)
{
    GFxCssLexer lex;
    lex.Start = start;
    lex.End = start + size;
    lex.Type = 11;
    lex.a = 0;
    lex.b = 0;
    lex.Line = 1;
    lex.Col = 1;
    lex.c = 0;
    lex.d = 0;
    bool pending = false;
    int state;
    GFxCssToken t;
reset:
    state = 0;
    while (state != 4)
    {
        t = ReadCssToken(lex);
        if (t.Type == 10)
            state = 3;
        switch (state)
        {
        case 0:
            switch (t.Type)
            {
            case 0:
                if (!Flag24)
                {
                    First = t;
                    t = ReadCssToken(lex);
                    if (t.Type == 9)
                    {
                        First.Length += t.Length;
                        Flag24 = 1;
                        break;
                    }
                    pending = true;
                }
                else
                    First.Length += t.Length;
                handler->f1(this, arg);
                if (!pending)
                    t = ReadCssToken(lex);
                else
                    pending = false;
                if (t.Type == 2)
                    t = ReadCssToken(lex);
                switch (t.Type)
                {
                case 5:
                    Flag24 = 0;
                    goto reset;
                case 6:
                    state = 1;
                    Flag24 = 0;
                    break;
                default:
                    state = 4;
                    break;
                }
                break;
            case 2:
                if (Flag24)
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
                Second = t;
                t = ReadCssToken(lex);
                if (t.Type == 2)
                    t = ReadCssToken(lex);
                state = t.Type == 9 ? 2 : 4;
                break;
            case 2:
                break;
            case 7:
                handler->f2(arg);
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
                handler->f3(&Second, &Tokens, arg);
                handler->f2(arg);
                Flag25 = 0;
                state = 0;
                break;
            case 8:
                handler->f3(&Second, &Tokens, arg);
                Flag25 = 0;
                state = 1;
                break;
            default:
                if (!Flag25)
                {
                    Tokens.Resize(0);
                    Flag25 = 1;
                    if (t.Type == 2)
                        t = ReadCssToken(lex);
                    Line = lex.Line;
                    Col = lex.Col;
                }
                Tokens.PushBack(t);
                break;
            }
            break;
        default:
            goto done;
        }
    }
done:
    return state == 3;
}
