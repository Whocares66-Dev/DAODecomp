#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00547910
bool GraphicsStructures::Object::HasAnimationTrees()
{
    int count = animationTrees.RawFirst() == 0 ? 0 : (int)(animationTrees.RawLast() - animationTrees.RawFirst());
    return (unsigned)count > 0;
}
