#include "Animation/ModelAnimationTree.h"
#include "GraphicsStructures/Object.h"




// FUNCTION: 0x00547170
bool GraphicsStructures::Object::SetAnimationNodeNotifyTime(const void* treeName, const void* nodeName, float time)
{
    bool result = false;
    Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree != 0) {
        const unsigned int* s = (const unsigned int*)nodeName;
        const void* str;
        if (s[6] >= 8)
            str = (const void*)s[1];
        else
            str = (const void*)(s + 1);
        result = tree->SetNotifyTime((void *)(str), time);
    }
    return result;
}
