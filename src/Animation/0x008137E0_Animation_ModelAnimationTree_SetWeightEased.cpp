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

// FUNCTION: 0x008137E0
bool ModelAnimationTree::SetWeightEased(void* name, float target, float blend)
{
    int idx = FindNode(name);
    WeightTween* tw = 0;
    if (idx != -1) {
        Entry* e;
        if ((unsigned)idx < entries.size()) e = VC8VectorFirst(entries) + idx;
        else e = (Entry*)&ECBase::ECDynArray<Entry>::s_default;
        if (e) tw = &e->tween;
    }
    if (!tw) return false;
    tw->SetEased(target, blend);
    return true;
}
