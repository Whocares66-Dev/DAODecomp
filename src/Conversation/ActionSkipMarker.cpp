#include "../../include/EC/Cutscene/Actor/ActionSkipMarker.h"

#include <algorithm>
#include <functional>

// From src/Conversation/0x007DCC60_EC_Cutscene_Actor_ActionSkipMarker_ActionSkipMarker.cpp
// FUNCTION: 0x007DCC60
EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker(void* gffStruct, Actor* actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader*>(gffStruct), actor)
{
    if (actor->player->firstSkipTime == 0.0f || actor->player->firstSkipTime > start) {
        actor->player->skipTimes.push_back(start);
        std::vector<float>& keys = actor->player->skipTimes;
        std::sort(keys.begin(), keys.end(), std::less<float>());
    }
}
