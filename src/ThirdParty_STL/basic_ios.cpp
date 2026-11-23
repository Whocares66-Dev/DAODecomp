// ctype_base is used only as a facet base; the executable has no standalone table.
namespace std { struct __declspec(novtable) ctype_base; }

// VC8 owns the verified ios_base / _Iosb<int> hierarchy and basic_ios layout.
#include "../../include/std/basic_ios.h"

// From src/ThirdParty_STL/0x00409CC0_std_basic_istream__Ipfx.cpp
// FUNCTION: 0x00409CC0 std::basic_ios<wchar_t>::widen
template wchar_t std::basic_ios<wchar_t, std::char_traits<wchar_t> >::widen(char) const;

// Materialize the two proven complete-object vtables from the SDK constructors.
template std::basic_ios<wchar_t, std::char_traits<wchar_t> >::basic_ios();
template std::basic_ios<char, std::char_traits<char> >::basic_ios();
