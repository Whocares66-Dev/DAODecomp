namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetLightColor(float* color);
    class Action {
    public:
        virtual ~Action() {}
        float EvalCurve(int curveIndex, float tLocal);
        char pad0[0xc];
        Actor* actor;
    };
    class ActionLightColor : public Action {
    public:
        virtual void Update(float dt, float tLocal);
    };
};
}
}

// FUNCTION: 0x007D3580
void EC::Cutscene::Actor::ActionLightColor::Update(float dt, float tLocal)
{
    float c0 = EvalCurve(0, tLocal);
    float c1 = EvalCurve(1, tLocal);
    float color[4];
    color[0] = c0;
    color[1] = c1;
    color[2] = EvalCurve(2, tLocal);
    color[3] = 1.0f;
    actor->SetLightColor(color);
}
