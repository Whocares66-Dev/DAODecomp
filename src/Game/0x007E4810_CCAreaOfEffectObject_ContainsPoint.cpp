#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    __forceinline const float& X() const { return x; }
    __forceinline const float& Y() const { return y; }
    __forceinline const float& Z() const { return z; }
    union {
        __m128 v;
        struct { float x, y, z, w; };
    };
    __forceinline Vector4f operator-(const Vector4f& b) const {
        Vector4f r;
        r.v = _mm_sub_ps(v, b.v);
        return r;
    }
};
}

class CCAreaOfEffectObject {
public:
    char pad0[0x120];
    Math::Vector4f pos;
    char pad1[0x468 - 0x130];
    float radius;
    float width;
    float length;
    char pad2[0x483 - 0x474];
    unsigned char shape;
    char pad3[0x4c8 - 0x484];
    Math::Vector4f* corners;
    int ContainsPoint(const Math::Vector4f* point);
};

// FUNCTION: 0x007E4810
int CCAreaOfEffectObject::ContainsPoint(const Math::Vector4f* point)
{
    const Math::Vector4f& pt = *point;
    Math::Vector4f d = pt - this->pos;
    float dist = (d.X() * d.X() + d.Y() * d.Y()) + d.Z() * d.Z();
    float r2 = this->radius * this->radius;
    if (dist <= r2) {
        if (this->shape == 'S') {
            return 1;
        }
        if (this->shape == 'R') {
            Math::Vector4f* c = this->corners;
            if (c != 0) {
                float zero = 0.0f;
                for (int i = 0; i < 4; ++i) {
                    int j = (i == 3) ? 0 : i + 1;
                    Math::Vector4f p = pt - c[i];
                    Math::Vector4f edge = this->corners[j] - this->corners[i];
                    float cross = edge.X() * p.Y() - edge.Y() * p.X();
                    if (cross > zero) {
                        return 0;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
