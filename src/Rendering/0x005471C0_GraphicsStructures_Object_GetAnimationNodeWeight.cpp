#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x005471C0
float GraphicsStructures::Object::GetAnimationNodeWeight(const void* treeName, const ECBase::ECString& nodeName)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree) {
        return tree->GetWeightByName(nodeName.c_str());
    }
    return 0.0f;
}