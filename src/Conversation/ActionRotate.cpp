#include "EC/Cutscene/Actor/ActionRotate.h"

// From src/Conversation/0x007D3460_EC_Cutscene_Actor_ActionRotate_Update.cpp
// FUNCTION: 0x007D3460
void EC::Cutscene::Actor::ActionRotate::Update(float dt, float tLocal) {
  float yaw = EvalCurve(0, tLocal);
  float pitch = EvalCurve(1, tLocal);
  float roll = EvalCurve(2, tLocal);
  Quaternion r;
  actor->SetStageLocalOrientation(
      *Quaternion::Multiply(&r, actor->originOri,
                            Quaternion::FromYawPitchRoll(yaw, pitch, roll)),
      1);
}

// From
// src/Conversation/0x007DA970_EC_Cutscene_Actor_ActionRotate_ActionRotate.cpp
// FUNCTION: 0x007DA970
EC::Cutscene::Actor::ActionRotate::ActionRotate(void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct),
                                  static_cast<Actor *>(actor)) {}
