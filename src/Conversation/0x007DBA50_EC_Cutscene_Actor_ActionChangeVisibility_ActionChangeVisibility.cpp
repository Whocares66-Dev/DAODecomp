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
namespace Actor {
class Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void vf3();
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
    void* actor;
    bool firstFrame;
    int curves0, curves1, curves2, curves3;
};

class ActionChangeVisibility : public Action {
public:
    ActionChangeVisibility(void* gffStruct, void* actor);
    virtual ~ActionChangeVisibility();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    bool visible;
};
}
}
}

// FUNCTION: 0x007DBA50
EC::Cutscene::Actor::ActionChangeVisibility::ActionChangeVisibility(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    int buf[4];
    unsigned int dflt = 0;
    *(unsigned char*)&actor = 0;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x1630);
    unsigned char v = reader->ReadByte(field, (unsigned char*)&actor);
    this->visible = v != 0;
}
