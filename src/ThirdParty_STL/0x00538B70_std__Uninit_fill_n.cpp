#include <memory>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
struct CollisionCopyVector { float x, y, z; __forceinline CollisionCopyVector(const CollisionCopyVector& s) : x(s.x), y(s.y), z(s.z) {} };
inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    const CollisionOutputParameter& s = *static_cast<const CollisionOutputParameter*>(src);
    unk4 = s.unk4;
    reinterpret_cast<CollisionCopyVector*>(&f8)->CollisionCopyVector::CollisionCopyVector(*reinterpret_cast<const CollisionCopyVector*>(&s.f8));
    reinterpret_cast<CollisionCopyVector*>(&f14)->CollisionCopyVector::CollisionCopyVector(*reinterpret_cast<const CollisionCopyVector*>(&s.f14));
    i20 = s.i20; i24 = s.i24; i28 = s.i28; i2C = s.i2C;
    f30 = s.f30;
    i34 = s.i34; i38 = s.i38; i3C = s.i3C;
}
namespace std {
template<> inline void _Construct(Math::CollisionOutputParameter* p, const Math::CollisionOutputParameter& s)
{
    ::new (static_cast<void*>(p)) Math::CollisionOutputParameter(const_cast<Math::CollisionOutputParameter*>(&s));
}
}
// FUNCTION: 0x00538B70 std::_Uninit_fill_n<Math::CollisionOutputParameter*,unsigned int,Math::CollisionOutputParameter>
template void std::_Uninit_fill_n(Math::CollisionOutputParameter*, unsigned int, const Math::CollisionOutputParameter&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
