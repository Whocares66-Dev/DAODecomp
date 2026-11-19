namespace std {
template <class T> struct list {
    void push_back(const T& v);
};
}

class CutscenePlayer {
public:
    void* FindActorById(int id);
};

namespace EC {
namespace Cutscene {

struct ActorStandIn {
    char pad0[0x150];
    CutscenePlayer* player;
};

namespace Actor {

class ActionLinkToActor {
public:
    void CollectDependencies(std::list<void*>* actorList);
private:
    char pad0[0x10];
    ActorStandIn* actor;   // +0x10 (Action_data.actor)
    char pad1[0x14];
    int actorId;           // +0x28 (ActionLinkToActor_data.field_0x28)
};

// FUNCTION: 0x007D7210
void ActionLinkToActor::CollectDependencies(std::list<void*>* actorList)
{
    void* found = actor->player->FindActorById(actorId);
    if (found != 0) {
        actorList->push_back(found);
    }
}

}
}
}
