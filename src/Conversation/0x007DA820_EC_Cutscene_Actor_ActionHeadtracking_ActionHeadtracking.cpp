// Candidate for 0x007DA820 EC::Cutscene::Actor::ActionHeadtracking::ActionHeadtracking

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
    unsigned int ReadDword(void* field, unsigned int* defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    Action(Gff4::StructReader* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
private:
    char pad0[0x24];
};

class ActionHeadtracking : public Action {
public:
    ActionHeadtracking(Gff4::StructReader* reader, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void WantsSubsteps();
private:
    unsigned int field_0x28;
    float field_0x2C;
    bool field_0x30;
    bool field_0x31;
    float field_0x34;
};
}
}
}

// FUNCTION: 0x007DA820
EC::Cutscene::Actor::ActionHeadtracking::ActionHeadtracking(Gff4::StructReader* reader, void* actor)
    : EC::Cutscene::Actor::Action(reader, actor)
{
    int buf[4];
    union { float f; unsigned int u; unsigned char c; } slot;
    slot.f = 1.0f;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x15f5);
    this->field_0x2C = reader->ReadFloat(field, &slot.f);
    slot.u = 0xffffffff;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x15f4);
    this->field_0x28 = reader->ReadDword(field, &slot.u);
    slot.c = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x15fc);
    unsigned char b0 = reader->ReadByte(field, &slot.c);
    this->field_0x30 = b0 != 0;
    slot.c = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x15fd);
    unsigned char b1 = reader->ReadByte(field, &slot.c);
    this->field_0x34 = 0.0f;
    this->field_0x31 = b1 != 0;
}
