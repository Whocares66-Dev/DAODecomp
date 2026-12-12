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
    virtual void Sample(Math::Vector4f *outPosition, Math::Vector4f *outNormal, bool within, bool invertNormals,
                        bool normalsAsDirection);
};
} // namespace GraphicsStructures
