#include "EC/Cutscene/Actor/ActionSetGore.h"
#include "Gff4/StructReader.h"

#include "CAppearance.h"
#include "CCCreature.h"

void SetModelGoreThreshold(void *model, float goreLevel);

struct TemplateBuf
{
    int pad[4];
    ~TemplateBuf()
    {
    }
};

// From
// src/Conversation/0x007DCA60_EC_Cutscene_Actor_ActionSetGore_ActionSetGore.cpp
// FUNCTION: 0x007DCA60
EC::Cutscene::Actor::ActionSetGore::ActionSetGore(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    TemplateBuf buf;
    float dflt = 0.0f;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x1676);
    unk28 = reader->ReadFloat(field, &dflt);
}
