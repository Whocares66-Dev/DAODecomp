namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned int ReadDword(void* field, unsigned int* out);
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
    void* actor;
    bool firstFrame;
    int curves[4];
};

class ActionMakeActiveCamera : public Action {
public:
    ActionMakeActiveCamera(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    int field_0x28;
};
}
}
}

struct TemplateViewHolder {
    int pad[4];
    ~TemplateViewHolder() {}
};

// FUNCTION: 0x007DC940
EC::Cutscene::Actor::ActionMakeActiveCamera::ActionMakeActiveCamera(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    TemplateViewHolder buf;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    actor = (void*)0xffffffff;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x15ea);
    this->field_0x28 = reader->ReadDword(field, (unsigned int*)&actor);
}
