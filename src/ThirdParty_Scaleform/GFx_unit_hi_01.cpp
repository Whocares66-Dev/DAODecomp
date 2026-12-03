// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFxArray.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxPathDataStorage.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "gfx/Text/GFxSGMLParser.h"
#include "CSSHandler.h"

// FUNCTION: 0x0099DC90
bool GASObject::Watch(GASStringContext *psc, const GASString &prop, const GASFunctionRef &callback,
                      const GASValue &userData)
{
    Watchpoint wp;
    wp.Callback = callback;
    wp.UserData = userData;
    if (!pWatchpoints)
        pWatchpoints = new WatchpointHash();
    pWatchpoints->set_CaseCheck(prop, wp, psc->IsCaseSensitive());
    return true;
}

// FUNCTION: 0x009AA5C0
template <>
void TextStyleParserHandler<wchar_t>::FUN_009AA5C0(GTL::garray<GFxTextStyle *> &styles,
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
    if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "true", len < 4 ? len : 4) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetKerning(true);
    }
    else if (GFxSGMLCharIter<wchar_t>::StrCompare(text, "false", len < 5 ? len : 5) == 0)
    {
        for (UPInt j = 0; j < styles.size(); ++j)
            styles[j]->TextFormat.SetKerning(false);
    }
}

enum TokenKind
{
    Identifier = 0,
    Whitespace = 2,
    Comma = 5,
    OpenBrace,
    CloseBrace,
    Semicolon,
    Colon,
    EndOfInput,
    NoToken
};

typedef GFxCSSValue<wchar_t> Token;

struct Lexer
{
    const wchar_t *begin;
    const wchar_t *end;
    Token current;
    unsigned line, column;
    unsigned prevLine, prevColumn;

    Token FUN_009A8DB0();
    __forceinline void ReadNextToken(Token &out)
    {
        out = FUN_009A8DB0();
    }
};

typedef GTL::garray<GFxTextStyle *> Formats;

struct StyleParseState
{
    Token selector, property;
    GTL::garray<Token> values;
    bool partialSelector, readingValue;
    unsigned line, column;

    bool Parse(const wchar_t *text, UPInt length, CSSHandler<wchar_t> *handler, Formats *formats);
};

// FUNCTION: 0x009AB2F0
bool StyleParseState::Parse(const wchar_t *text, UPInt length, CSSHandler<wchar_t> *handler, Formats *formats)
{
    Lexer lexer;
    lexer.begin = text;
    lexer.end = text + length;
    lexer.current.Type = NoToken;
    lexer.current.pData = 0;
    lexer.current.Length = 0;
    lexer.line = 1;
    lexer.column = 1;
    lexer.prevLine = 0;
    lexer.prevColumn = 0;

    bool haveLookahead = false;
    enum ParseMode
    {
        ReadSelector,
        ReadProperty,
        ReadValue,
        Finished,
        Failed
    };
    ParseMode state;
    Token token;
nextSelector:
    state = ReadSelector;
    while (state != Failed)
    {
        lexer.ReadNextToken(token);
        if (token.Type == EndOfInput)
            state = Finished;

        switch (state)
        {
        case ReadSelector:
            switch (token.Type)
            {
            case Identifier:
                if (!partialSelector)
                {
                    selector = token;
                    lexer.ReadNextToken(token);
                    if (token.Type == Colon)
                    {
                        selector.Length += token.Length;
                        partialSelector = true;
                        break;
                    }
                    haveLookahead = true;
                }
                else
                {
                    selector.Length += token.Length;
                }
                handler->OnSelector(&selector, formats);
                if (!haveLookahead)
                    lexer.ReadNextToken(token);
                else
                    haveLookahead = false;
                if (token.Type == Whitespace)
                    lexer.ReadNextToken(token);

                switch (token.Type)
                {
                case Comma:
                    partialSelector = false;
                    goto nextSelector;
                case OpenBrace:
                    state = ReadProperty;
                    partialSelector = false;
                    break;
                default:
                    state = Failed;
                    break;
                }
                break;
            case Whitespace:
                if (partialSelector)
                    state = Failed;
                break;
            default:
                state = Failed;
                break;
            }
            break;

        case ReadProperty:
            switch (token.Type)
            {
            case Identifier:
                property = token;
                lexer.ReadNextToken(token);
                if (token.Type == Whitespace)
                    lexer.ReadNextToken(token);
                state = token.Type == Colon ? ReadValue : Failed;
                break;
            case Whitespace:
                break;
            case CloseBrace:
                handler->OnEndRule(formats);
                state = ReadSelector;
                break;
            default:
                state = Failed;
                break;
            }
            break;

        case ReadValue:
            switch (token.Type)
            {
            case CloseBrace:
                handler->OnDeclaration(&property, &values, formats);
                handler->OnEndRule(formats);
                readingValue = false;
                state = ReadSelector;
                break;
            case Semicolon:
                handler->OnDeclaration(&property, &values, formats);
                readingValue = false;
                state = ReadProperty;
                break;
            default:
                if (!readingValue)
                {
                    values.resize(0);
                    readingValue = true;
                    if (token.Type == Whitespace)
                        lexer.ReadNextToken(token);
                    line = lexer.line;
                    column = lexer.column;
                }
                values.push_back(token);
                break;
            }
            break;

        default:
            goto done;
        }
    }
done:
    if (state == Finished)
        return true;
    return false;
}

// FUNCTION: 0x009B5F30
const char *GASArrayObject::JoinToString(GASEnvironment *pEnv, const char *pDelimiter) const
{
    StringValue = "";
    GASValue undefinedVal;
    for (UPInt i = 0; i < Elements.size(); ++i)
    {
        if (i)
            StringValue += pDelimiter;
        if (Elements[i])
        {
            GASString s = Elements[i]->ToString(pEnv);
            StringValue += s.ToCStr();
        }
        else
        {
            GASString s = undefinedVal.ToString(pEnv);
            StringValue += s.ToCStr();
        }
    }
    return StringValue.ToCStr();
}

