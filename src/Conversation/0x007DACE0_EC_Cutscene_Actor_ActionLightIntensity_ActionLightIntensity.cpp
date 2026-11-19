// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4, 1 reference problem). Only remaining issue is a NAME: the ActionLightIntensity vftable slot 0 (0x007DCE30) is labelled EC::Cutscene::Actor::Action::`scalar deleting destructor'; the derived class's implicit/declared destructor is folded with it (identical code), so my declared ~ActionLightIntensity is reported as "names differ". Cannot be declared as Action's compiler-generated dtor truthfully. NAME: 0x007DCE30 library name for the dtor may be a folding artifact; the ActionLightIntensity dtor (implicit) is the honest owner. Ctor/call/vftable store all match.
// Candidate for 0x007DACE0 EC::Cutscene::Actor::ActionLightIntensity::ActionLightIntensity.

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
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    void* actor;
    bool firstFrame;
    void* curves[4];
};

class ActionLightIntensity : public Action {
public:
    ActionLightIntensity(void* gffStruct, void* actor);
    virtual ~ActionLightIntensity() {}
    virtual void Update(float dt, float tLocal);
};
}
}
}

// FUNCTION: 0x007DACE0
EC::Cutscene::Actor::ActionLightIntensity::ActionLightIntensity(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}
