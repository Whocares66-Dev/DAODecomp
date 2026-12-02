#include "TiXmlString.h"

void __cdecl Free(void *p);

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

void *__cdecl memmove(void *dst, const void *src, unsigned int count);

void *__cdecl memmove(void *dst, const void *src, size_t count);

typedef unsigned int size_type;

// From src/ThirdParty_TinyXML/0x004980A0_TiXmlString_TiXmlString.cpp

// FUNCTION: 0x004980A0
inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        Free(rep_);
    }
}

