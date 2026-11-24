// Candidate for 0x004D1C30 LocString::AssignText. Check: python tools/daocheck.py <this file>

#include <LocString.h>

// FUNCTION: 0x004D1C30
LocString& LocString::AssignText(const ECBase::ECString& text)
{
    Reset();
    SetText(text);
    return *this;
}