// FUNCTION: 0x009D5DC0
bool GCompoundShape::PointInShape(GCoordType x, GCoordType y, bool nonZero) const
{
    int styleCount = 0;
    for (unsigned i = 0; i < Paths.size(); ++i)
    {
        const SPath &path = Paths[i];
        int lStyle = path.GetLeftStyle();
        int rStyle = path.GetRightStyle();
        if (lStyle != rStyle && path.GetNumVertices() > 1)
        {
            for (unsigned j = 1; j < path.GetNumVertices(); ++j)
            {
                GPointType p1 = path.GetVertex(j - 1);
                GPointType p2 = path.GetVertex(j);
                if (p1.y != p2.y)
                {
                    int dir = 1;
                    if (p2.y < p1.y)
                    {
                        p1 = path.GetVertex(j);
                        p2 = path.GetVertex(j - 1);
                        dir = -1;
                    }
                    if (y >= p1.y && y < p2.y)
                    {
                        double cross = x;
                        cross -= p2.x;
                        cross *= p2.y - p1.y;
                        cross -= (p2.x - p1.x) * (y - p2.y);
                        if ((float)cross > 0.0f)
                        {
                            if (nonZero)
                            {
                                if (lStyle >= 0)
                                    styleCount += (lStyle + 1) * dir;
                                if (rStyle >= 0)
                                    styleCount -= (rStyle + 1) * dir;
                            }
                            else
                            {
                                if (lStyle >= 0)
                                    styleCount ^= 1;
                                if (rStyle >= 0)
                                    styleCount ^= 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return styleCount != 0;
}

typedef GFxPathDataEncoder<GPodBVector<UByte, 12> > FontPathEncoder;

// FUNCTION: 0x009D91E0
template <> UInt FontPathEncoder::WriteQuad(SInt cx, SInt cy, SInt ax, SInt ay)
{
    SInt minV = cx, maxV = cx;
    if (cy < minV)
        minV = cy;
    if (cy > maxV)
        maxV = cy;
    if (ax < minV)
        minV = ax;
    if (ax > maxV)
        maxV = ax;
    if (ay < minV)
        minV = ay;
    if (ay > maxV)
        maxV = ay;

    if (minV >= -16 && maxV <= 15)
    {
        Data->add(UByte(8 | (cx << 4)));
        Data->add(UByte(((((cx >> 4) & 1) | (cy << 1)) & 63) | (ax << 6)));
        Data->add(UByte(((ax >> 2) & 7) | (ay << 3)));
        return 3;
    }
    if (minV >= -64 && maxV <= 63)
    {
        Data->add(UByte(9 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 7) | (cy << 3)));
        Data->add(UByte(((cy >> 5) & 3) | (ax << 2)));
        Data->add(UByte(((ax >> 6) & 1) | (ay << 1)));
        return 4;
    }
    if (minV >= -256 && maxV <= 255)
    {
        Data->add(UByte(10 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 31) | (cy << 5)));
        Data->add(UByte(((cy >> 3) & 63) | (ax << 6)));
        Data->add(UByte(((ax >> 2) & 127) | (ay << 7)));
        Data->add(UByte(ay >> 1));
        return 5;
    }
    if (minV >= -1024 && maxV <= 1023)
    {
        Data->add(UByte(11 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 127) | (cy << 7)));
        Data->add(UByte(cy >> 1));
        Data->add(UByte(((cy >> 9) & 3) | (ax << 2)));
        Data->add(UByte(((ax >> 6) & 31) | (ay << 5)));
        Data->add(UByte(ay >> 3));
        return 6;
    }
    if (minV >= -4096 && maxV <= 4095)
    {
        Data->add(UByte(12 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 1) | (cy << 1)));
        Data->add(UByte(((cy >> 7) & 63) | (ax << 6)));
        Data->add(UByte(ax >> 2));
        Data->add(UByte(((ax >> 10) & 7) | (ay << 3)));
        Data->add(UByte(ay >> 5));
        return 7;
    }
    if (minV >= -16384 && maxV <= 16383)
    {
        Data->add(UByte(13 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 7) | (cy << 3)));
        Data->add(UByte(cy >> 5));
        Data->add(UByte(((cy >> 13) & 3) | (ax << 2)));
        Data->add(UByte(ax >> 6));
        Data->add(UByte(((ax >> 14) & 1) | (ay << 1)));
        Data->add(UByte(ay >> 7));
        return 8;
    }
    if (minV >= -65536 && maxV <= 65535)
    {
        Data->add(UByte(14 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 31) | (cy << 5)));
        Data->add(UByte(cy >> 3));
        Data->add(UByte(((cy >> 11) & 63) | (ax << 6)));
        Data->add(UByte(ax >> 2));
        Data->add(UByte(((ax >> 10) & 127) | (ay << 7)));
        Data->add(UByte(ay >> 1));
        Data->add(UByte(ay >> 9));
        return 9;
    }
    Data->add(UByte(15 | (cx << 4)));
    Data->add(UByte(cx >> 4));
    Data->add(UByte(((cx >> 12) & 127) | (cy << 7)));
    Data->add(UByte(cy >> 1));
    Data->add(UByte(cy >> 9));
    Data->add(UByte(((cy >> 17) & 3) | (ax << 2)));
    Data->add(UByte(ax >> 6));
    Data->add(UByte(((ax >> 14) & 31) | (ay << 5)));
    Data->add(UByte(ay >> 3));
    Data->add(UByte(ay >> 11));
    return 10;
}
