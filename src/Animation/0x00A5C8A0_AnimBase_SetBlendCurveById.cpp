#include "AnimBase.h"
class GdaTables {
public:
    static void* GetAnimName(unsigned int animId, bool* found);
};


// FUNCTION: 0x00A5C8A0
bool AnimBase::SetBlendCurveById(unsigned int animId, void* curve, bool fadeIn, void* extra)
{
    bool found = false;
    if (animId == 0) {
        return false;
    }
    void* name = GdaTables::GetAnimName(animId, &found);
    if (found) {
        found = SetBlendCurve(name, curve, fadeIn, extra);
    }
    return found;
}
