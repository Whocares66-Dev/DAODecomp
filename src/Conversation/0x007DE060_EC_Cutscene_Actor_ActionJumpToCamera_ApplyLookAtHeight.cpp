// ECString includes the STL vector alongside the cutscene header's recovered vector.
#define vector StlVector
#include "ECBase/ECString.h"
#undef vector
#include <xmmintrin.h>

namespace EC { namespace Cutscene { class Actor; } }

// Complete the member declarations missing from the shared cutscene header.
#define stageOrientation stageOrientation; EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString&, float)
#define SnapToWalkmesh(...) SnapToWalkmesh(__VA_ARGS__); float GetHeight(); class ActionJumpToCamera
#include "EC/Cutscene/Actor/Action.h"
#undef SnapToWalkmesh
#undef stageOrientation

template<> unsigned int std::vector<ECBase::ECString>::size() const;

static __forceinline ECBase::ECString& PlaceAt(ECBase::ECDynArray<ECBase::ECString>& places, unsigned i)
{
    ECBase::ECString* volatile& first = places._Myfirst;
    ECBase::ECString* begin = first;
    unsigned count = begin ? (unsigned)(places._Mylast - begin) : 0;
    if (i < count) return first[i];
    return places.s_default;
}

class EC::Cutscene::Actor::ActionJumpToCamera : public EC::Cutscene::Actor::Action {
public:
    void ApplyLookAtHeight(ECBase::ECString& primaryPlace, ECBase::ECDynArray<ECBase::ECString>& secondaryPlaces, int* lookingAtType);
    char pad28[0x50 - 0x28];
    float field_0x50;
    float field_0x54;
    float field_0x58;
    float field_0x5C;
};

// FUNCTION: 0x007DE060
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtHeight(ECBase::ECString& primaryPlace, ECBase::ECDynArray<ECBase::ECString>& secondaryPlaces, int* lookingAtType)
{
    float total = 0.0f;
    unsigned int count = 0;
    Actor* primaryActor = actor->player->FindActorJumpedToPlaceAt(primaryPlace, start);
    if (primaryActor != 0) {
        total = (float)((double)this->GetGroundDelta(&primaryPlace) + 0.0);
        if (*lookingAtType == 1) {
            total = (float)((double)primaryActor->GetHeight() - 1.75 + total);
        }
        count = 1;
    }
    for (unsigned i = 0; i < secondaryPlaces.size(); ++i) {
        ActionJumpToCamera* action = this;
        Actor* found = action->actor->player->FindActorJumpedToPlaceAt(PlaceAt(secondaryPlaces, i), action->start);
        if (found != 0) {
            total = action->GetGroundDelta(&PlaceAt(secondaryPlaces, i)) + total;
            if (*lookingAtType == 1) {
                total = (float)((double)found->GetHeight() - 1.75 + total);
            }
            count = count + 1;
        }
    }
    float avg = total;
    if (count > 0) {
        avg = total / (float)(unsigned int)count;
    }
    __m128 current = *(__m128*)&field_0x50;
    __declspec(align(16)) Vec4 delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    *(__m128*)&field_0x50 = _mm_add_ps(current, *(__m128*)&delta);
}
