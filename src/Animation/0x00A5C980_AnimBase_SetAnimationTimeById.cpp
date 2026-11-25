// Candidate for 0x00A5C980 AnimBase::SetAnimationTimeById.

#include "AnimBase.h"
class GdaTables {
public:
    static void* GetAnimName(int animId, bool* found);
};


// FUNCTION: 0x00A5C980
bool AnimBase::SetAnimationTimeById(int animId, float time)
{
    bool found = false;
    if (animId == 0)
        return false;
    void* clip = GdaTables::GetAnimName(animId, &found);
    bool result = found;
    if (result)
        result = SetAnimationTime(clip, time, 0, 0);
    return result;
}
