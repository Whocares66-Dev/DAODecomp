#include "Animation/ModelAnimationTree.h"
#include "GraphicsStructures/Object.h"




namespace GraphicsStructures {
struct WStringStub {
    int unk0;
    int buf[4];
    int unk14;
    int cap;
};
}

// FUNCTION: 0x005470E0
bool GraphicsStructures::Object::SetAnimationNodeWeightEased(const void* treeName, const void* nodeName, float weight, float second)
{
    Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree != 0) {
        const WStringStub* s = (const WStringStub*)nodeName;
        const void* name;
        if ((unsigned int)s->cap >= 8) {
            name = (const void*)s->buf[0];
        } else {
            name = (const void*)&s->buf[0];
        }
        return tree->SetWeightEased((void *)(name), weight, second);
    }
    return false;
}
