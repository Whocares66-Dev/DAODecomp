#define LOCSTRING_COPY_CTOR
#include <LocString.h>


// FUNCTION: 0x005D40D0
LocString::LocString(const LocString& other)
    : resolved(other.resolved), stringId(other.stringId), text(other.text)
{
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
}
