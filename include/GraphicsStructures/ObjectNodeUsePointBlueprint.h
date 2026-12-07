#pragma once
namespace Graphics { class GraphicsDriver; }
// GraphicsStructures::ObjectNodeUsePointBlueprint: an ObjectNodeBlueprint with
// no members of its own; overrides slots 0-3.
#include "GraphicsStructures/ObjectNodeBlueprint.h"

namespace GraphicsStructures
{
class ObjectNodeUsePointBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsUsePoint()
    {
        return true;
    } // slot 21: the class test (folded return true 0x004137C0)
    virtual ObjectNodeBlueprint *GetUsePointBlueprint()
    {
        return this;
    } // slot 36: the class cast (folded return this 0x0079AF30)
    virtual ~ObjectNodeUsePointBlueprint()
    {
    } // 0x0058BFC0
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B0590
    virtual ObjectNode *Instantiate(char **cursor, void *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord); // 0x005B0720
    virtual unsigned GetNodeSize();                   // 0x005B0580
};
} // namespace GraphicsStructures
