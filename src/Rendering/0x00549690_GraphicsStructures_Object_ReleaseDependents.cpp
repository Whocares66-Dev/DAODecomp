#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"

// FUNCTION: 0x00549690
void GraphicsStructures::Object::ReleaseDependents()
{
    Dependency** it = dependents.Begin();
    while (it != dependents.End()) {
        (*it)->OnDetached();
        (*it)->Forget();
        ++it;
    }
}