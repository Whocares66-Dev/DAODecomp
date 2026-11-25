// Candidate for 0x0054D4A0 GraphicsStructures::Object::RemoveAllAnimationTrees. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
class ModelAnimationTree;
}

#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Object.h"




// FUNCTION: 0x0054D4A0
void GraphicsStructures::Object::RemoveAllAnimationTrees()
{
    animationTrees.DeleteAll(false);
}
