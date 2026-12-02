#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Math/Matrix4x4f.h"

class AttachDependency
{
  public:
    virtual ~AttachDependency()
    {
    }
};

namespace GraphicsStructures
{
class AttachDependency
{
  public:
    virtual ~AttachDependency();
};
} // namespace GraphicsStructures

// From
// src/Rendering/0x0057B820_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp

// From
// src/Rendering/0x005B3020_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp
// FUNCTION: 0x005B3020
void *__cdecl GraphicsStructures::ObjectNodeCrust::Create(void *memory, void *a, void *b)
{
    return new (memory) GraphicsStructures::ObjectNodeCrust((Object *)a, (ObjectNodeBlueprint *)b);
}
