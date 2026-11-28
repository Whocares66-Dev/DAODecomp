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

// From src/ThirdParty_TinyXML/0x004B51E0_TiXmlString_assign.cpp
// FUNCTION: 0x004B51E0
TiXmlString &TiXmlString::assign(const char *str, unsigned int len)
{
    unsigned int cap = *(unsigned int *)(rep_ + 4);
    if (len > cap || cap > len * 3 + 0x18)
    {
        TiXmlString tmp;
        char *np = tmp.alloc(len, len);
        memcpy(np + 8, str, len);
        char *t = rep_;
        rep_ = np;
        tmp.rep_ = t;
    }
    else
    {
        memmove(rep_ + 8, str, len);
        *(unsigned int *)rep_ = len;
        rep_[len + 8] = 0;
    }
    return *this;
}

// From src/ThirdParty_TinyXML/0x004B52D0_TiXmlString_append.cpp
// FUNCTION: 0x004B52D0
TiXmlString &TiXmlString::append(const char *str, size_t len)
{
    size_t newsize = size() + len;
    if (newsize > capacity())
    {
        reserve(newsize + capacity());
    }
    memmove(start() + size(), str, len);
    set_size(newsize);
    start()[newsize] = '\0';
    return *this;
}

// From src/ThirdParty_TinyXML/0x004B5320_TiXmlString_operator.cpp
// FUNCTION: 0x004B5320
TiXmlString &TiXmlString::operator=(const char *copy)
{
    return assign(copy, (size_type)strlen(copy));
}

// From src/ThirdParty_TinyXML/0x004B50F0_FUN_004B50F0.cpp
// FUNCTION: 0x004B50F0
void __fastcall FUN_004B50F0(TiXmlString *self, void *, unsigned sz, unsigned cap)
{
    if (cap)
    {
        self->rep_ = (char *)new int[(cap + 15) >> 2];
        ((TiXmlString::Rep *)self->rep_)->size = sz;
        self->rep_[sz + sizeof(TiXmlString::Rep)] = 0;
        ((TiXmlString::Rep *)self->rep_)->capacity = cap;
    }
    else
        self->rep_ = TiXmlString::nullrep_;
}
