#ifndef INC_GFXCSSVALUE_H
#define INC_GFXCSSVALUE_H

#include "gfx/GTypes.h"
#include "gfx/GTLTypes.h"
#include <ctype.h>
#include <stdlib.h>
#include <wchar.h>

// Character classes and number parsing for the narrow and wide CSS encodings.
GINLINE bool GFxCSSIsSpace(char c) { return isspace(c) != 0; }
GINLINE bool GFxCSSIsSpace(wchar_t c) { return iswspace(c) != 0; }
GINLINE bool GFxCSSIsAlpha(char c) { return isalpha(c) != 0; }
GINLINE bool GFxCSSIsAlpha(wchar_t c) { return iswalpha(c) != 0; }
GINLINE bool GFxCSSIsAlnum(char c) { return isalnum(c) != 0; }
GINLINE bool GFxCSSIsAlnum(wchar_t c) { return iswalnum(c) != 0; }
GINLINE bool GFxCSSIsDigit(char c) { return isdigit(c) != 0; }
GINLINE bool GFxCSSIsDigit(wchar_t c) { return iswdigit(c) != 0; }
GINLINE bool GFxCSSIsXDigit(char c) { return isxdigit(c) != 0; }
GINLINE bool GFxCSSIsXDigit(wchar_t c) { return iswxdigit(c) != 0; }
GINLINE long GFxCSSToLong(const char *s, char **end, int radix) { return strtol(s, end, radix); }
GINLINE long GFxCSSToLong(const wchar_t *s, wchar_t **end, int radix) { return wcstol(s, end, radix); }
GINLINE double GFxCSSToDouble(const char *s, char **end) { return strtod(s, end); }
GINLINE double GFxCSSToDouble(const wchar_t *s, wchar_t **end) { return wcstod(s, end); }

template <class Char> class CSSHandler;
class GFxTextStyle;

// Both CSS token encodings store a kind, the text pointer and its length. The text style handlers
// (TextStyleParserHandler<Char>, include/CSSHandler.h) take their tokens in this form.
template <class Char> struct GFxCSSValue
{
    int Type;
    const Char *pData;
    UPInt Length;

    // A new token is kind 11 with no text (garray resize 0x009A9BA0).
    GFxCSSValue() : Type(11), pData(0), Length(0)
    {
    }
    explicit GFxCSSValue(int type) : Type(type), pData(0), Length(0)
    {
    }
};

template <class Char> struct GFxCSSLexer
{
    const Char *begin;
    const Char *end;
    GFxCSSValue<Char> current;
    unsigned line, column;
    unsigned prevLine, prevColumn;

    GFxCSSValue<Char> GetNextToken(); // char: 0x009A8AC0, wchar_t: 0x009A8DB0
};

template <class Char> struct GFxCSSParser
{
    GFxCSSValue<Char> selector, property;
    GTL::garray<GFxCSSValue<Char> > values;
    bool partialSelector, readingValue;
    unsigned line, column;

    GFxCSSParser() : partialSelector(false), readingValue(false)
    {
    }
    bool Parse(const Char *text, UPInt length, CSSHandler<Char> *handler, GTL::garray<GFxTextStyle *> *formats);
};

template <class Char> GFxCSSValue<Char> GFxCSSLexer<Char>::GetNextToken()
{
    if (current.Type == 10)
    {
        return GFxCSSValue<Char>(10);
    }
    begin += current.Length;
    line += prevLine;
    column += prevColumn;
    current.pData = begin;
    current.Length = 1;
    prevLine = 0;
    prevColumn = 0;
    const Char *p = current.pData;
    if (p == end)
    {
        current = GFxCSSValue<Char>(10);
    }
    else if (GFxCSSIsSpace(*p))
    {
        do
        {
            if (*p == '\n')
            {
                ++prevLine;
                prevColumn = 0;
            }
            ++prevColumn;
            ++p;
            if (p == end || !GFxCSSIsSpace(*p))
                break;
            ++current.Length;
        } while (1);
        current.Type = 2;
    }
    else if (GFxCSSIsAlpha(*p) || *p == '_' || *p == '.')
    {
        ++prevColumn;
        ++p;
        while (p != end && (GFxCSSIsAlnum(*p) || *p == '-' || *p == '_'))
        {
            ++current.Length;
            ++prevColumn;
            ++p;
        }
        current.Type = 0;
    }
    else if (*p == '"')
    {
        ++prevColumn;
        ++p;
        unsigned *column = &prevColumn; // HACK(0x009A8AC0): counting through a pointer keeps the column in memory
        while (p != end && *p != '"')
        {
            ++current.Length;
            ++*column;
            ++p;
        }
        ++prevColumn;
        ++current.Length;
        current.Type = 1;
    }
    else if (GFxCSSIsDigit(*p))
    {
        ++prevColumn;
        ++p;
        while (p != end && (GFxCSSIsDigit(*p) || *p == '.'))
        {
            ++current.Length;
            ++prevColumn;
            ++p;
        }
        current.Type = 3;
        if (*p == '.')
        {
            ++current.Length;
            prevColumn += 2;
            p += 2;
            while (p != end && GFxCSSIsDigit(*p))
            {
                ++current.Length;
                ++prevColumn;
                ++p;
            }
        }
    }
    else if (*p == '#')
    {
        ++prevColumn;
        ++p;
        while (p != end && GFxCSSIsXDigit(*p))
        {
            ++current.Length;
            ++prevColumn;
            ++p;
        }
        current.Type = 4;
    }
    else
    {
        switch (*p)
        {
        case ',':
            ++prevColumn;
            current.Type = 5;
            break;
        case ';':
            ++prevColumn;
            current.Type = 8;
            break;
        case ':':
            ++prevColumn;
            current.Type = 9;
            break;
        case '{':
            ++prevColumn;
            current.Type = 6;
            break;
        case '}':
            ++prevColumn;
            current.Type = 7;
            break;
        default:
            ++prevColumn;
            current.Type = 11;
        }
    }
    return current;
}

#endif
