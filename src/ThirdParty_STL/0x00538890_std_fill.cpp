#include <algorithm>
namespace Math {
struct CollisionOutputParameter {
    virtual ~CollisionOutputParameter() {}
    int a4;
    struct Sub {
        float f8, fC, f10, f14, f18, f1C;
        int i20, i24, i28, i2C;
        float f30;
        int i34, i38, i3C;
        Sub& operator=(const Sub& o) {
            f8 = o.f8; fC = o.fC; f10 = o.f10; f14 = o.f14; f18 = o.f18; f1C = o.f1C;
            i20 = o.i20; i24 = o.i24; i28 = o.i28; i2C = o.i2C; f30 = o.f30;
            i34 = o.i34; i38 = o.i38; i3C = o.i3C;
            return *this;
        }
    } sub;
};
}

namespace std {
// FUNCTION: 0x00538890 std::fill<Math::CollisionOutputParameter*,Math::CollisionOutputParameter>
template<> void fill<Math::CollisionOutputParameter*, Math::CollisionOutputParameter>(Math::CollisionOutputParameter* first, Math::CollisionOutputParameter* last, const Math::CollisionOutputParameter& val)
{
    for (; first != last; ++first)
        *first = val;
}
}
