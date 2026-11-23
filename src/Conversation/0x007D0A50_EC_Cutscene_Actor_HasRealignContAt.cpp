#include "EC/Cutscene/Actor/Action.h"

namespace {
typedef EC::Cutscene::Actor::Action Action;
typedef ECBase::ECDynArray<Action*> ActionArray;

__forceinline unsigned int actionCount(const ActionArray& items) {
    if (!items._Myfirst)
        return 0;
    return static_cast<unsigned int>(items._Mylast - items._Myfirst);
}

__forceinline Action*& checkedElement(ActionArray& items, unsigned int i) {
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
    unsigned int i = 0;
    for (;;) {
        if (i >= actionCount(actions))
            return false;
        if (actionAt(actions, i)->type == 0x1c) {
            Action* action = actionAt(actions, i);
            if (reinterpret_cast<unsigned char*>(action)[0x31] &&
                action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}
