// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4, 1 reference problem). Ctor shape matches exactly: Action(gffStruct, actor) base call, then vftable store, ret 8. Remaining issue is only a NAME: the vftable slot 0 at 0x007DCE30 is the derived class's implicit scalar deleting destructor, which the library names EC::Cutscene::Actor::Action::`scalar deleting destructor'. Declaring it as ActionOrientationFollowsCurve's (with an explicit virtual ~ActionOrientationFollowsCurve() {}) is the truthful name; the library name looks wrong. NAME: 0x007DCE30 library name Action::`scalar deleting destructor' cannot be right because the derived vftable at 0xB235AC points to it. Also: Action's dtor slot 0 has no stub name; fine.
// Candidate for 0x007DCE10 EC::Cutscene::Actor::ActionOrientationFollowsCurve::ActionOrientationFollowsCurve.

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
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float start;      // +0x4
    float stop;       // +0x8
    unsigned char type;      // +0xC
    unsigned char category;  // +0xD
    char pad0[2];
    void* actor;      // +0x10
    bool firstFrame;  // +0x14
    char pad1[3];
    void* curves[4];  // +0x18 std::vector stand-in
};

class ActionOrientationFollowsCurve : public Action {
public:
    ActionOrientationFollowsCurve(void* gffStruct, void* actor);
    virtual ~ActionOrientationFollowsCurve() {}
    virtual void Update(float dt, float tLocal);
};

}
}
}

using namespace EC::Cutscene::Actor;

// FUNCTION: 0x007DCE10
ActionOrientationFollowsCurve::ActionOrientationFollowsCurve(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
}
