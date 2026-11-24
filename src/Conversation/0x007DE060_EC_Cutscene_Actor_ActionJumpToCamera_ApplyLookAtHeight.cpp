#include "ECBase/ECString.h"
#include <xmmintrin.h>

namespace EC { namespace Cutscene { class Actor; } }

#include "EC/Cutscene/Actor/Action.h"

// The loop condition's size() is an out-of-line call (0x008714C0) and the element reads are ECDynArray's operator[]
// inline: VC8 runs out of inline budget in this function and calls size() out of line by itself, so no out-of-line
// specialization is declared (one would also take the operator's own size() out of line).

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
        Actor* found = action->actor->player->FindActorJumpedToPlaceAt(secondaryPlaces[i], action->start);
        if (found != 0) {
            total = action->GetGroundDelta(&secondaryPlaces[i]) + total;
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
    __declspec(align(16)) Math::Vector4f delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    *(__m128*)&field_0x50 = _mm_add_ps(current, *(__m128*)&delta);
}
