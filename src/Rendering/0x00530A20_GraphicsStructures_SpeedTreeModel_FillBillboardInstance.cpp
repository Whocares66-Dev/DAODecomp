namespace Math {
struct Vector4f {
    float x, y, z, w;
};

class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f(float x, float y, float z, float w);
    VectorUA4f(const void* src);
};
}

namespace GraphicsStructures {

class SpeedTreeInstance {
public:
    void GetBillboardParams(float* outPosition, float* outYaw, float* outScale, float* outTint, int* drawDistance);
};

class SpeedTreeModel {
public:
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
    void FillBillboardInstance(SpeedTreeInstance* instance, Math::VectorUA4f* out);
};

}

__forceinline void CopyVector(Math::VectorUA4f* dst, const Math::VectorUA4f& src)
{
    dst->Math::VectorUA4f::VectorUA4f(&src);
}

// FUNCTION: 0x00530A20
void GraphicsStructures::SpeedTreeModel::FillBillboardInstance(SpeedTreeInstance* instance, Math::VectorUA4f* out)
{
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

    const float& xLighting = billboardScalarX;
    const float& globalLighting = lightScalarGlobal;
    const float& yLighting = billboardScalarY;
    unsigned int i = 0;
    do {
        float corner = static_cast<float>(i);
        CopyVector(out, Math::VectorUA4f(pos.x, pos.y, pos.z, corner));
        out[1].x = unk9DC;
        out[1].y = unk9E0;
        out[1].z = 0.0f;
        out[1].w = 0.0f;
        out[2].x = unkA0C;
        out[2].y = (float)index;
        out[2].z = (float)billboardCount;
        out[2].w = yaw;
        float scalar = globalLighting;
        out[3].x = scalar * xLighting;
        out[3].y = yLighting * globalLighting;
        out[3].z = billboardScalarZ;
        out[3].w = scale;
        out[4].x = tint.x;
        out[4].y = tint.y;
        out[4].z = tint.z;
        out[4].w = tint.w;
        ++i;
        out += 5;
    } while (i < 4);
}
