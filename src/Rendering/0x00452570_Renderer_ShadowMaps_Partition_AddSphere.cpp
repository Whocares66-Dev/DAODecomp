namespace Math { struct AABB {
    int pad0[0x110 / 4];
    float unk110;
    float unk114;
    float unk118;
    int pad1;
    float unk120;
    float unk124;
    float unk128;
    int pad2[(0x140 - 0x12C) / 4];
}; }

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
    (volatile float&)casterBounds.unk110 = DAO_MAX(DAO_MIN(casterBounds.unk110, v), sliceBounds.unk110);
    v = center[0] + radius;
    (volatile float&)casterBounds.unk120 = DAO_MIN(DAO_MAX(casterBounds.unk120, v), sliceBounds.unk120);
    v = center[1] - radius;
    (volatile float&)casterBounds.unk114 = DAO_MAX(DAO_MIN(casterBounds.unk114, v), sliceBounds.unk114);
    (volatile float&)casterBounds.unk124 = DAO_MIN(DAO_MAX(casterBounds.unk124, (float)(center[1] + radius)), sliceBounds.unk124);
    v = (double)radius + center[2];
    (volatile float&)casterBounds.unk118 = DAO_MIN(DAO_MAX(casterBounds.unk118, v), (float)(depthReach + sliceBounds.unk118));
    v = center[2] - radius;
    (volatile float&)casterBounds.unk128 = DAO_MAX(DAO_MIN(casterBounds.unk128, v), sliceBounds.unk128);
    casterBounds.unk110 = RAW_MIN(casterBounds.unk110, casterBounds.unk120 - 1.0f);
    casterBounds.unk120 = RAW_MAX(casterBounds.unk120, casterBounds.unk110 + 1.0f);
    casterBounds.unk114 = RAW_MIN(casterBounds.unk114, casterBounds.unk124 - 1.0f);
    casterBounds.unk124 = RAW_MAX(casterBounds.unk124, casterBounds.unk114 + 1.0f);
    casterBounds.unk118 = RAW_MIN(casterBounds.unk118, casterBounds.unk118 + 1.0f);
    (volatile float&)casterBounds.unk128 = RAW_MAX(casterBounds.unk128, casterBounds.unk128 - 1.0f);
    ++casterCount;
}
