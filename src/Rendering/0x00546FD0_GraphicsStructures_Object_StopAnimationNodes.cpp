#include "Animation/ModelAnimationTree.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Object.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)






// FUNCTION: 0x00546FD0
bool GraphicsStructures::Object::StopAnimationNodes(const void* treeName, const ECBase::ECDynArray<ECBase::ECString>* nodeNames)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(*(const ECBase::ECString*)treeName);
    if (tree != 0) {
        bool result = true;
        unsigned count = nodeNames->size();
        for (unsigned i = 0; i < count; ++i) {
            const ECBase::ECString& s = (*nodeNames)[i];
            bool ok = tree->StopNode((void *)(s.c_str()));
            result = result & ok;
        }
        return result;
    }
    return false;
}

