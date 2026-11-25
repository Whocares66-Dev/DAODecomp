#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CResARE.h"  // verified class header (tools/adopt.py)


#include "CCArea.h"

// FUNCTION: 0x006898D0
unsigned char CCArea::GetObjectType()
{
    unsigned int result = objectType;
    _ReadWriteBarrier();
    return result;
}
