#pragma once
// GraphicsStructures::ObjectNodeEmitterTargetBlueprint: an ObjectNodeBlueprint
// with no members of its own; overrides slots 0-3, 23 and 38.
#include "GraphicsStructures/ObjectNodeBlueprint.h"

namespace GraphicsStructures
{
class ObjectNodeEmitterTargetBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsEmitterTarget()
    {
        return true;
    } // slot 23: the class test (Stub::ReturnTrue 0x004137C0)
    virtual ObjectNodeBlueprint *GetEmitterTargetBlueprint()
    {
        return this;
    } // slot 38: the class cast (Stub::ReturnThis 0x0079AF30)
    virtual ~ObjectNodeEmitterTargetBlueprint()
    {
    } // Scalar deleting destructor at 0x0058C050.
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B0AA0
    virtual ObjectNode *Instantiate(char **cursor, void *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    int *readerWord); // 0x005B0B80
    virtual unsigned GetNodeSize();                   // 0x005B0A90
};
} // namespace GraphicsStructures
