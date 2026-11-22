#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)


class CResARE {
public:
    virtual ~CResARE() {}
    int pad[0x2C];
};

class CCArea : public CGameObject, public CResARE, public SEffectsHolder {
public:
    virtual unsigned char GetObjectType();
};

// FUNCTION: 0x006898D0
unsigned char CCArea::GetObjectType()
{
    unsigned int result = objectType;
    _ReadWriteBarrier();
    return result;
}
