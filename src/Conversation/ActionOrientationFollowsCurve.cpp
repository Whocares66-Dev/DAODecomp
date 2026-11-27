#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt,
                                                                float tLocal) {
  float angle = Vector3::ToAngle(
      reinterpret_cast<const Vector3 &>(this->actor->travelSlope));
  this->actor->SetStageLocalOrientation(
      Quaternion::FromYawPitchRoll(angle, 0.0f, 0.0f), 1);
}

// FUNCTION: 0x007DCE10
EC::Cutscene::Actor::ActionOrientationFollowsCurve::
    ActionOrientationFollowsCurve(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct),
             static_cast<Actor *>(actor)) {}
