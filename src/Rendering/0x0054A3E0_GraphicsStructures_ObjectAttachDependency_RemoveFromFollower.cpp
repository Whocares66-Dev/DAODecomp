#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054A3E0
void GraphicsStructures::ObjectAttachDependency::RemoveFromFollower()
{
    if (follower != 0) {
        follower->RemoveDependency(this);
    }
}
