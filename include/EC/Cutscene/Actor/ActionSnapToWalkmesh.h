#pragma once

#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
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

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
    };

    class ActionSnapToWalkmesh : public Action {
    public:
        char pad14[0x14];
        ActionSnapToWalkmesh(void* gffStruct, void* actor);
        virtual void Update(float dt, float tLocal);
    };

    Vec4 GetPosition();
    float* GetStageLocalPosition(float* out);
    void SetStagePlace(const Vec4* localPosition, int flag);
    bool SnapToWalkmesh(float* position);

    int pad0[0x90 / 4];
    Vec4 basePosition;
};
}
}



