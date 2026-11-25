#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054DCA0
void GraphicsStructures::Object::AddDependent(Dependency* dependency)
{
    dependents.push_back(dependency);
}
