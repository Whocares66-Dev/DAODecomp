#include "ECBase/ECString.h"

// The VM copies a resource array element (tag 0x60) through this constructor.
// Keep the implicit copy constructor available as a separate function.
#pragma auto_inline(off)
// FUNCTION: 0x0069BBD0 ECBase::ECString::ECString
ECBase::ECString* CopyResourceString(void* storage, const ECBase::ECString& other)
{
    return new (storage) ECBase::ECString(other);
}
