#include "../../include/EC/Cutscene/Actor/ActionSetGore.h"
#include "Gff4/StructReader.h"

class ScriptBackend;

class CAppearance {
public:
    void SetGore(float gore);

};

class CCCreature {
public:
    char pad0[0x7b0];
    CAppearance* appearance;
    bool ApplyGoreLevel(ScriptBackend* backend);

};

void SetModelGoreThreshold(void* model, float goreLevel);

struct TemplateBuf {
    int pad[4];
    ~TemplateBuf() {}
};

// From src/Conversation/0x007CFCA0_EC_Cutscene_Actor_ActionSetGore_Update.cpp
// FUNCTION: 0x007CFCA0
void EC::Cutscene::Actor::ActionSetGore::Update(float dt, float tLocal)
{
    CCCreature* creature = (CCCreature*)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0) {
        creature->appearance->SetGore(unk28);
        creature->ApplyGoreLevel((ScriptBackend*)creature->appearance);
        return;
    }
    void* entity = actor->GetEntity();
    if (entity != 0) {
        SetModelGoreThreshold(entity, unk28);
    }
}

// From src/Conversation/0x007CFD00_EC_Cutscene_Actor_ActionSetGore_Reset.cpp
// FUNCTION: 0x007CFD00
void EC::Cutscene::Actor::ActionSetGore::Reset()
{
    CCCreature* creature = (CCCreature*)actor->GetMappedCreature();
    if (creature != 0 && creature->appearance != 0) {
        creature->appearance->SetGore(0.0f);
        creature->ApplyGoreLevel((ScriptBackend*)creature->appearance);
        return;
    }
    void* entity = actor->GetEntity();
    if (entity != 0) {
        SetModelGoreThreshold(entity, 0.0f);
    }
}

// From src/Conversation/0x007DCA60_EC_Cutscene_Actor_ActionSetGore_ActionSetGore.cpp
// FUNCTION: 0x007DCA60
EC::Cutscene::Actor::ActionSetGore::ActionSetGore(void* gffStruct, void* actor)
    : Action(static_cast<Gff4::StructReader*>(gffStruct), static_cast<Actor*>(actor))
{
    TemplateBuf buf;
    float dflt = 0.0f;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x1676);
    unk28 = reader->ReadFloat(field, &dflt);
}
