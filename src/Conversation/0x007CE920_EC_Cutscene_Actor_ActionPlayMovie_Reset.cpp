// Stand-ins. The class EC::Cutscene::Actor collides with the namespace of the
// same name in this file, so the actor object is declared as ActorBody.

struct PlayerBody {
    char pad0[0x94];
    int state;
};

struct ActorBody {
    char pad0[0x150];
    PlayerBody* player;
};

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual bool WantsSubsteps();
    virtual void OnBind();
    char pad0[0x10 - 0x4];
    ActorBody* actor;
    char pad1[0x28 - 0x14];
};

class ActionPlayMovie : public Action {
public:
    virtual ~ActionPlayMovie();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void vf18();
};
}
}
}

class MovieSubsystem {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

class GraphicsDevice {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual MovieSubsystem* GetMovieSubsystem();
};

extern GraphicsDevice* g_graphics;

// FUNCTION: 0x007CE920
void EC::Cutscene::Actor::ActionPlayMovie::Reset()
{
    if (actor->player->state != 5) {
        Stop();
        MovieSubsystem* m = g_graphics->GetMovieSubsystem();
        m->vf28();
    }
}
