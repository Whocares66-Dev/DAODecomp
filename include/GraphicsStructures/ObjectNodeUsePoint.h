#pragma once
#include "GraphicsStructures/ObjectNode.h"
namespace GraphicsStructures
{
class ObjectNodeUsePoint : public ObjectNode
{
  public:
    ObjectNodeUsePoint(Object *owner, ObjectNodeBlueprint *blueprint) : ObjectNode(owner, blueprint)
    {
    }
    virtual int GetKind();
    virtual void GetMemoryFootprint(int *size, int *shared);
    static ObjectNodeUsePoint *Create(void *where, Object *owner, ObjectNodeBlueprint *blueprint);
};
} // namespace GraphicsStructures
