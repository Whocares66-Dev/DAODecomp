// Candidate for 0x00A5D9B0 AnimBase::GetPosition.
#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f* NormalizeW();
};
}

struct V3 { float x, y, z; V3(float a, float b, float c) : x(a), y(b), z(c) {} };
class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual Math::Vector4f* unk34(Math::Vector4f* out);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    Math::Vector4f* GetPosition(Math::Vector4f* __restrict outPosition);
};

// FUNCTION: 0x00A5D9B0
Math::Vector4f* AnimBase::GetPosition(Math::Vector4f* __restrict outPosition)
{
    AnimModelLods* lods = modelLods;
    Math::Vector4f buf;
    Math::Vector4f v;
    float zero = 0.0f;
    outPosition->x = zero;
    outPosition->y = zero;
    outPosition->z = zero;
    if (lods->currentModel) {
        Math::Vector4f* p = lods->currentModel->unk34(&buf);
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        v.NormalizeW();
        *(__m128*)outPosition = *(__m128*)&v;
    }
    return outPosition;
}

