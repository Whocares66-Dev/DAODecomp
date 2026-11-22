// Supply the wide constructor declaration missing from the shared header.
#define ToInt64() ToInt64(); ECString(const wchar_t*)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef ToInt64

// FUNCTION: 0x004C2480 ECBase::ECString::ECString
ECBase::ECString::ECString(const wchar_t* s) : std::wstring(std::allocator<wchar_t>()) {
    if (!s) s = s_emptyChars;
    assign(s, std::char_traits<wchar_t>::length(s));
}
