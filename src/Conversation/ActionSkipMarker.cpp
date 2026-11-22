#include "../../include/EC/Cutscene/Actor/ActionSkipMarker.h"

// From src/Conversation/0x007DCC60_EC_Cutscene_Actor_ActionSkipMarker_ActionSkipMarker.cpp
// FUNCTION: 0x007DCC60
EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker(void* gffStruct, CutsceneOwner* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    if (actor->track->f8 == 0.0f || actor->track->f8 > start) {
        actor->track->keys.push_back(start);
        std::vector<float>& keys = actor->track->keys;
        std::sort(keys.begin(), keys.end(), std::less<float>());
    }
}
