#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x00549740
void GraphicsStructures::Object::RebindDependents()
{
    Dependency** it = dependents.Begin();
    while (it != dependents.End()) {
        (*it)->SetTarget(this);
        (*it)->OnAttached();
        ++it;
    }
}