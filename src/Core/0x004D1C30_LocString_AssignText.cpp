// Candidate for 0x004D1C30 LocString::AssignText. Check: python tools/daocheck.py <this file>

#include <LocString.h>

// FUNCTION: 0x004D1C30
LocString* LocString::AssignText(const wchar_t* text)
{
    Reset();
    // LocString.h still declares the parameter as const wchar_t*; the exe passes it straight to SetText(const
    // ECString&) 0x004D1BB0, so it is the string (LocString.h: AssignText(const ECString&), to be unified).
    SetText(*(const ECBase::ECString*)text);
    return this;
}
