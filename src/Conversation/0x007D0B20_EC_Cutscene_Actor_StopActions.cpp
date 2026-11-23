#include "EC/Cutscene/Actor/Action.h"

// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0; while (i < actions.size()) { actions[i]->Stop(); ++i; }
}
