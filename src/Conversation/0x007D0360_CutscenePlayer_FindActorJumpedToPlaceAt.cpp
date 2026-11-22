#include "ECBase/ECString.h"

namespace EC { namespace Cutscene { class Actor; } }
// Keep the Action header's legacy vector separate from the VC8 STL.
#define vector CutsceneActionVector
// Complete the partial owner layouts after their verified members.
#define stageOrientation stageOrientation; char padC0[0x1c8 - 0xc0]; ECBase::ECDynArray<EC::Cutscene::Actor*> actors; EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time)
#define player player; char pad154[0x518 - 0x154]; ECBase::ECDynArray<Action*> actions
#include "EC/Cutscene/Actor/Action.h"
#undef player
#undef stageOrientation
#undef vector

template<class T>
__forceinline unsigned ArraySize(const ECBase::ECDynArray<T>& array)
{
    if (!array._Myfirst) return 0;
    return array._Mylast - array._Myfirst;
}

template<class T>
__forceinline T& ArrayElement(ECBase::ECDynArray<T>& array, unsigned index)
{
    if (index < ArraySize(array)) {
        if (!(index < ArraySize(array))) _invalid_parameter_noinfo();
        return array._Myfirst[index];
    }
    return ECBase::ECDynArray<T>::s_default;
}

// FUNCTION: 0x007D0360
EC::Cutscene::Actor* CutscenePlayer::FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time)
{
    float best = 0.0f;
    EC::Cutscene::Actor* result = 0;
    for (unsigned i = 0; i < ArraySize(actors); ++i) {
        EC::Cutscene::Actor* actor = ArrayElement(actors, i);
        if (actor) {
            for (unsigned j = 0; j < ArraySize(actor->actions); ++j) {
                EC::Cutscene::Actor::Action* action = ArrayElement(actor->actions, j);
                if (action->type == 0x19 &&
                    ((ECBase::ECString*)(action + 1))->operator==(tag) &&
                    time >= action->start && action->stop >= best) {
                    best = action->stop;
                    result = actor;
                }
            }
        }
    }
    return result;
}
