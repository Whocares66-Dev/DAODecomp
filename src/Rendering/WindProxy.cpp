#include "GraphicsStructures/SpeedTreeWorld/WindProxy.h"

class Vector3
{
  public:
    static bool NotEquals(const void *a, const void *b);
};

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

// From
// src/Rendering/0x0052E630_GraphicsStructures_SpeedTreeWorld_WindProxy_WindProxy.cpp
// FUNCTION: 0x0052E630
GraphicsStructures::SpeedTreeWorld::WindProxy::WindProxy(GraphicsStructures::SpeedTreeWorld *world, void *position)
{
    this->world = world;
    wind = 0;
    float *p = (float *)position;
    this->position[0] = p[0];
    this->position[1] = p[1];
    this->position[2] = p[2];
    fraction = (float)rand() / 32767.0;
}

// From
// src/Rendering/0x0052E680_GraphicsStructures_SpeedTreeWorld_WindProxy_SetPosition.cpp
// FUNCTION: 0x0052E680
void GraphicsStructures::SpeedTreeWorld::WindProxy::SetPosition(void *pos)
{
    if (Vector3::NotEquals(pos, &position[0]))
    {
        wind = world->GetWindByFraction(pos, fraction);
        *(__m128 *)&position[0] = *(__m128 *)pos;
    }
}
