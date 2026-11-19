// Candidate for 0x007DCA60 EC::Cutscene::Actor::ActionSetGore::ActionSetGore.
#include <windows.h>

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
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
    char pad4[0x24];
};
class ActionSetGore : public EC::Cutscene::Actor::Action {
public:
    ActionSetGore(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    float unk28;
};
}
}
}

struct TemplateBuf {
    int pad[4];
    ~TemplateBuf() {}
};

// FUNCTION: 0x007DCA60
EC::Cutscene::Actor::ActionSetGore::ActionSetGore(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    TemplateBuf buf;
    float dflt = 0.0f;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x1676);
    unk28 = reader->ReadFloat(field, &dflt);
}
