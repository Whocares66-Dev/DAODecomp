#pragma once

// A signature can name the VC8 wide-string type before its members are needed.
namespace std {
    template<class T> struct char_traits;
    template<class T> class allocator;
    template<class T, class Traits, class Alloc> class basic_string;
}

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>,
                          std::allocator<wchar_t> > VC8WideString;
