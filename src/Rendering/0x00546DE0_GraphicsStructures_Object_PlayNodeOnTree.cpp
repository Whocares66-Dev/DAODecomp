#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00546DE0
bool GraphicsStructures::Object::PlayNodeOnTree(Animation::ModelAnimationTree* tree, const ECBase::ECString* nodeName, float speed, float startTime)
{
    return tree->PlayNode((void*)nodeName->c_str(), speed, startTime);
}