#include "EC/Cutscene/Actor/ActionTogglePhysics.h"

// From
// src/Conversation/0x007CFC90_EC_Cutscene_Actor_ActionTogglePhysics_Update.cpp
// FUNCTION: 0x007CFC90
void EC::Cutscene::Actor::ActionTogglePhysics::Update(float dt, float tLocal) {
  this->actor->SetClothPhysics(this->field_0x28);
}

// From
// src/Conversation/0x007DC9D0_EC_Cutscene_Actor_ActionTogglePhysics_ActionTogglePhysics.cpp
// FUNCTION: 0x007DC9D0
EC::Cutscene::Actor::ActionTogglePhysics::ActionTogglePhysics(void *gffStruct,
                                                              void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct),
             static_cast<Actor *>(actor)) {
  unsigned char defaultValue = 0;
  Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
  int view[4];
  void *field = ((Gff4::TemplateView *)reader->GetTemplateView(view))
                    ->FindFieldById(0x1644);
  unsigned char v = reader->ReadByte(field, (unsigned char *)&defaultValue);
  this->field_0x28 = (v != 0);
}
