#include "ECBase/ECString.h"
#include <stdlib.h>

// FUNCTION: 0x004C0990
int ECBase::ECString::WideToLong() const
{
    wchar_t* end = (wchar_t*)(c_str() + size());
    return (int)wcstoul(c_str(), &end, 0);
}
