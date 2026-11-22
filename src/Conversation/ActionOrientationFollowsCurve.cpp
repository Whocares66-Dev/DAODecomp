#include "../../include/EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt, float tLocal)
{
    float angle = Vector3::ToAngle(this->actor->travelSlope);
    Quaternion q;
    this->actor->SetStageLocalOrientation(Quaternion::FromYawPitchRoll(&q, angle, 0.0f, 0.0f), 1);
}

// FUNCTION: 0x007DCE10
EC::Cutscene::Actor::ActionOrientationFollowsCurve::ActionOrientationFollowsCurve(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
}
