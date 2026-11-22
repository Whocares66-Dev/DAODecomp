#pragma strict_gs_check(on)
#include <stddef.h>
#include "ECBase/ECString.h"

namespace std {
__declspec(noinline) wstring::basic_string() { _Mysize = 0; }
template<> wstring operator+(const wchar_t*, const wstring&);
}

// Constructs the concatenation of a nullable wide string and a wide string.
// FUNCTION: 0x004C35F0
std::wstring ConcatWString(const wchar_t* lhs, const std::wstring& rhs) {
    if (!lhs) lhs = ECBase::ECString::s_emptyChars;
    std::wstring result;
    result.assign(lhs + rhs, 0, ~0u);
    return result;
}
