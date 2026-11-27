#include "EC/Cutscene/Actor.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include <xmmintrin.h>

template<> void ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear(bool);

// FUNCTION: 0x007D8240
void EC::Cutscene::Actor::ApplyBlendGads()
{
    typedef Math::Vector4f (Actor::*GetPosValue)();
    GetPosValue getPos = reinterpret_cast<GetPosValue>(&Actor::GetStageLocalPosition);
    float sum = 0.0f;
    BlendGadRecord* it = blendList.Begin();
    while (it != blendList.End()) {
        sum = it->weight + sum;
        ++it;
    }
    if (1e-06 < sum) {
        it = blendList.Begin();
        while (it != blendList.End()) {
            float t = it->weight / sum;
            __declspec(align(16)) Vector3 v(it->position[0], it->position[1], it->position[2]);
            Math::Vector4f offset;
            offset.x = v.x * t;
            offset.y = v.y * t;
            offset.z = v.z * t;
            Quaternion q;
            Quaternion::Slerp(&q, (const Quaternion*)Math::VectorUA4f::UnitW(), &it->orientation, t);
            Math::Vector4f place;
            place.v = _mm_add_ps(offset.v, (this->*getPos)().v);
            SetStagePlace(&place, 0);
            Math::Vector4f ori;
            Quaternion prod;
            SetStageLocalOrientation(*Quaternion::Multiply(&prod, q, *(Quaternion*)GetStageLocalOrientation((float*)&ori)), false);
            ++it;
        }
    }
    blendList.Clear(false);
}
