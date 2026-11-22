#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
__forceinline void CopyVector(Math::VectorUA4f* dst, const Math::VectorUA4f& src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

// FUNCTION: 0x00530A20
void GraphicsStructures::SpeedTreeModel::FillBillboardInstance(void* instancePtr, void* outPtr)
{
    struct BillboardModelData {
    int pad0[0xfc / 4];
    unsigned int index;
    int pad1[(0x19c - 0x100) / 4];
    float lightScalarGlobal;
    int pad2[(0x1b0 - 0x1a0) / 4];
    float billboardScalarY;
    float billboardScalarX;
    float billboardScalarZ;
    int pad3[(0x9dc - 0x1bc) / 4];
    float unk9DC;
    float unk9E0;
    int billboardCount;
    int pad4[(0xa0c - 0x9e8) / 4];
    float unkA0C;
    };
    BillboardModelData* modelData = reinterpret_cast<BillboardModelData*>(this);
    SpeedTreeInstance* instance = static_cast<SpeedTreeInstance*>(instancePtr);
    Math::VectorUA4f*& out = reinterpret_cast<Math::VectorUA4f*&>(outPtr);
    float yaw;
    float scale;
    __declspec(align(16)) Math::Vector4f pos;
    Math::Vector4f tint;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    tint.x = 0.0f;
    tint.y = 0.0f;
    tint.z = 0.0f;
    tint.w = 0.0f;
    {
        int drawDistance;
        instance->GetBillboardParams(&pos.x, &yaw, &scale, &tint.x, &drawDistance);
    }

    const float& xLighting = modelData->billboardScalarX;
    const float& globalLighting = modelData->lightScalarGlobal;
    const float& yLighting = modelData->billboardScalarY;
    unsigned int i = 0;
    do {
        float corner = static_cast<float>(i);
        CopyVector(out, Math::VectorUA4f(pos.x, pos.y, pos.z, corner));
        out[1].x = modelData->unk9DC;
        out[1].y = modelData->unk9E0;
        out[1].z = 0.0f;
        out[1].w = 0.0f;
        out[2].x = modelData->unkA0C;
        out[2].y = (float)modelData->index;
        out[2].z = (float)modelData->billboardCount;
        out[2].w = yaw;
        float scalar = globalLighting;
        out[3].x = scalar * xLighting;
        out[3].y = yLighting * globalLighting;
        out[3].z = modelData->billboardScalarZ;
        out[3].w = scale;
        out[4].x = tint.x;
        out[4].y = tint.y;
        out[4].z = tint.z;
        out[4].w = tint.w;
        ++i;
        out += 5;
    } while (i < 4);
}
