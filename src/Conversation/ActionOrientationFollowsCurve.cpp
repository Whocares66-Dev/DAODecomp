#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"

// FUNCTION: 0x007DCE10
EC::Cutscene::Actor::ActionOrientationFollowsCurve::ActionOrientationFollowsCurve(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
}
