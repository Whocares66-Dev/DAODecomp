namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetClothPhysics(unsigned char on);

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
        float EvalCurve(int curveIndex, float tLocal);
        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionTogglePhysics : public Action {
    public:
        virtual void Update(float dt, float tLocal);
        unsigned char field_0x28;
    };
};
}
}

// FUNCTION: 0x007CFC90
void EC::Cutscene::Actor::ActionTogglePhysics::Update(float dt, float tLocal)
{
    this->actor->SetClothPhysics(this->field_0x28);
}
