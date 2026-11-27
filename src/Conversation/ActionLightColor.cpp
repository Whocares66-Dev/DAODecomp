#include "EC/Cutscene/Actor/ActionLightColor.h"

// From
// src/Conversation/0x007D3580_EC_Cutscene_Actor_ActionLightColor_Update.cpp
// FUNCTION: 0x007D3580
void EC::Cutscene::Actor::ActionLightColor::Update(float dt, float tLocal) {
  float c0 = EvalCurve(0, tLocal);
  float c1 = EvalCurve(1, tLocal);
  float color[4];
  color[0] = c0;
  color[1] = c1;
  color[2] = EvalCurve(2, tLocal);
  color[3] = 1.0f;
  actor->SetLightColor(color);
}

// From
// src/Conversation/0x007DAD00_EC_Cutscene_Actor_ActionLightColor_ActionLightColor.cpp
// FUNCTION: 0x007DAD00
EC::Cutscene::Actor::ActionLightColor::ActionLightColor(void *gffStruct,
                                                        void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct),
                                  static_cast<Actor *>(actor)) {}
