#include <LocString.h>


// FUNCTION: 0x004D1CD0
LocString::LocString(const wchar_t* s) {
    AssignText(ECBase::ECString(s));
}
