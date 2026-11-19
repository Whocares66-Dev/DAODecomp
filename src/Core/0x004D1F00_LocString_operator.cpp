namespace ECBase {
    class ECString {
    public:
        bool operator==(void* other);
    };
}

#include <LocString.h>


// FUNCTION: 0x004D1F00
bool LocString::operator==(LocString& other)
{
    if (other.stringId == 0xffffffff || isLiteral || other.isLiteral) {
        if (other.tlkFlag == tlkFlag) {
            if (((ECBase::ECString*)other.GetText())->operator==(GetText())) return true;
        }
    } else if (other.stringId == stringId && other.tlkFlag == tlkFlag) {
        return true;
    }
    return false;
}
