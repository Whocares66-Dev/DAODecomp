#pragma once

#include <xmmintrin.h>
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    Action(void* reader, void* actor);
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
    void* actor;
    bool firstFrame;
    void* curves[4];
};
}
}
}

namespace EC {
namespace Cutscene {
namespace Actor {
struct __declspec(align(16)) FogVector {
    union { __m128 value; struct { float x,y,z,w; }; };
    FogVector() { x=0.0f; y=0.0f; z=0.0f; }
};
class ActionSetFog : public EC::Cutscene::Actor::Action {
public:
    virtual void Update(float dt, float tLocal);  // override slot 1, matched, 0x007CE6F0
    virtual void Reset();  // override slot 2, matched, 0x007CD3F0
    ActionSetFog(void* gffStruct, void* actor);
    unsigned char field_0x28;  // +0x28 own, 2 files
    char pad_0029[0x7];  // +0x29 unproven
    FogVector fog;
    float field_0x40;  // +0x40 own, 2 files
    float field_0x44;  // +0x44 own, 2 files
    float field_0x48;  // +0x48 own, 2 files
};
}
}
}
