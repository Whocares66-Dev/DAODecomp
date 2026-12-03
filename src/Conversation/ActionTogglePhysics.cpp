#include "EC/Cutscene/Actor/ActionTogglePhysics.h"

// From
// src/Conversation/0x007DC9D0_EC_Cutscene_Actor_ActionTogglePhysics_ActionTogglePhysics.cpp
// FUNCTION: 0x007DC9D0
EC::Cutscene::Actor::ActionTogglePhysics::ActionTogglePhysics(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    unsigned char defaultValue = 0;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    Gff4::TemplateView view;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x1644);
    unsigned char v = reader->ReadByte(field, (unsigned char *)&defaultValue);
    this->field_0x28 = (v != 0);
}
