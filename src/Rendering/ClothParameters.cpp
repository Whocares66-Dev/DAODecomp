#include "GraphicsStructures/CSpeedTreeWind/ClothParameters.h"
#include "Math/Vector3f.h"
#include "Math/Vector3.h"

// FUNCTION: 0x00A55E30
GraphicsStructures::CSpeedTreeWind::ClothParameters::ClothParameters()
{
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;
    values[4] = 0.0f;
    values[5] = 0.0f;
    values[6] = 0.0f;
    values[7] = 0.0f;
    values[8] = 0.0f;
    values[9] = 0.0f;
    const Vector3f &z = Vector3f::Zero();
    direction.x = z.x;
    direction.y = z.y;
    direction.z = z.z;
}
