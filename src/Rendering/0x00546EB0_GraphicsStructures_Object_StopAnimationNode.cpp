#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00546EB0
bool GraphicsStructures::Object::StopAnimationNode(const void* treeName, const ECBase::ECString& nodeName)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree != 0) {
        tree->StopNode((void*)nodeName.c_str());
    }
    return false;
}