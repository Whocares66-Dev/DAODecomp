#include "ECBase/ECString.h"

// FUNCTION: 0x004BF350
ECBase::ECString ECBase::ECString::operator+(wchar_t ch) const
{
    ECString result(*this);
    result.append(1, ch);
    return result;
}
