#pragma once

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetLightRadius(float radius);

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
        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionLightRadius : public Action {
    public:
        ActionLightRadius(void* gffStruct, void* actor);
        virtual void Update(float dt, float tLocal);
    };
};
}
}
