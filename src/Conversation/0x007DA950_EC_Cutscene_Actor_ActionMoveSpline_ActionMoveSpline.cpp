// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: all 32 bytes match on first try (Action ctor call with (gffStruct, actor), vftable store, ret 8). Only remaining issue is a reference problem: the vftable slot 0 at +0x4 of ActionMoveSpline's vftable is 0x007DCE30, which the library names EC::Cutscene::Actor::Action::`scalar deleting destructor'. My implicit virtual deleting destructor for ActionMoveSpline is byte-identical, so it is likely ICF-folded onto Action's; the checker wants the name to be the base's, which I cannot declare truthfully for a derived class. Suspect: the address library's name for 0x7DCE30 is fine as folded code; the aux check may need a Stub:: name or a note. No fake names used.
// Candidate for 0x007DA950 EC::Cutscene::Actor::ActionMoveSpline::ActionMoveSpline.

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

class ActionMoveSpline : public Action {
public:
    ActionMoveSpline(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
};

}
}
}

// FUNCTION: 0x007DA950
EC::Cutscene::Actor::ActionMoveSpline::ActionMoveSpline(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}
