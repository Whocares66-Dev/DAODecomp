#include <algorithm>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)

namespace Math {
struct Vector3 {
    float x, y, z;
    __forceinline Vector3& operator=(const Vector3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
}
__forceinline void* Math::CollisionOutputParameter::operator=(void* src)
{
        Math::CollisionOutputParameter* last = (Math::CollisionOutputParameter*)src;
        Math::CollisionOutputParameter* dest = this;
        dest->unk4 = last->unk4;
        *(Math::Vector3*)&dest->f8 = *(const Math::Vector3*)&last->f8;
        *(Math::Vector3*)&dest->f14 = *(const Math::Vector3*)&last->f14;
        dest->i20 = last->i20;
        dest->i24 = last->i24;
        dest->i28 = last->i28;
        dest->i2C = last->i2C;
        dest->f30 = last->f30;
        dest->i34 = last->i34;
        dest->i38 = last->i38;
        dest->i3C = last->i3C;
        return this;
}

// FUNCTION: 0x005381B0 std::_Copy_backward_opt
template<> Math::CollisionOutputParameter* std::_Copy_backward_opt(
    Math::CollisionOutputParameter* first, Math::CollisionOutputParameter* last,
    Math::CollisionOutputParameter* dest, std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    while (first != last) {
        (--dest)->operator=((void*)--last);
    }
    return dest;
}