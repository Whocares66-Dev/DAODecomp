// Candidate for 0x00527790 Eclipse::IGraphicsInternal::SetString_0xD0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECString.h"

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527790
ECBase::ECString& Eclipse::IGraphicsInternal::SetString_0xD0(const ECBase::ECString& value)
{
    return strD0 = value;
}
