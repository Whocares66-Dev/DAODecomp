// These VC8 facet bases have no standalone vftable in the executable.
namespace std {
    class __declspec(novtable) codecvt_base;
    struct __declspec(novtable) ctype_base;
}
#include "../../include/std/basic_ofstream.h"

// From src/ThirdParty_STL/0x00577CE0_std_basic_ofstream_basic_ofstream.cpp
// FUNCTION: 0x00577CE0 std::basic_ofstream<wchar_t,std::char_traits<wchar_t> >::basic_ofstream
template std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >::basic_ofstream();

// From src/ThirdParty_STL/0x00577DE0_std_basic_ofstream_basic_ofstream.cpp
// FUNCTION: 0x00577DE0 std::basic_ofstream<wchar_t,std::char_traits<wchar_t> >::~basic_ofstream
template std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >::~basic_ofstream();
