#include <xstring>

// Supply the two missing overload declarations in the shared class definitions.
#pragma push_macro("find")
#define find(...) find(__VA_ARGS__) const; size_type rfind(const wchar_t*, size_type, size_type) __pragma(pop_macro("find"))
#define FUN_004C03F0(...) FUN_004C03F0(__VA_ARGS__); unsigned rfind(const wchar_t*)
#include "ECBase/ECString.h"
#undef FUN_004C03F0

// FUNCTION: 0x004C1030 ECBase::ECString::rfind
unsigned ECBase::ECString::rfind(const wchar_t* s) {
    if (!s) s = s_emptyChars;
    return std::wstring::rfind(s, ~0u, wcslen(s));
}
