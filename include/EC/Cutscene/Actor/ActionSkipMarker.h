#pragma once

#include <vector>
#include <algorithm>
#include <functional>

struct CutsceneTrack;

struct CutsceneOwner;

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
    char pad18[3];
    std::vector<void*> curves;
};
}
}
}

struct CutsceneTrack {
    char pad0[8];
    float f8;
    char pad1[0x184];
    std::vector<float> keys;   // at +0x190
};

struct CutsceneOwner {
    char pad0[0x150];
    CutsceneTrack* track;
};

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionSkipMarker : public EC::Cutscene::Actor::Action {
public:
    ActionSkipMarker(void* gffStruct, CutsceneOwner* actor);
};
}
}
}
