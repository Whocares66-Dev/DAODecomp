#define LOCSTRING_ASSIGN
#include <LocString.h>


// FUNCTION: 0x00401E90
LocString& LocString::operator=(const LocString& other)
{
    resolved = other.resolved;
    stringId = other.stringId;
    text = other.text;
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
    return *this;
}
