#include "AnimBase.h"
class GdaTables {
public:
    static void* GetAnimName(unsigned int animId, bool* found);
};


// FUNCTION: 0x00A5C840
bool AnimBase::SetWeightById(unsigned int animId, float weight, float blendTime, void* extra)
{
    bool found = false;
    if (animId == 0) {
        return false;
    }
    void* name = GdaTables::GetAnimName(animId, &found);
    if (found) {
        found = SetWeight(name, weight, blendTime, extra);
    }
    return found;
}
