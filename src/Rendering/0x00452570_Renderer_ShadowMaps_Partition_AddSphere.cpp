#include "Math/AABB.h"  // verified class header (tools/adopt.py)
namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    void AddSphere(float* center, float radius);

private:
    int pad0[0x170 / 4];
    Math::AABB sliceBounds;
    int pad1[0x140 / 4];          // sliceWorldBounds
    Math::AABB casterBounds;
    int pad2[(0x67C - 0x530) / 4];
    volatile unsigned int casterCount;
    int pad3[(0x6B0 - 0x680) / 4];
    float depthReach;
};

}
}

#define DAO_MIN(a,b) ((float)((a)<(b)?(a):(b)))
#define DAO_MAX(a,b) ((float)((a)>(b)?(a):(b)))
#define RAW_MIN(a,b) ((a)<(b)?(a):(b))
#define RAW_MAX(a,b) ((a)>(b)?(a):(b))
// FUNCTION: 0x00452570
void Renderer::ShadowMaps::Partition::AddSphere(float* center, float radius)
{
    float v;
    v = center[0] - radius;
    (volatile float&)casterBounds.min.x = DAO_MAX(DAO_MIN(casterBounds.min.x, v), sliceBounds.min.x);
    v = center[0] + radius;
    (volatile float&)casterBounds.max.x = DAO_MIN(DAO_MAX(casterBounds.max.x, v), sliceBounds.max.x);
    v = center[1] - radius;
    (volatile float&)casterBounds.min.y = DAO_MAX(DAO_MIN(casterBounds.min.y, v), sliceBounds.min.y);
    (volatile float&)casterBounds.max.y = DAO_MIN(DAO_MAX(casterBounds.max.y, (float)(center[1] + radius)), sliceBounds.max.y);
    v = (double)radius + center[2];
    (volatile float&)casterBounds.min.z = DAO_MIN(DAO_MAX(casterBounds.min.z, v), (float)(depthReach + sliceBounds.min.z));
    v = center[2] - radius;
    (volatile float&)casterBounds.max.z = DAO_MAX(DAO_MIN(casterBounds.max.z, v), sliceBounds.max.z);
    casterBounds.min.x = RAW_MIN(casterBounds.min.x, casterBounds.max.x - 1.0f);
    casterBounds.max.x = RAW_MAX(casterBounds.max.x, casterBounds.min.x + 1.0f);
    casterBounds.min.y = RAW_MIN(casterBounds.min.y, casterBounds.max.y - 1.0f);
    casterBounds.max.y = RAW_MAX(casterBounds.max.y, casterBounds.min.y + 1.0f);
    casterBounds.min.z = RAW_MIN(casterBounds.min.z, casterBounds.min.z + 1.0f);
    (volatile float&)casterBounds.max.z = RAW_MAX(casterBounds.max.z, casterBounds.max.z - 1.0f);
    ++casterCount;
}
