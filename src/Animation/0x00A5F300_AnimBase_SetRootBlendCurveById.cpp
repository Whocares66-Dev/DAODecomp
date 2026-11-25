#include "AnimBase.h"
class GdaTables {
public:
    static void* __cdecl GetAnimName(int animId, bool* found);
};


// FUNCTION: 0x00A5F300
void AnimBase::SetRootBlendCurveById(int animId, void* curve, bool fadeIn)
{
    if (animId != 0) {
        bool found = false;
        void* name = GdaTables::GetAnimName(animId, &found);
        if (found) {
            void* tree = FindTreeNameForClip((const ECBase::ECString *)(name));
            if (tree != 0)
                SetBlendCurve(tree, curve, fadeIn, 0);
        }
    }
}
