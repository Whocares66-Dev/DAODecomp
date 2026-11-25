#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"
#include "GdaTables.h"

// FUNCTION: 0x00A5E940
bool AnimBase::IsAnimationLooping(unsigned int animId) {
    bool result = false;
    unsigned char found;
    if (modelLods->currentModel) {
        unsigned int id = animId;
        found = 0;
        ECBase::ECString* clip = GdaTables::GetAnimName(id, &found);
        if (found) {
            Graphics::IAnimatable* obj = modelLods->currentModel->AsAnimatable();
            if (obj) {
                void* tree = FindTreeNameForClip(clip);
                if (tree) result = obj->IsAnimationNodeLooping(clip, tree);
                else { if (GdaTables::AnimTypeHasFlag(id, 1) == 1) result = true; else result = false; }
            }
        }
    } else {
        if (GdaTables::AnimTypeHasFlag(animId, 1) == 1) result = true; else result = false;
    }
    return result;
}
