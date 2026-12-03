#include "GraphicsStructures/SpeedTreeWorld/WindProxy.h"
#include "Math/Vector3.h"

// From
// src/Rendering/0x0052D0E0_GraphicsStructures_SpeedTreeWorld_WindProxy_UpdateWind.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x0052D0E0
void SpeedTreeWorld::WindProxy::UpdateWind()
{
    wind = world->GetWindByFraction(&position[0], fraction);
}

} // namespace GraphicsStructures
