#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00547210
float GraphicsStructures::Object::GetClipLength(ECBase::ECString* name, const void* param)
{
    ECBase::ECString* treeName = (ECBase::ECString*)param;
    float result = -1.0f;
    if (treeName->size() != 0) {
        Animation::ModelAnimationTree* tree = FindAnimationTree(*treeName);
        if (tree != 0) {
            result = tree->GetClipLength((void*)name->c_str());
        }
        return result;
    }
    unsigned int i = 0;
    while (i < animationTrees.InlineSize()) {
        if (result != -1.0f) return result;
        Animation::ModelAnimationTree* t = animationTrees[i];
        result = t->GetClipLength((void*)name->c_str());
        ++i;
    }
    return result;
}