#ifndef INC_GFXCSSVALUE_H
#define INC_GFXCSSVALUE_H

#include "gfx/GTypes.h"
#include "gfx/GTLTypes.h"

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
};

template <class Char> struct GFxCSSLexer
{
    const Char *begin;
    const Char *end;
    GFxCSSValue<Char> current;
    unsigned line, column;
    unsigned prevLine, prevColumn;

    GFxCSSValue<Char> FUN_009A8AC0(); // char: 0x009A8AC0
    GFxCSSValue<Char> FUN_009A8DB0(); // wchar_t: 0x009A8DB0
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

#endif
