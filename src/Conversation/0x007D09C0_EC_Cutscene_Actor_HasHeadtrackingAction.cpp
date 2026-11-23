#include "EC/Cutscene/Actor/Action.h"

// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid) {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.size(); ++i) {
            if (actions[i]->type == 0x1c) hasHeadtrackingAction = true;
        }
        if (player->state == 3) headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}
