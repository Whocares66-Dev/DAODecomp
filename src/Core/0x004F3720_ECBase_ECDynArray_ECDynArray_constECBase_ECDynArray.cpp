// Candidate for 0x004F3720 ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECBase::ECDynArray<Math::VectorUA4f>&).

#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Array.h"
// FUNCTION: 0x004F3720
template <>
ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECBase::ECDynArray<Math::VectorUA4f>& source)
{
    this->Assign(source);
}
