// Complete the Actor members absent from the shared Action header.
#define player player; int unk154, unk158; bool hasHeadtrackingAction; bool headtrackingCacheValid; char pad15E[0x518-0x15E]; ECBase::ECDynArray<Action*> actions; bool HasHeadtrackingAction()
#include "EC/Cutscene/Actor/Action.h"
#undef player

namespace EC { namespace Cutscene {
class CutscenePlayer {
public:
    int pad0[0x94/4];
    int state;
};
}}
// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid) {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.size(); ++i) {
            if (actions[i]->type == 0x1c) hasHeadtrackingAction = true;
        }
        if (((EC::Cutscene::CutscenePlayer*)player)->state == 3) headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}
