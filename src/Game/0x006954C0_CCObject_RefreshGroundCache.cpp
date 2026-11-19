#include <xmmintrin.h>

class CCArea {
public:
    float GroundHeight(void* pos, void* found, void* outPoint);
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10();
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
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* vfA0();
    int pad0[0x43];
    Vec4f position;
    int pad1[0x20];
    Vec4f groundVector;
    float groundHeight;
    unsigned char groundCacheValid;
    void RefreshGroundCache();
};

// FUNCTION: 0x006954C0
void CCObject::RefreshGroundCache()
{
    if (!groundCacheValid) {
        Vec4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        _mm_store_ps((float*)&groundVector, _mm_load_ps((float*)&v));
        groundHeight = position.z;
        CCArea* area = vfA0();
        if (area != 0) {
            float h = area->GroundHeight(&position, 0, &groundVector);
            groundHeight = h;
            groundCacheValid = 1;
        }
    }
}
