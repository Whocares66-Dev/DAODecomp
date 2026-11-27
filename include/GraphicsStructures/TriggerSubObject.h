#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Math/AABB.h"
#include "GraphicsStructures/Array.h"

namespace GraphicsStructures {
struct TriggerSubObject : public Graphics::IMemoryFootprint {
public:
  TriggerSubObject(const void *srcPoints, const void *srcCorners,
                   unsigned int pointCount, unsigned int cornerCount);
  virtual ~TriggerSubObject() throw();
  virtual void GetMemoryFootprint(int *systemBytes, int *otherBytes);
  Array<Math::Vector4f> triangleCorners;
  Array<Math::Vector4f> points;
  Math::AABB collision;
};
} // namespace GraphicsStructures
