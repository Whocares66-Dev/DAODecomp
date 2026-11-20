#include <stddef.h>
extern "C" int __cdecl memmove_s(void*, size_t, const void*, size_t);
namespace std {
template<class T> struct char_traits;
template<> struct char_traits<wchar_t> {
    static wchar_t* _Copy_s(wchar_t* dest, size_t destSize, const wchar_t* src, size_t count);
};
}
// FUNCTION: 0x00403A60 std::char_traits<wchar_t>::_Copy_s
wchar_t* std::char_traits<wchar_t>::_Copy_s(wchar_t* dest, size_t destSize, const wchar_t* src, size_t count) {
    memmove_s(dest, destSize * 2, src, count * 2);
    return dest;
}
