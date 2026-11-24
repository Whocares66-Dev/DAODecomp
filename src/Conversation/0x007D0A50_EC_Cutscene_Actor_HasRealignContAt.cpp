#include "EC/Cutscene/Actor/Action.h"

namespace {
typedef EC::Cutscene::Actor::Action Action;
}

// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time) {
    unsigned int i = 0;
    for (;;) {
        if (i >= actions.size())
            return false;
        if (actions[i]->type == 0x1c) {
            Action* action = actions[i];
            if (reinterpret_cast<unsigned char*>(action)[0x31] &&
                action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}
