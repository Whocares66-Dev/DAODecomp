#include "Animation/ModelAnimationTree.h"
#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
#include "Animation/WeightTween.h"  // verified class header (tools/adopt.py)


namespace Animation {
class IModelAnimationTree {
public:
};

}

using namespace Animation;

// FUNCTION: 0x00813860
bool ModelAnimationTree::SetWeightCurve(void* node, void* curve, bool fadeIn)
{
    int idx = FindNode(node);
    Entry* e = idx == -1 ? 0 : ((unsigned)idx < entries.size() ? VC8VectorFirst(entries) + idx : (Entry*)&ECBase::ECDynArray<Entry>::s_default);
    WeightTween* tw = e ? (WeightTween*)((char*)e + 8) : 0;
    if (!tw) return false;
    tw->SetCurve(curve, fadeIn);
    return true;
}
