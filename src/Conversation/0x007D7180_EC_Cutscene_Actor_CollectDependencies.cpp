#include "EC/Cutscene/Actor/Action.h"

namespace std {
template<class T> class list {
public:
    void push_back(const T& value);
};
}

class CutscenePlayerLookup : public CutscenePlayer {
public:
    EC::Cutscene::Actor* FindActorById(int id);
};

namespace EC { namespace Cutscene {
class ActorDependencies : public Actor {
public:
    char pad[0x518 - sizeof(Actor)];
    ECBase::ECDynArray<Action*> actions;
    void CollectDependencies(void* list);
};
} }

// FUNCTION: 0x007D7180
void EC::Cutscene::ActorDependencies::CollectDependencies(void* list)
{
    int& cameraTarget = pad0[0x80 / sizeof(int)];
    if (cameraTarget != -1) {
        Actor* a = static_cast<CutscenePlayerLookup*>(player)->FindActorById(cameraTarget);
        if (a != 0) {
            ((std::list<Actor*>*)list)->push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i) {
        actions.std::vector<Action*>::operator[](i)->CollectDependencies(list);
    }
}
