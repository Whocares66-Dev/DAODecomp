#pragma once

#include "SpawnVolume.h"

namespace GraphicsStructures
{
class SpawnVolumeSphere : public SpawnVolume
{
  public:
    SpawnVolumeSphere()
    {
    }
    SpawnVolumeSphere(float radius_) : radius(radius_)
    {
    }
    float radius;
    virtual void Sample(Vector3 *outPosition, Vector3 *outNormal, bool within, bool invertNormals,
                        bool normalsAsDirection);
};
} // namespace GraphicsStructures
