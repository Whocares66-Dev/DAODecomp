#define noinline noinline, nothrow
#include "ECBase/ECString.h"
#undef noinline


class FilterString : public ECBase::ECString {
public:
    std::wstring FUN_004C3BC0();
};

// Filters a wide string to alphanumeric characters and underscores.
// FUNCTION: 0x004C3BC0
std::wstring FilterString::FUN_004C3BC0() {
    std::wstring result;
    wchar_t buf[64];
    unsigned n = textref().size();
    int j = 0;
    for (unsigned i = 0; i < n; ++i) {
        if (iswalnum(textref()[i]) || textref()[i] == L'_') {
            buf[j++] = textref()[i];
            if (j > 62) break;
        }
    }
    buf[j] = 0;
    reinterpret_cast<ECBase::ECString&>(result).Assign(buf);
    return result;
}






