#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00547090
bool GraphicsStructures::Object::SetAnimationNodeWeight(const void* treeName, const ECBase::ECString& nodeName, float weight, float second)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree != 0) {
        return tree->SetWeight((void*)nodeName.c_str(), weight, second);
    }
    return false;
}