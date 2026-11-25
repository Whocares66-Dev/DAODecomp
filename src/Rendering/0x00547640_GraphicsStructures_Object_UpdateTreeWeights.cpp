#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00547640
void GraphicsStructures::Object::UpdateTreeWeights()
{
    unsigned int i = 0;
    while (i < animationTrees.InlineSize()) {
        animationTrees[i]->UpdateWeights();
        ++i;
    }
}