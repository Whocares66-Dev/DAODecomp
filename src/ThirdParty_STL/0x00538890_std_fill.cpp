#include <algorithm>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
namespace std {
// FUNCTION: 0x00538890 std::fill<Math::CollisionOutputParameter*,Math::CollisionOutputParameter>
template<> void fill<Math::CollisionOutputParameter*, Math::CollisionOutputParameter>(Math::CollisionOutputParameter* first, Math::CollisionOutputParameter* last, const Math::CollisionOutputParameter& val)
{
    if (first == last)
        return;
    float* out = &first->f10;
    for (; first != last; ++first, out += sizeof(Math::CollisionOutputParameter) / sizeof(float))
    {
        reinterpret_cast<int*>(out)[-3] = const_cast<const int&>(val.unk4);
        out[-2] = val.f8; out[-1] = val.fC; out[0] = val.f10;
        out[1] = val.f14; out[2] = val.f18; out[3] = val.f1C;
        reinterpret_cast<int*>(out)[4] = val.i20; reinterpret_cast<int*>(out)[5] = val.i24; reinterpret_cast<int*>(out)[6] = val.i28;
        reinterpret_cast<int*>(out)[7] = val.i2C; out[8] = val.f30;
        reinterpret_cast<int*>(out)[9] = val.i34; reinterpret_cast<int*>(out)[10] = val.i38; reinterpret_cast<int*>(out)[11] = val.i3C;
    }
}
}
