#include <intrin.h>
#include <string.h>
#include "GraphicsStructures/TriggerSubObject.h"

inline Math::CollisionObject::~CollisionObject() {}

namespace ECBase {
template <class T> class ECDynArray {
public:
  T *At(unsigned int index);
};
} // namespace ECBase

__forceinline void LoadVector3(Math::Vector4f &v, const void *p) {
  if (!p)
    memset((void *)&v, 0, 12);
  else
    memcpy((void *)&v, p, 12);
}

// From
// src/Rendering/0x00543750_GraphicsStructures_TriggerSubObject_TriggerSubObject.cpp
// FUNCTION: 0x00543750
GraphicsStructures::TriggerSubObject::TriggerSubObject(const void *srcPoints,
                                                       const void *srcCorners,
                                                       unsigned int pointCount,
                                                       unsigned int cornerCount)
    : triangleCorners(0), points(0) {
  triangleCorners.SetSize(cornerCount);
  points.SetSize(pointCount);
  for (int i = 0; i < (int)cornerCount; ++i) {
    Math::Vector4f v;
    LoadVector3(v, &((const Math::Vector4f *)srcCorners)[i]);
    *reinterpret_cast<__m128 *>(
        ((ECBase::ECDynArray<Math::Vector4f> *)&triangleCorners)->At(i)) =
        *reinterpret_cast<const __m128 *>(&v);
  }
  for (int i = 0; i < (int)pointCount; ++i) {
    Math::Vector4f v;
    LoadVector3(v, &((const Math::Vector4f *)srcPoints)[i]);
    *reinterpret_cast<__m128 *>(
        ((ECBase::ECDynArray<Math::Vector4f> *)&points)->At(i)) =
        *reinterpret_cast<const __m128 *>(&v);
  }
  collision.SetFromPoints(const_cast<void *>(srcPoints), 0x10, pointCount);
}

// From
// src/Rendering/0x005438E0_GraphicsStructures_TriggerSubObject_TriggerSubObject.cpp
// FUNCTION: 0x005438E0
GraphicsStructures::TriggerSubObject::~TriggerSubObject() throw() {
  _ReadWriteBarrier();
}

// From
// src/Rendering/0x00543D90_GraphicsStructures_TriggerSubObject_GetMemoryFootprint.cpp
// FUNCTION: 0x00543D90
void GraphicsStructures::TriggerSubObject::GetMemoryFootprint(int *systemBytes,
                                                              int *otherBytes) {
  *systemBytes = 0;
  *otherBytes = 0;
  *systemBytes += 0x160;
  *systemBytes = (points.size + triangleCorners.size) * 0x10 + *systemBytes;
}
