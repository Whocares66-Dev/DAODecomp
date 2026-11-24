#include "ECBase/ECString.h"
#include <stdlib.h>

// FUNCTION: 0x004C0950
long ECBase::ECString::WideToLongSigned() const
{
    wchar_t* end = (wchar_t*)(c_str() + size());
    return wcstol(c_str(), &end, 0);
}
