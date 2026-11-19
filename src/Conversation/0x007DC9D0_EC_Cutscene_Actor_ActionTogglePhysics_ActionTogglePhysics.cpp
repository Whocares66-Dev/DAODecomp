namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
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
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionTogglePhysics : public Action {
    public:
        ActionTogglePhysics(void* gffStruct, void* actor);
        virtual void Update(float dt, float tLocal);
        unsigned char field_0x28;
    };
};
}
}

// FUNCTION: 0x007DC9D0
EC::Cutscene::Actor::ActionTogglePhysics::ActionTogglePhysics(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    unsigned char defaultValue = 0;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    int view[4];
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(view))->FindFieldById(0x1644);
    unsigned char v = reader->ReadByte(field, (unsigned char*)&defaultValue);
    this->field_0x28 = (v != 0);
}
