#pragma once
#include "GraphicsStructures/ObjectNode.h"

#include <new>

namespace GraphicsStructures
{
class ObjectNodeSnaptoPoint : public ObjectNode
{
  public:
    ObjectNodeSnaptoPoint(Object *owner, ObjectNodeBlueprint *blueprint) : ObjectNode(owner, blueprint)
    {
    }
    virtual int GetKind() // returns 16 (0x005B0570)
    {
        return 16;
    }
    virtual void GetMemoryFootprint(int *size, int *shared);
    static ObjectNodeSnaptoPoint *Create(void *where, Object *owner, ObjectNodeBlueprint *blueprint);
};
} // namespace GraphicsStructures
