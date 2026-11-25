#include "Animation/ModelAnimationTree.h"
#include "GraphicsStructures/Object.h"




// FUNCTION: 0x00546F00
bool GraphicsStructures::Object::SetAnimationNodeSpeed(const void* treeName, const void* nodeName, float speed)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree != 0) {
        const char* name = *(unsigned int*)((char*)nodeName + 0x18) >= 8
            ? *(const char**)((char*)nodeName + 4)
            : (const char*)nodeName + 4;
        return tree->SetSpeed((void *)(name), speed);
    }
    return false;
}
