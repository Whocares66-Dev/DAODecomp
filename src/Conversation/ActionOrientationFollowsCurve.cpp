#include "../../include/EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"

struct Vector3 { static float ToAngle(const EC::Cutscene::Actor::Position& v); };

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt, float tLocal)
{
    float angle = Vector3::ToAngle(this->actor->travelSlope);
    Quaternion q;
    this->actor->SetStageLocalOrientation((float*)Quaternion::FromYawPitchRoll(&q, angle, 0.0f, 0.0f), 1);
}

// FUNCTION: 0x007DCE10
EC::Cutscene::Actor::ActionOrientationFollowsCurve::ActionOrientationFollowsCurve(void* gffStruct, void* actor)
    : Action(static_cast<Gff4::StructReader*>(gffStruct), static_cast<Actor*>(actor))
{
}
