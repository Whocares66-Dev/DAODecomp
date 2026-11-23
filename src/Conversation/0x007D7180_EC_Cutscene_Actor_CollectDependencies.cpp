#include "EC/Cutscene/Actor/Action.h"

#include <list>

template<> void std::list<EC::Cutscene::Actor*>::push_back(EC::Cutscene::Actor* const&);

// FUNCTION: 0x007D7180
void EC::Cutscene::Actor::CollectDependencies(void* list)
{
    if (cameraTarget != -1) {
        Actor* a = player->FindActorById(cameraTarget);
        if (a != 0) {
            ((std::list<Actor*>*)list)->push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i) {
        actions[i]->CollectDependencies(list);
    }
}
