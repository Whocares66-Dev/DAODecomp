#include "EC/Cutscene/Actor/ActionLightIntensity.h"

// From
// src/Conversation/0x007D3550_EC_Cutscene_Actor_ActionLightIntensity_Update.cpp
// FUNCTION: 0x007D3550
void EC::Cutscene::Actor::ActionLightIntensity::Update(float dt, float tLocal)
{
    this->actor->SetLightIntensity(this->EvalCurve(0, tLocal));
}

// From
// src/Conversation/0x007DACE0_EC_Cutscene_Actor_ActionLightIntensity_ActionLightIntensity.cpp
// FUNCTION: 0x007DCE30 EC::Cutscene::Actor::ActionLightIntensity::`scalar deleting destructor'
// FUNCTION: 0x007DACE0
EC::Cutscene::Actor::ActionLightIntensity::ActionLightIntensity(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}
