#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "Math/VectorUA4f.h"
#include <algorithm>

typedef EC::Cutscene::Actor::ClipRecord ClipRecord;
template <> ClipRecord *std::_Find(ClipRecord *, ClipRecord *, const ClipRecord &);

namespace EC
{
namespace Cutscene
{
template <class T> int __fastcall VectorContains(std::vector<T> *records, void *, const T *value);
template <class T> int __fastcall VectorIndexOf(std::vector<T> *records, void *, const T &value);
} // namespace Cutscene
} // namespace EC

// FUNCTION: 0x007CD350
void EC::Cutscene::Actor::ActionPlayAnimation::Reset()
{
    extendedGadApplied = false;
}

// From
// src/Conversation/0x007CD360_EC_Cutscene_Actor_ActionPlayAnimation_ResetAppliedGad.cpp
// FUNCTION: 0x007CD360
void EC::Cutscene::Actor::ActionPlayAnimation::ResetAppliedGad()
{
    __declspec(align(16)) Math::Vector4f zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    gad.v = *(__m128 *)&zero;
    const Math::VectorUA4f *u = Math::VectorUA4f::UnitW();
    appliedGadRotation.x = u->x;
    appliedGadRotation.y = u->y;
    appliedGadRotation.z = u->z;
    appliedGadRotation.w = u->w;
}

// From src/Conversation/0x007D3830_EC_Cutscene_VectorContains.cpp
// FUNCTION: 0x007D3830
template <> int __fastcall EC::Cutscene::VectorContains<float>(std::vector<float> *v, void *, const float *value)
{
    return std::find(v->begin(), v->end(), *value) != v->end();
}

// From src/Conversation/0x007D3910_EC_Cutscene_VectorIndexOf.cpp
// FUNCTION: 0x007D3910
template <>
int __fastcall EC::Cutscene::VectorIndexOf<EC::Cutscene::Actor::ClipRecord>(
    std::vector<EC::Cutscene::Actor::ClipRecord> *records, void *, const EC::Cutscene::Actor::ClipRecord &record)
{
    std::vector<Actor::ClipRecord>::iterator it = std::find(records->begin(), records->end(), record);
    if (it == records->end())
        return -1;
    return static_cast<int>(it - records->begin());
}
