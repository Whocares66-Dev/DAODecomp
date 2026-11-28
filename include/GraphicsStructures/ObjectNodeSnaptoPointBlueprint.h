#pragma once
// GraphicsStructures::ObjectNodeSnaptoPointBlueprint: an ObjectNodeBlueprint
// with no members of its own; overrides slots 0-3.
#include "GraphicsStructures/ObjectNodeBlueprint.h"

namespace GraphicsStructures
{
class ObjectNodeSnaptoPointBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsSnaptoPoint()
    {
        return true;
    } // slot 22: the class test (Stub::ReturnTrue 0x004137C0)
    virtual ObjectNodeBlueprint *GetSnaptoPointBlueprint()
    {
        return this;
    } // slot 37: the class cast (Stub::ReturnThis 0x0079AF30)
    virtual ~ObjectNodeSnaptoPointBlueprint()
    {
    } // 0x0058BFF0
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B0590
    virtual ObjectNode *Instantiate(char **cursor, void *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    int *readerWord); // 0x005B0800
    virtual unsigned GetNodeSize();                   // 0x005B0580
};
} // namespace GraphicsStructures
