#pragma once
#include "GraphicsStructures/ObjectNode.h"

#include <new>

namespace GraphicsStructures {
class ObjectNodeSnaptoPoint : public ObjectNode {
public:
  ObjectNodeSnaptoPoint(void *owner, void *blueprint)
      : ObjectNode(static_cast<Object *>(owner),
                   static_cast<ObjectNodeBlueprint *>(blueprint)) {}
  virtual void GetMemoryFootprint(int *size, int *shared);
  static void *Create(void *where, void *owner, void *blueprint);
};
} // namespace GraphicsStructures
