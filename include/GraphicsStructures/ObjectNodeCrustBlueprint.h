#pragma once

// GraphicsStructures::ObjectNodeCrustBlueprint, from the exe: an
// ObjectNodeBlueprint whose table adds GetHookID (slot 41, 0x0058C5C0) and
// InstantiateHook (slot 42, 0x005B3180); its hook id is at +0x130.
#include "GraphicsStructures/ObjectNodeBlueprint.h"

namespace GraphicsStructures
{
class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsCrust()
    {
        return true;
    } // slot 20: the class test (folded return true 0x004137C0)
    virtual ObjectNodeBlueprint *GetCrustBlueprint()
    {
        return this;
    } // slot 35: the class cast (folded return this 0x0079AF30)
    virtual ~ObjectNodeCrustBlueprint()
    {
    } // 0x0058C5D0
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B2FE0
    virtual ObjectNode *Instantiate(char **cursor, unsigned int *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord); // 0x005B3080
    virtual unsigned GetNodeSize();                                        // 0x005B0A90
    virtual int GetTreeSize(Object *crustTarget);                          // 0x005B2F80
    virtual int GetHookID();                                               // slot 41, 0x0058C5C0
    virtual ObjectNode *InstantiateHook(char **cursor, unsigned int *auxiliary, Object *owner, Object *target,
                                        ObjectBlueprint *objectBlueprint,
                                        Graphics::GraphicsDriver *driver); // slot 42, 0x005B3180
    int hookId;                                                        // +0x130
    // inline in ModelHierarchyReader::ReadCrustBlueprint 0x00591460: no hook yet
    ObjectNodeCrustBlueprint() : hookId(-1)
    {
    }
};
} // namespace GraphicsStructures
