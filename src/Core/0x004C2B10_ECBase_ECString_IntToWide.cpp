#include "ECBase/ECString.h"
#include <stdio.h>
#include <wchar.h>
#pragma intrinsic(wcslen)

// FUNCTION: 0x004C2B10
ECBase::ECString& ECBase::ECString::IntToWide(int value)
{
    wchar_t buf[32];
    swprintf(buf, 31, L"%ld", value);
    assign(buf, wcslen(buf));
    return *this;
}
