#pragma once

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetLightColor(float* color);
    class Action {
    public:
        Action(void* reader, void* actor);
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
        char pad0[0xc];
        Actor* actor;
        char pad14[0x14];
    };
    class ActionLightColor : public Action {
    public:
        ActionLightColor(void* gffStruct, void* actor);
        virtual ~ActionLightColor() {}
        virtual void Update(float dt, float tLocal);
    };
};
}
}
