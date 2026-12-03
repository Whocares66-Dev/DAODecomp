#include "gfx/GArray.h"
#include "CSSHandler.h"

void __cdecl operator delete(void *);

// From src/ThirdParty_Scaleform/0x009A8AA0_FUN_009A8AA0.cpp
// FUNCTION: 0x009A8AA0
template <> CSSHandler<wchar_t> *CSSHandler<wchar_t>::DeletingDestructor(unsigned char flags)
{
    this->CSSHandler<wchar_t>::~CSSHandler();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

template class CSSHandler<char>;

// FUNCTION: 0x009A9170 CSSHandler<char>::`scalar deleting destructor'

// Both encodings share this body (vftables 0x00B507E0 / 0x00B507F4, slot 2): a
// finished rule empties the styles collected for its selectors.
// FUNCTION: 0x009AB890
template <> void TextStyleParserHandler<char>::OnEndRule(GTL::garray<GFxTextStyle *> *styles)
{
    styles->clear();
}

template <> void TextStyleParserHandler<wchar_t>::OnEndRule(GTL::garray<GFxTextStyle *> *styles)
{
    styles->clear();
}
