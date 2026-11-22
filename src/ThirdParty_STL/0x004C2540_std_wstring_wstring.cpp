// Supply the wide constructor overload missing from the shared declaration.
#define AssignInt(a, b) AssignInt(a, b); ECString(const wchar_t*, unsigned)
#include "ECBase/ECString.h"
#undef AssignInt

// FUNCTION: 0x004C2540
ECBase::ECString::ECString(const wchar_t* s, unsigned n)
    : std::wstring(std::allocator<wchar_t>())
{
    if (!s) s = s_emptyChars;
    for (unsigned i = 0; i < n; ++i) {
        if (!s[i]) { n = i; break; }
    }
    assign(s, n);
}
