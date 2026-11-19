#include <xmmintrin.h>

struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

namespace Math {
struct __declspec(align(16)) Vec4a {
    float x;
    float y;
    float z;
    float w;
};

struct __declspec(align(16)) Matrix4x4f {
    Vec4a r0;
    Vec4a r1;
    Vec4a r2;
    Vec4a r3;
    static void FromQuaternionTranslation(Matrix4x4f* out, const Vec4f* q, const Vec4f* t);
    static Matrix4x4f* Multiply(Matrix4x4f* dst, const Matrix4x4f* a, const Matrix4x4f* b);
};
}

__forceinline void CopyMatrix(Math::Matrix4x4f* d, const Math::Matrix4x4f* s)
{
    *(__m128*)&d->r0 = *(const __m128*)&s->r0;
    *(__m128*)&d->r1 = *(const __m128*)&s->r1;
    *(__m128*)&d->r2 = *(const __m128*)&s->r2;
    *(__m128*)&d->r3 = *(const __m128*)&s->r3;
}

namespace Physics {
class ShapePrototype {
public:
    void GetLocalPose(Math::Matrix4x4f* __restrict out);
    int pad0[0xc];
    Vec4f v30;
    Vec4f v40;
    Vec4f v50;
    Vec4f v60;
    bool b70;
    int pad74[7];
    Math::Matrix4x4f m90;
};
}

// FUNCTION: 0x0081B420
void Physics::ShapePrototype::GetLocalPose(Math::Matrix4x4f* __restrict out)
{
    if (b70) {
        float d;
        Vec4f e0;
        Math::Matrix4x4f t0;
        Math::Matrix4x4f t1;
        Math::Matrix4x4f tmp;
        if (v30.w != 0.0f) {
            d = 1.0f / v30.w;
        } else {
            d = 1.0f;
        }
        e0.x = d * v30.x;
        e0.y = v30.y * d;
        e0.z = d * v30.z;
        Math::Matrix4x4f::FromQuaternionTranslation(&t0, &v40, &e0);
        if (v50.w != 0.0f) {
            d = 1.0f / v50.w;
        } else {
            d = 1.0f;
        }
        e0.x = d * v50.x;
        e0.y = v50.y * d;
        e0.z = d * v50.z;
        Math::Matrix4x4f::FromQuaternionTranslation(&t1, &v60, &e0);
        CopyMatrix(&m90, Math::Matrix4x4f::Multiply(&tmp, &t1, &t0));
    }
    CopyMatrix(out, &m90);
}
