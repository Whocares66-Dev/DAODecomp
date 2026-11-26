#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004F3CE0
ECBase::ECDynArray<Math::VectorUA4f>& ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray& other)
{
    Assign(other);
    return *this;
}
