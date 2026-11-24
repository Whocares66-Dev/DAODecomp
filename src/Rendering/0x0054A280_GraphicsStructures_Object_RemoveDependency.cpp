#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x0054A280
void GraphicsStructures::Object::RemoveDependency(Dependency* dependency)
{
    dependency->OnDetached();
    dependencies.RemoveValue(dependency);
}
