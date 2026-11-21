#include <xmmintrin.h>
#include <intrin.h>

struct __declspec(align(16)) Quad { float x, y, z, w; };

struct Quaternion {
    float x, y, z, w;
    static Quaternion* Multiply(Quaternion* out, const Quaternion& a, const Quaternion& b);
};

namespace AnimClip {
float* __cdecl SampleVectorKeys(float* out, void* keys, unsigned int count, float time);
float* __cdecl SampleRotationKeys(float* out, void* keys, unsigned int count, float time);
}

namespace EC { namespace Cutscene { namespace Actor {
class Actor {
public:
    char pad0[0x0];
    float* GetStageLocalPosition(float* out);
    float* GetStageLocalOrientation(float* out);
    void SetStagePlace(const float* localPosition, int flag);
    void SetStageLocalOrientation(float* orientation, unsigned char storeBase);
    void AddBlendGad(float weight, float* position, float* orientation);
};

class ActionPlayAnimation {
public:
    char pad0[0x10];
    Actor* actor;
    char pad1[0x80 - 0x14];
    unsigned char flag80;
    unsigned char flag81;
    unsigned char flag82;
    char pad2[0x90 - 0x83];
    __m128 gad;   // 0x90
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    char pad3[0xb4 - 0xb0];
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned int unkC0;
    void RotateGadDelta(void* vec);
    void ApplyGadStep(float tLocal, float weight);
};
}}}

// FUNCTION: 0x007D92E0
void EC::Cutscene::Actor::ActionPlayAnimation::ApplyGadStep(float tLocal, float weight)
{
    Quad vec;
    unsigned int v = (unkB4 == 0 || unkB8 == -1) ? 0 : *(unsigned int*)(unkB8 + unkB4);
    _ReadWriteBarrier();
    AnimClip::SampleVectorKeys((float*)&vec, (void*)(unkB8 + 4 + unkB4), v >> 2, tLocal);

    unsigned int w = (unkBC == 0 || unkC0 == -1) ? 0 : *(unsigned int*)(unkC0 + unkBC);
    Quad rot;
    AnimClip::SampleRotationKeys((float*)&rot, (void*)(*(volatile unsigned int*)&unkC0 + 4 + *(volatile unsigned int*)&unkBC), w / 5, tLocal);

    RotateGadDelta(&vec);
    if (flag81 == 0) {
        Quad tmp;
        float* p = actor->GetStageLocalPosition((float*)&tmp);
        Quad pos;
        {
            *(__m128*)&pos = _mm_add_ps(*(__m128*)p, *(__m128*)&vec);
            actor->SetStagePlace((const float*)&pos, 0);
        }
        actor->SetStageLocalOrientation((float*)Quaternion::Multiply((Quaternion*)&pos,
            *(Quaternion*)actor->GetStageLocalOrientation((float*)&tmp),
            *(Quaternion*)&rot), 0);
        _mm_store_ps((float*)&gad, _mm_load_ps((float*)&vec));
        unkA0 = rot.x;
        unkA4 = rot.y;
        unkA8 = rot.z;
        unkAC = rot.w;
        return;
    }
    actor->AddBlendGad(weight, (float*)&vec, (float*)&rot);
}

