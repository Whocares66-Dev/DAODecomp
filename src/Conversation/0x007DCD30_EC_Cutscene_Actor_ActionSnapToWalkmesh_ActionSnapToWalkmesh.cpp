// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: 0 bytes differ, all 32 bytes match. Only issue is 1 reference problem: vftable slot 0 (+0x4 of ??_7ActionSnapToWalkmesh) points at 0x007dce30, which the library names EC::Cutscene::Actor::Action::`scalar deleting destructor'; my implicit ActionSnapToWalkmesh scalar deleting dtor folds to that address. NAME: 0x007dce30 library name for the slot is Action's dtor, which is consistent with the folding, so the derived-class name cannot be declared without faking. Possibly a library naming issue for the ActionSnapToWalkmesh vtable slot 0.
// Candidate for 0x007DCD30 EC::Cutscene::Actor::ActionSnapToWalkmesh::ActionSnapToWalkmesh.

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
};

class ActionSnapToWalkmesh : public Action {
public:
    ActionSnapToWalkmesh(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
};
}
}
}

// FUNCTION: 0x007DCD30
EC::Cutscene::Actor::ActionSnapToWalkmesh::ActionSnapToWalkmesh(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}
