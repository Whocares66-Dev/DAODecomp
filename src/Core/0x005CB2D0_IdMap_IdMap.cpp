#include <hash_map>
#include <xstring>

template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string(const std::wstring&);
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();

template<class T> struct IdMap {
    stdext::hash_map<unsigned int, T> map;
    unsigned int unk28;
    T defaultValue;
    IdMap(T value = T());
};

// FUNCTION: 0x005CB2D0
template<> IdMap<std::wstring>::IdMap(std::wstring value)
    : unk28(0), defaultValue(value) {}
