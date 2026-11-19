// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (all 32 bytes match, score 4 from 1 reference problem). Remaining issue: the vftable's slot 0 for ActionLightRadius is the inherited Action scalar deleting destructor (0x007dce30) in the original, but my build gets a compiler-generated implicit deleting destructor for ActionLightRadius, which the checker wants named Action::`scalar deleting destructor'. Not nameable in source without faking a name. ActionLightRadius should declare no destructor of its own (it doesn't). Suspect nothing else; the code is ctor(gffStruct, actor): Action(gffStruct, actor) then vftable store. Consider whether the original class has no implicit dtor at all (e.g. Action's virtual dtor inherited directly). Declared: Action with virtual dtor and 9 virtuals; ActionLightRadius with Update only.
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

class ActionLightRadius : public Action {
public:
    ActionLightRadius(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
};

}
}
}

// FUNCTION: 0x007DACC0
EC::Cutscene::Actor::ActionLightRadius::ActionLightRadius(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
}
