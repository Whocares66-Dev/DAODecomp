#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x0054A2B0
void GraphicsStructures::Object::RemoveDependent(Dependency* dependency)
{
    dependency->OnDetached();
    dependents.RemoveValue(dependency);
}
