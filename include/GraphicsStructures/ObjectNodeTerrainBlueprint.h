#pragma once

// GraphicsStructures::ObjectNodeTerrainBlueprint: an ObjectNodeBlueprint plus
// three wide strings at +0x130.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "ECBase/ECString.h"

namespace GraphicsStructures
{
class ObjectNodeTerrainBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsTerrain() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeBlueprint *GetTerrainBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    virtual ~ObjectNodeTerrainBlueprint();                  // 0x0058C4E0 (scalar deleting
                                                            // 0x0058C570)
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B22A0
    virtual ObjectNode *Instantiate(char **cursor, unsigned int *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord); // 0x005B2B90
    virtual unsigned GetNodeSize();                                        // 0x005B1E80
    ObjectNodeTerrainBlueprint();                                          // 0x0058C460

    ECBase::ECString name0; // +0x130
    ECBase::ECString name1; // +0x14C
    ECBase::ECString name2; // +0x168
};
} // namespace GraphicsStructures
