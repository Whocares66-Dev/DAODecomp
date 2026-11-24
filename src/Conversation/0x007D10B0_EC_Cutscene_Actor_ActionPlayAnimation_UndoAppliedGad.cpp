#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

namespace EC { namespace Cutscene { namespace Actor {
class Actor {
public:
    char pad0[0x0];
    float* GetStageLocalPosition(float* out);
    float* GetStageLocalOrientation(float* out);
    void SetStagePlace(const float* localPosition, int flag);
    void SetStageLocalOrientation(float* orientation, unsigned char storeBase);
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
    void ResetAppliedGad();
    void UndoAppliedGad();
};
}}}

// FUNCTION: 0x007D10B0
void EC::Cutscene::Actor::ActionPlayAnimation::UndoAppliedGad()
{
    if (flag80 != 0 && flag81 == 0 && flag82 == 0) {
        struct __declspec(align(16)) Quad { float x, y, z, w; };
        Quad local30;
        Quad local40;
        float* pfVar1 = actor->GetStageLocalPosition((float*)&local30);
        *(__m128*)&local40 = _mm_sub_ps(*(__m128*)pfVar1, gad);
        actor->SetStagePlace((const float*)&local40, 0);
        typedef Quaternion* (Quaternion::*ConjugateWithResult)(Quaternion* __restrict);
        Quaternion product;
        actor->SetStageLocalOrientation((float*)Quaternion::Multiply(&product,
            *(Quaternion*)actor->GetStageLocalOrientation((float*)&local40),
            *(((Quaternion*)&unkA0)->*reinterpret_cast<ConjugateWithResult>(&Quaternion::Conjugate))((Quaternion*)&local30)), 0);
        ResetAppliedGad();
    }
}
