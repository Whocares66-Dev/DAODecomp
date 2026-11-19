// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ; the only issue is a reference-name complaint. The vftable slot +0 of ActionRotate (0x007DCE30) is the scalar deleting destructor the library names EC::Cutscene::Actor::Action::`scalar deleting destructor`, but the compiler emits an implicit ActionRotate deleting dtor there, which folds to the same address. NAME: 0x007DA970 needs no library change, but the checker wants the vftable slot-0 entry named Action's dtor; a class with no own dtor cannot express that without a fake name. Tried: ctor Action(gffStruct, actor) + vftable, matches bytes exactly. Single check run.
// Candidate for 0x007DA970 EC::Cutscene::Actor::ActionRotate::ActionRotate.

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
};

class ActionRotate : public Action {
public:
    ActionRotate(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
};
}
}
}

// FUNCTION: 0x007DA970
EC::Cutscene::Actor::ActionRotate::ActionRotate(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}
