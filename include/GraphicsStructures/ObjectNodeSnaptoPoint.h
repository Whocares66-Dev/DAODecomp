#pragma once
#include "GraphicsStructures/ObjectNode.h"

#include <new>

namespace GraphicsStructures
{
class ObjectNodeSnaptoPoint : public ObjectNode
{
  public:
    ObjectNodeSnaptoPoint(void *owner, void *blueprint)
        : ObjectNode(static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint))
    {
    }
    virtual int GetKind() // returns 16 (0x005B0570)
    {
        return 16;
    }
    virtual void GetMemoryFootprint(int *size, int *shared);
    static void *Create(void *where, void *owner, void *blueprint);
};
} // namespace GraphicsStructures
