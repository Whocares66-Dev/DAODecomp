#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00548730
bool GraphicsStructures::Object::PlayAnimationNodes(ECBase::ECString* treeName, ECBase::ECDynArray<ECBase::ECString>* nodeNames, float speed, float startTime)
{
    int index = FindAnimationTreeIndex(treeName);
    bool result = false;
    if (index != -1) {
        Animation::ModelAnimationTree* tree = animationTrees[index];
        ECBase::ECDynArray<ECBase::ECString>* names = nodeNames;
        result = names->InlineSize() != 0 && tree != 0;
        if (tree != 0) {
            unsigned n = names->InlineSize();
            for (unsigned i = 0; i < n; ++i) {
                ECBase::ECString* nodeName = &(*names)[i];
                bool r = PlayNodeOnTree(tree, nodeName, speed, startTime);
                result = result & r;
            }
        }
    }
    return result;
}