// Candidate for 0x00A5F2A0 AnimBase::SetRootWeightById.

#include "AnimBase.h"
class GdaTables {
public:
    static void* GetAnimName(int animId, bool* found);
};


// FUNCTION: 0x00A5F2A0
void AnimBase::SetRootWeightById(int animId, float weight, float blend)
{
    if (animId != 0) {
        bool found = false;
        void* name = GdaTables::GetAnimName(animId, &found);
        if (found) {
            void* tree = FindTreeNameForClip((const ECBase::ECString *)(name));
            if (tree != 0) {
                SetWeight(tree, weight, blend, 0);
            }
        }
    }
}
