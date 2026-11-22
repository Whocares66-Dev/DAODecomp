#include <math.h>
#include "Math/AABB.h"  // verified class header (tools/adopt.py)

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
    int pad2[(0x6AC - 0x530) / 4];
    float depthReachFactor;
    float depthReach;
};

}
}

// FUNCTION: 0x00453680
void Renderer::ShadowMaps::Partition::BuildLightSpaceHull()
{
    ComputeLightSpaceBounds();
    Math::AABB* cb = &casterBounds;
    SliceBounds* sb = (SliceBounds*)((char*)cb - (0x3F0 - 0x170));
    float t = (sb->a118 - sb->a128) * ((Partition*)((char*)cb - 0x3F0))->depthReachFactor;
    t = fabsf(t);
    ((Partition*)((char*)cb - 0x3F0))->depthReach = t;
    cb->min.x = 9.999999944957273e+32f;
    cb->min.y = 9.999999944957273e+32f;
    cb->min.z = -9.999999944957273e+32f;
    cb->UpdateCenter();
    cb->max.x = -9.999999944957273e+32f;
    cb->max.y = -9.999999944957273e+32f;
    cb->max.z = 9.999999944957273e+32f;
    cb->UpdateCenter();
}
