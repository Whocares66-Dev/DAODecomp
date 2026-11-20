// Candidate for 0x007DCC60 EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker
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

class ActionSkipMarker : public Action {
public:
    ActionSkipMarker(void* gffStruct, CutsceneOwner* actor);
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

// FUNCTION: 0x007DCC60
EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker(void* gffStruct, CutsceneOwner* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    if (actor->track->f8 == 0.0f || actor->track->f8 > start) {
        actor->track->keys.push_back(start);
        std::vector<float>& keys = actor->track->keys;
        std::sort(keys.begin(), keys.end(), std::less<float>());
    }
}
