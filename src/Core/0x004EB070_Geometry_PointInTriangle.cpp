#include <intrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float v[4];
};
}

class Geometry {
public:
    static bool PointInTriangle(Math::Vector4f* p, Math::Vector4f* a, Math::Vector4f* b, Math::Vector4f* c);
};

// FUNCTION: 0x004EB070
bool Geometry::PointInTriangle(Math::Vector4f* p, Math::Vector4f* a, Math::Vector4f* b, Math::Vector4f* c)
{
    float* pp = (float*)p;
    float* pa = (float*)a;
    float* pb = (float*)b;
    float* pc = (float*)c;
    if (0.0f > (pp[0] - pa[0]) * (pb[1] - pa[1]) - (pb[0] - pa[0]) * (pp[1] - pa[1])) {
        return false;
    }
    if ((pc[1] - pb[1]) * (pp[0] - pb[0]) - (pc[0] - pb[0]) * (pp[1] - pb[1]) < 0.0f) {
        return false;
    }
    const double pointX = (pp[0] - pc[0]);
    _ReadBarrier();
    if (!(pointX * (pa[1] - pc[1]) - (pa[0] - pc[0]) * (pp[1] - pc[1]) < 0.0f)) return true;
    return false;
}
