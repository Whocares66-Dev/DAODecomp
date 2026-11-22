#include "ECBase/ECString.h"
// Use the standard string declaration supplied by ECString.h.
#define STDWSTRING_H
#include <LocString.h>


// FUNCTION: 0x004D1F00
bool LocString::operator==(LocString& other)
{
    if (other.stringId == 0xffffffff || isLiteral || other.isLiteral) {
        if (other.tlkFlag == tlkFlag) {
            if (((ECBase::ECString*)other.GetText())->operator==(*(ECBase::ECString*)GetText())) return true;
        }
    } else if (other.stringId == stringId && other.tlkFlag == tlkFlag) {
        return true;
    }
    return false;
}
