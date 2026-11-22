#include "ECBase/ECString.h"

namespace ECResMan {
    bool __cdecl IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot);
}

// FUNCTION: 0x004C55F0
bool __cdecl ECResMan::IsValidResourceName(const ECBase::ECString& name, bool strictSingleDot)
{
    int length = name.GetLength();
    int lastDot = -1;
    if (length == 0 || length > 32)
        return false;

    for (int i = 0; i < length; ++i) {
        wchar_t c = name.CharAt(i);
        if (c == L'.') {
            if (lastDot > 0 && strictSingleDot == true)
                return false;
            lastDot = i;
        } else if ((c < L'a' || c > L'z') && (c < L'A' || c > L'Z') &&
                   (c < L'0' || c > L'9') && c != L'_' && c != L'-' &&
                   c != L'(' && c != L')' && c != L' ') {
            return false;
        }
    }
    if (lastDot >= 1 && length - lastDot <= 4)
        return true;
    return false;
}

