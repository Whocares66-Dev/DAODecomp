#include "ECBase/ECString.h"

namespace EC { namespace Cutscene { class Actor; } }
#include "EC/Cutscene/Actor/Action.h"

// FUNCTION: 0x007D0360
EC::Cutscene::Actor* CutscenePlayer::FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time)
{
    float best = 0.0f;
    EC::Cutscene::Actor* result = 0;
    for (unsigned i = 0; i < actors.size(); ++i) {
        EC::Cutscene::Actor* actor = actors[i];
        if (actor) {
            for (unsigned j = 0; j < actor->actions.size(); ++j) {
                EC::Cutscene::Actor::Action* action = actor->actions[j];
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
