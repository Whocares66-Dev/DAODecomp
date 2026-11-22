#include <memory>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vec3 { float x, y, z; Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {} };
}
__forceinline Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    Math::CollisionOutputParameter* s = (Math::CollisionOutputParameter*)src;
    unk4 = s->unk4;
    ((Math::Vec3*)&f8)->Math::Vec3::Vec3(*(const Math::Vec3*)&s->f8);
    ((Math::Vec3*)&f14)->Math::Vec3::Vec3(*(const Math::Vec3*)&s->f14);
    i20 = s->i20;
    i24 = s->i24;
    i28 = s->i28;
    i2C = s->i2C;
    f30 = s->f30;
    i34 = s->i34;
    i38 = s->i38;
    i3C = s->i3C;
}

namespace std {
template<> __forceinline void _Construct(Math::CollisionOutputParameter* dest,
    const Math::CollisionOutputParameter& src)
{
    ::new ((void*)dest) Math::CollisionOutputParameter((void*)&src);
}
}
// FUNCTION: 0x00538A80 std::_Uninit_copy<Math::CollisionOutputParameter*,Math::CollisionOutputParameter*>
template Math::CollisionOutputParameter* std::_Uninit_copy(Math::CollisionOutputParameter*, Math::CollisionOutputParameter*, Math::CollisionOutputParameter*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

