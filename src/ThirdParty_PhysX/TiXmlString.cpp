#include "../../include/NXU/TiXmlString.h"

using NXU::TiXmlString;



void __cdecl operator_delete(void* p);

__declspec(noinline) void TiXmlString::FUN_008D5E60(size_type sz, size_type cap) {
    if (cap) {
        unsigned* p = new unsigned[(cap + 15) / 4];
        rep = (char*)p;
        p[0] = sz;
        p[1] = cap;
        rep[sz + 8] = 0;
    } else rep = (char*)DAT_00c3ec58;
}

void* __cdecl operator_new(unsigned int size);

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

void* __cdecl memmove(void* dst, const void* src, unsigned int count);

extern unsigned DAT_00c3ec58[];

namespace ECMemory {
void __cdecl Free(void* p);
}

// From src/ThirdParty_PhysX/0x008D5E30_NXU_TiXmlString_operator.cpp
// FUNCTION: 0x008D5E30
void TiXmlString::operator=(const char* copy)
{
    size_t len = strlen(copy);
    assign(copy, len);
}

// From src/ThirdParty_PhysX/0x008D6E60_NXU_TiXmlString_TiXmlString.cpp
// FUNCTION: 0x008D6E60
NXU::TiXmlString::TiXmlString(const char* str) {
    unsigned len = strlen(str);
    if (len) {
        rep = (char*)new unsigned[(len + 15) / 4];
        *(unsigned*)rep = len;
        rep[len + 8] = 0;
        *((unsigned*)rep + 1) = len;
    } else {
        rep = (char*)DAT_00c3ec58;
    }
    memcpy(rep + 8, str, *(unsigned*)rep);
}

// From src/ThirdParty_PhysX/0x008DDEA0_NXU_TiXmlString_reserve.cpp
// FUNCTION: 0x008DDEA0
void TiXmlString::reserve(size_type cap) {
    if (cap > capacity()) {
        TiXmlString tmp;
        tmp.FUN_008D5E60(length(), cap);
        memcpy(tmp.data(), data(), length());
        swap(tmp);
    }
}

// From src/ThirdParty_PhysX/0x008DDF40_NXU_TiXmlString_assign.cpp
// FUNCTION: 0x008DDF40
NXU::TiXmlString& NXU::TiXmlString::assign(const char* str, unsigned len)
{
    unsigned cap = *(unsigned*)(rep + 4);
    if (len > cap || cap > 3 * len + 0x18) {
        TiXmlString tmp;
        unsigned* p = (unsigned*)tmp.rep;
        if (len != 0) {
            p = new unsigned[(len + 0xf) >> 2];
            p[0] = len;
            ((char*)p)[len + 8] = 0;
            p[1] = len;
        }
        memcpy(p + 2, str, len);
        char* old = rep;
        rep = (char*)p;
        tmp.rep = old;
    } else {
        memmove(rep + 8, str, len);
        *(unsigned*)rep = len;
        rep[len + 8] = 0;
    }
    return *this;
}

// From src/ThirdParty_PhysX/0x008DE030_NXU_TiXmlString_append.cpp
// FUNCTION: 0x008DE030
NXU::TiXmlString& NXU::TiXmlString::append(const char* str, unsigned len)
{
    unsigned newSize = *(unsigned*)rep + len;
    if (newSize > *((unsigned*)rep + 1))
        reserve(newSize + *((unsigned*)rep + 1));
    memmove(rep + *(unsigned*)rep + 8, str, len);
    *(unsigned*)rep = newSize;
    rep[newSize + 8] = 0;
    return *this;
}

