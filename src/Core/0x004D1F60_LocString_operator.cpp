// Candidate for 0x004D1F60 LocString::operator!=. Check: python tools/daocheck.py <this file>

#include <LocString.h>

// FUNCTION: 0x004D1F60
bool LocString::operator!=(const LocString& other) const
{
    return !(*this == other);
}
