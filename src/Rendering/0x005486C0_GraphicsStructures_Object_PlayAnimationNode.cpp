#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x005486C0
bool GraphicsStructures::Object::PlayAnimationNode(void* treeName, void* nodeName, float speed, float startTime)
{
    unsigned int idx = FindAnimationTreeIndex((ECBase::ECString*)treeName);
    if (idx != 0xffffffff) {
        Animation::ModelAnimationTree* tree = animationTrees[idx];
        if (tree != 0)
            return PlayNodeOnTree(tree, (ECBase::ECString*)nodeName, speed, startTime);
    }
    return false;
}