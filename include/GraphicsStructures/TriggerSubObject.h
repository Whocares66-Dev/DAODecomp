#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Math/AABB.h"
#include "GraphicsStructures/Array.h"
struct Vector3f;

namespace GraphicsStructures
{
struct TriggerSubObject : public Graphics::IMemoryFootprint
{
  public:
    TriggerSubObject(const Vector3f *srcPoints, const Vector3f *srcCorners, unsigned int pointCount,
                     unsigned int cornerCount);
    virtual ~TriggerSubObject() throw();
    virtual void GetMemoryFootprint(int *systemBytes, int *otherBytes);
    Array<Vector3f> triangleCorners;
    Array<Vector3f> points;
    Math::AABB collision;
};
} // namespace GraphicsStructures
