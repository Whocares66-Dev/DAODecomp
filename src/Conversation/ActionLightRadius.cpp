#include "EC/Cutscene/Actor/ActionLightRadius.h"

// From
// src/Conversation/0x007D3520_EC_Cutscene_Actor_ActionLightRadius_Update.cpp
// FUNCTION: 0x007D3520
void EC::Cutscene::Actor::ActionLightRadius::Update(float dt, float tLocal) {
  this->actor->SetLightRadius(this->EvalCurve(0, tLocal));
}

// From
// src/Conversation/0x007DACC0_EC_Cutscene_Actor_ActionLightRadius_ActionLightRadius.cpp
// FUNCTION: 0x007DACC0
EC::Cutscene::Actor::ActionLightRadius::ActionLightRadius(void *gffStruct,
                                                          void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct),
                                  static_cast<Actor *>(actor)) {}
