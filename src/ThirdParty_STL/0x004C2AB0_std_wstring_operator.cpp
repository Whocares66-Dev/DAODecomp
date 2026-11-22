#include "ECBase/ECString.h"

// FUNCTION: 0x004C2AB0
ECBase::ECString& __fastcall AssignECString(ECBase::ECString& dest, void*, const ECBase::ECString& right)
{
    dest.assign(right, 0, ~0u);
    return dest;
}
