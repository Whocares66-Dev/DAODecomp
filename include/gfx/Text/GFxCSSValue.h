#ifndef INC_GFXCSSVALUE_H
#define INC_GFXCSSVALUE_H

#include "gfx/GTypes.h"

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

#endif
