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
    virtual void Slot7(int a, int b);
};

class Actor {
public:
    FacialAnimationPlayer* GetFacialAnimationPlayer();

    class ActionAnimateFace {
    public:
        virtual ~ActionAnimateFace();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        Actor* actor;
        char pad0[0x60 - 0x14];
        unsigned char field_0x60;
    };
};
}
}

// FUNCTION: 0x007CE960
void EC::Cutscene::Actor::ActionAnimateFace::Stop()
{
    EC::Cutscene::FacialAnimationPlayer* p = actor->GetFacialAnimationPlayer();
    if (p != 0) {
        p->Slot7(1, 1);
    }
    field_0x60 = 0;
}
