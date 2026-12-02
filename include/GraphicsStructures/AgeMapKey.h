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
    AgeMapKey(const AgeMapKey &other)
        : percentLifeElapsed(other.percentLifeElapsed), inverseGapFromPrevious(other.inverseGapFromPrevious),
          color(other.color), scaleX(other.scaleX), scaleY(other.scaleY)
    {
    }
};
} // namespace GraphicsStructures
