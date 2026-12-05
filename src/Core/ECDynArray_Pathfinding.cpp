// Bucket B ECDynArray instantiations for Pathfinding (0x00A47520..0x00A480A0).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "Math/Vector3.h"

template <>
inline Vector3 *__cdecl std::_Copy_opt<Vector3 *, Vector3 *, std::forward_iterator_tag>(
    Vector3 *_First, Vector3 *_Last, Vector3 *_Dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
    {
        _Dest->x = _First->x;
        _Dest->y = _First->y;
        _Dest->z = _First->z;
    }
    return _Dest;
}

// FUNCTION: 0x00A47520 ECBase::ECDynArray<Vector3 >::At
template void *ECBase::ECDynArray<Vector3>::At(unsigned int);

// FUNCTION: 0x00A478E0 ECBase::ECDynArray<Vector3 >::RemoveAt
template void ECBase::ECDynArray<Vector3>::RemoveAt(unsigned int);

// FUNCTION: 0x00A479A0 ECBase::ECDynArray<Vector3>::RemoveRange
template void ECBase::ECDynArray<Vector3>::RemoveRange(unsigned int, unsigned int);

// FUNCTION: 0x00A480A0 ECBase::ECDynArray<Vector3 >::InsertAt
template void ECBase::ECDynArray<Vector3>::InsertAt(Vector3 const &, unsigned int);
