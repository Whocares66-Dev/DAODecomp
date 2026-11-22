#include "ECBase/ECString.h"

// Compares up to count trailing characters, ignoring case.
// FUNCTION: 0x004C0F10
bool __fastcall FUN_004C0F10(const ECBase::ECString* self, void*, const ECBase::ECString& suffix, unsigned count)
{
    const unsigned thisLength = self->size();
    if (thisLength < count) {
        if (thisLength == suffix.size())
            count = thisLength;
        else
            return false;
    } else if (suffix.size() < count) {
        return false;
    }

    return WideEqualNoCase(self->c_str() + (self->size() - count),
                           suffix.c_str() + (suffix.size() - count), count);
}
