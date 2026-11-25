class GdaTables {
public:
    static void* GetAnimName(int animId, bool* found);
};

#include "AnimBase.h"


// FUNCTION: 0x00A5F980
int AnimBase::GetAnimationTimeById(int animId)
{
    int result = 0;
    if (animId != 0) {
        bool found = false;
        void* name = GdaTables::GetAnimName(animId, &found);
        if (found) {
            result = GetAnimationTime(name);
        }
    }
    return result;
}
