#pragma once
namespace Graphics { class GraphicsDriver; }
namespace Graphics
{
class MemoryFootprintTally;
}
// GraphicsStructures::ObjectNodeEmitterGroupBlueprint: an ObjectNodeBlueprint
// (0x130) plus one wide string. Size 0x150: ReadEmitterGroupBlueprint's
// operator new takes 0x150 (push 0x150 at 0x005910B5) before the constructor
// 0x005B3260.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include <string>
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GraphicsStructures
{
class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsEmitterGroup() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeBlueprint *GetEmitterGroupBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *collector) // folded no-op (ret 4) 0x00455850
    {
    }
    ObjectNodeEmitterGroupBlueprint();                      // 0x005B3260
    virtual ~ObjectNodeEmitterGroupBlueprint();             // 0x005B33E0 (scalar deleting),
                                                            // body 0x005B32C0
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B3340
    virtual ObjectNode *Instantiate(char **cursor, void *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord);       // 0x005B34B0
    virtual unsigned GetNodeSize();                         // 0x005B3330
    virtual void AttachToObject(Object *a1, GraphicsStructures::ObjectNode *groupNode); // slot 6, 0x005B3400
    static void *__cdecl ConstructNode(void *memory, GraphicsStructures::Object *a,
                                       GraphicsStructures::ObjectNodeBlueprint *b); // 0x005B3380

    ECBase::ECString name2; // +0x130
    char pad_014C[0x4];     // +0x14C to the end, nothing proves a field
};
} // namespace GraphicsStructures
typedef char
    ObjectNodeEmitterGroupBlueprint_size[sizeof(GraphicsStructures::ObjectNodeEmitterGroupBlueprint) == 0x150 ? 1 : -1];
typedef char ObjectNodeEmitterGroupBlueprint_o130
    [offsetof(GraphicsStructures::ObjectNodeEmitterGroupBlueprint, name2) == 0x130 ? 1 : -1];
