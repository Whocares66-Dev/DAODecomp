namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual ~FacialAnimationManager();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(void* s);
    static FacialAnimationManager* Get();
};
}

namespace EC {
namespace Cutscene {
class FacialAnimationPlayer {
public:
    virtual ~FacialAnimationPlayer();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(int a, bool b);
    virtual void Slot8();
};

class ActorPlayer {
public:
    char pad0[0x119];
    unsigned char playedThrough;
    char pad1[0x1b4 - 0x11a];
    unsigned char skipped;
};

class Actor {
public:
    FacialAnimationPlayer* GetFacialAnimationPlayer();

    class Action {
    public:
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual void WantsSubsteps();
        virtual void OnBind();

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        Actor* actor;
        int firstFrame;
        void* curves[4];
    };

    char pad0[0x150 - 0x28 + 0x28];
    ActorPlayer* player;

    class ActionAnimateFace : public Action {
    public:
        virtual ~ActionAnimateFace();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void vf18();

        std::wstring wsA;
        std::wstring wsB;
        unsigned char field_0x60;
        char pad1[0x70 - 0x61];
        std::wstring wsC;
    };
};
}
}

// FUNCTION: 0x007D98D0
EC::Cutscene::Actor::ActionAnimateFace::~ActionAnimateFace()
{
    EC::Cutscene::FacialAnimationPlayer* p = actor->GetFacialAnimationPlayer();
    if (p != 0) {
        p->Slot7(0, actor->player->playedThrough == false);
        if (actor->player->skipped != false) {
            p->Slot8();
        }
    }
    FacialAnimation::FacialAnimationManager* m = FacialAnimation::FacialAnimationManager::Get();
    m->Slot9(&wsA);
    field_0x60 = 0;
}
