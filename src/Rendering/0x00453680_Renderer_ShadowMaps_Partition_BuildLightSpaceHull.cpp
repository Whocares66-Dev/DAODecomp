#include <math.h>

namespace Math {
class AABB {
public:
    int pad0[0x110 / 4];
    float a110;
    float a114;
    float a118;
    int pad1[(0x120 - 0x11C) / 4];
    float a120;
    float a124;
    float a128;
    int pad2[(0x2BC - 0x12C) / 4];
    float depthReachFactor;
    float depthReach;
    void UpdateCenter();
    __forceinline void Reset(float d)
    {
        float t = d * depthReachFactor;
        t = fabsf(t);
        depthReach = t;
        a110 = 9.999999944957273e+32f;
        a114 = 9.999999944957273e+32f;
        a118 = -9.999999944957273e+32f;
        UpdateCenter();
        a120 = -9.999999944957273e+32f;
        a124 = -9.999999944957273e+32f;
        a128 = 9.999999944957273e+32f;
        UpdateCenter();
    }
};
}

namespace Renderer {
namespace ShadowMaps {

class SliceBounds {
public:
    int pad0[0x118 / 4];
    float a118;
    int pad1[(0x128 - 0x11C) / 4];
    float a128;
};

class Partition {
public:
    void BuildLightSpaceHull();
    void ComputeLightSpaceBounds();

private:
    int pad0[0x170 / 4];
    SliceBounds sliceBounds;
    int pad1[(0x3F0 - 0x170 - sizeof(SliceBounds)) / 4];
    Math::AABB casterBounds;
};

}
}

// FUNCTION: 0x00453680
void Renderer::ShadowMaps::Partition::BuildLightSpaceHull()
{
    ComputeLightSpaceBounds();
    Math::AABB* cb = &casterBounds;
    SliceBounds* sb = (SliceBounds*)((char*)cb - (0x3F0 - 0x170));
    float t = (sb->a118 - sb->a128) * cb->depthReachFactor;
    t = fabsf(t);
    cb->depthReach = t;
    cb->a110 = 9.999999944957273e+32f;
    cb->a114 = 9.999999944957273e+32f;
    cb->a118 = -9.999999944957273e+32f;
    cb->UpdateCenter();
    cb->a120 = -9.999999944957273e+32f;
    cb->a124 = -9.999999944957273e+32f;
    cb->a128 = 9.999999944957273e+32f;
    cb->UpdateCenter();
}
