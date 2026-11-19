namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetLightIntensity(float intensity);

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

    class ActionLightIntensity : public Action {
    public:
        virtual ~ActionLightIntensity() {}
        virtual void Update(float dt, float tLocal);
    };
};
}
}

// FUNCTION: 0x007D3550
void EC::Cutscene::Actor::ActionLightIntensity::Update(float dt, float tLocal)
{
    this->actor->SetLightIntensity(this->EvalCurve(0, tLocal));
}
