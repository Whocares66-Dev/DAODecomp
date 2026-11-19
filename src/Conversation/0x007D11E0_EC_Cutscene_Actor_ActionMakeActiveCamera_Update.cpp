namespace EC {
namespace Cutscene {
namespace Actor {
class Actor;

class Action {
public:
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    unsigned short pad0E;
    Actor* actor;
    bool firstFrame;
    int curves[4];
};

class ActionMakeActiveCamera : public Action {
public:
    virtual void Update(float dt, float tLocal);
    int field_0x28;
};
}
}
}

class CutscenePlayer {
public:
    __declspec(noinline) void* FindActorById(int id);
    int pad0[4];
    EC::Cutscene::Actor::Actor** actorsBegin;
    EC::Cutscene::Actor::Actor** actorsEnd;
    int pad18[(0x1d8 - 0x18) / 4];
    void* field_0x1d8;
};

namespace EC {
namespace Cutscene {
namespace Actor {
class Actor {
public:
    int id;
    int pad4[(0x150 - 4) / 4];
    ::CutscenePlayer* player;
};
}
}
}

void* CutscenePlayer::FindActorById(int id)
{
    pad0[0] = id;
    return 0;
}

// FUNCTION: 0x007D11E0
void EC::Cutscene::Actor::ActionMakeActiveCamera::Update(float dt, float tLocal)
{
    if (this->field_0x28 != -1) {
        this->actor->player->field_0x1d8 = this->actor->player->FindActorById(this->field_0x28);
    }
}
