#include "ECBase/ECString.h"

__declspec(noinline) ECBase::ECString::ECString() {}

// FUNCTION: 0x004C3800
ECBase::ECString ECBase::ECString::ToUpperAscii() const
{
    ECString result;
    result.resize(size());
    for (unsigned i = 0; i < size(); ++i) {
        wchar_t c = (*this)[i];
        if (c >= L'a' && c <= L'z') {
            c -= 32;
        }
        result[i] = c;
    }
    return result;
}
