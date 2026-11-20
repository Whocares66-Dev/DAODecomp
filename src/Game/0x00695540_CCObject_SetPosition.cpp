#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class Vector3 {
public:
    static bool NotEquals(const void* a, const void* b);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void OnPositionChanged(int a1, int a2);
    int pad0[67];
    Math::Vector4f position;
    int pad1[37];
    unsigned char groundCacheValid;
    void SetPosition(const Math::Vector4f* position, bool force);
};

// FUNCTION: 0x00695540
void CCObject::SetPosition(const Math::Vector4f* pos, bool force)
{
    Math::Vector4f old;
    if (!force) {
        if (!Vector3::NotEquals(pos, &position)) return;
    }
    old.x = position.x;
    __m128 v = *(const __m128*)pos;
    old.y = position.y;
    old.z = position.z;
    _mm_store_ps(&position.x, v);
    groundCacheValid = 0;
    OnPositionChanged((int)&old, 0);
}
