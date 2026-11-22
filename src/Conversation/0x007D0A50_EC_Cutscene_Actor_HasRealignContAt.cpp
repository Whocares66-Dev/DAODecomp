// Action.h exposes the leading Actor fields. Add the missing member declaration
// beside the existing one while preserving the header's layout.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); bool HasRealignContAt(float time)
#include "EC/Cutscene/Actor/Action.h"
#undef SnapToWalkmesh

namespace {
typedef EC::Cutscene::Actor::Action Action;
typedef ECBase::ECDynArray<Action*> ActionArray;

struct ActorStorage : EC::Cutscene::Actor {
    char pad154[0x518 - sizeof(EC::Cutscene::Actor)];
    ActionArray actions;
};

__forceinline unsigned int actionCount(const std::vector<Action*>& items) {
    if (!items._Myfirst)
        return 0;
    return static_cast<unsigned int>(items._Mylast - items._Myfirst);
}

__forceinline Action*& checkedElement(std::vector<Action*>& items, unsigned int i) {
    if (!(i < actionCount(items)))
        _invalid_parameter_noinfo();
    return items._Myfirst[i];
}

__forceinline Action*& actionAt(ActionArray& actions, unsigned int i) {
    if (i < actionCount(actions))
        return checkedElement(actions, i);
    return ActionArray::s_default;
}
}

// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time) {
    ActorStorage* actor = static_cast<ActorStorage*>(this);
    unsigned int i = 0;
    for (;;) {
        if (i >= actionCount(actor->actions))
            return false;
        if (actionAt(actor->actions, i)->type == 0x1c) {
            Action* action = actionAt(actor->actions, i);
            if (reinterpret_cast<unsigned char*>(action)[0x31] &&
                action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}
