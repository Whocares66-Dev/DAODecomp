#include "ECBase/ECString.h"

ECBase::ECString::~ECString() {}

// FUNCTION: 0x004C3580
ECBase::ECString ECBase::ECString::operator+(unsigned long n) const
{
    return *this + ECString(n, 0);
}
