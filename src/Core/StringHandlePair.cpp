#include "../../include/StringHandlePair.h"

namespace std {
template<class C> struct char_traits_stub {};
}

// From src/Core/0x0069F780_StringHandlePair_StringHandlePair.cpp
// FUNCTION: 0x0069F780
StringHandlePair::~StringHandlePair()
{
    res.Release();
}

// From src/Core/0x0069F990_StringHandlePair_StringHandlePair_conststd_wstring_constvoid.cpp
// FUNCTION: 0x0069F990
StringHandlePair::StringHandlePair(const std::wstring& name, const void* handle)
    : text(name), res(*(const Resources*)handle)
{
}

// From src/Core/0x0069FAB0_StringHandlePair_StringHandlePair_constStringHandlePair.cpp
// FUNCTION: 0x0069FAB0
StringHandlePair::StringHandlePair(const StringHandlePair& source)
    : text(source.text), res(source.res)
{
}
