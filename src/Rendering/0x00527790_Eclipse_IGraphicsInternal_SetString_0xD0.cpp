// Candidate for 0x00527790 Eclipse::IGraphicsInternal::SetString_0xD0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECString.h"

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xD0];
    ECBase::ECString text;
    ECBase::ECString& SetString_0xD0(const ECBase::ECString& value);
};
}

// FUNCTION: 0x00527790
ECBase::ECString& Eclipse::IGraphicsInternal::SetString_0xD0(const ECBase::ECString& value)
{
    return text = value;
}
