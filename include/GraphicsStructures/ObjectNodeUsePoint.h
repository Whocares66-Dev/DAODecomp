#pragma once
#include "GraphicsStructures/ObjectNode.h"
namespace GraphicsStructures
{
class ObjectNodeUsePoint : public ObjectNode
{
  public:
    ObjectNodeUsePoint(void *owner, void *blueprint)
        : ObjectNode(static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint))
    {
    }
    virtual int GetKind();
    virtual void GetMemoryFootprint(int *size, int *shared);
    static void *Create(void *where, void *owner, void *blueprint);
};
} // namespace GraphicsStructures
