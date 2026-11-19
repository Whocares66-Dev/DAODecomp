// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ; score 4 from 1 reference problem: the vftable slot 0 (+0x4 of ??_7ActionCameraFOV) points at 0x007DCE30, which our build reaches via the compiler-generated implicit ActionCameraFOV scalar deleting destructor folded onto Action's. The checker wants the name EC::Cutscene::Actor::Action::`scalar deleting destructor' there. That is the address library's name for 0x007DCE30; I could not declare a ActionCameraFOV destructor without changing the bytes. Tried: Action dtor declared plain and inline (same result). NAME: 0x007DCE30 is fine as Action's deleting destructor; the ActionCameraFOV vftable reference is what the checker flags.
namespace EC {
namespace Cutscene {
class Actor {
public:
    class Action {
    public:
        Action(void* reader, void* actor);
        virtual ~Action() {}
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
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionCameraFOV : public Action {
    public:
        ActionCameraFOV(void* gffStruct, void* actor);
        virtual void Update(float dt, float tLocal);
    };
};
}
}

// FUNCTION: 0x007DACA0
EC::Cutscene::Actor::ActionCameraFOV::ActionCameraFOV(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
}
