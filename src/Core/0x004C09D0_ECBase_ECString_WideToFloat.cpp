#include "ECBase/ECString.h"
#include <stdlib.h>

// FUNCTION: 0x004C09D0
float ECBase::ECString::WideToFloat() const
{
    wchar_t* end = (wchar_t*)(c_str() + size());
    return (float)wcstod(c_str(), &end);
}
