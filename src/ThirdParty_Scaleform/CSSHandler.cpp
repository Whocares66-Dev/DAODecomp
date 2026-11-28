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
