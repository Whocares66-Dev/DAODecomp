#include <wchar.h>
namespace std {
template<class A, class B> struct pair {
    A first; B second;
    bool operator<(const pair& other) const;
};
}
// FUNCTION: 0x00A68FF0
bool std::pair<const wchar_t*, const wchar_t*>::operator<(const std::pair<const wchar_t*, const wchar_t*>& other) const {
    int result = wcscmp(first, other.first);
    return result < 0 || (result == 0 && wcscmp(second, other.second) < 0);
}
