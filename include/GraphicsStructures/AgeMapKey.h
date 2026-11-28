#pragma once
#include "Math/PointUA4f.h"
namespace GraphicsStructures
{
class AgeMapKey
{
  public:
    float percentLifeElapsed;
    float inverseGapFromPrevious;
    Math::PointUA4f color;
    float scaleX;
    float scaleY;
    AgeMapKey();
};
} // namespace GraphicsStructures
