#include "EC/Cutscene/Actor/ActionCameraFOV.h"

// From src/Conversation/0x007D3500_EC_Cutscene_Actor_ActionCameraFOV_Update.cpp
// FUNCTION: 0x007D3500
void EC::Cutscene::Actor::ActionCameraFOV::Update(float dt, float tLocal) {
  this->actor->fov = this->EvalCurve(0, tLocal);
}

// From
// src/Conversation/0x007DACA0_EC_Cutscene_Actor_ActionCameraFOV_ActionCameraFOV.cpp
// FUNCTION: 0x007DACA0
EC::Cutscene::Actor::ActionCameraFOV::ActionCameraFOV(void *gffStruct,
                                                      void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct),
             static_cast<Actor *>(actor)) {}
