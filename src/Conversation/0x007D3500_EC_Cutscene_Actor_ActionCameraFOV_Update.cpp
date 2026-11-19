namespace EC {
namespace Cutscene {
class Actor {
public:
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

    class ActionCameraFOV : public Action {
    public:
        virtual void Update(float dt, float tLocal);
    };

    char pad0[0x64];
    float fov;
};
}
}

// FUNCTION: 0x007D3500
void EC::Cutscene::Actor::ActionCameraFOV::Update(float dt, float tLocal)
{
    this->actor->fov = this->EvalCurve(0, tLocal);
}
