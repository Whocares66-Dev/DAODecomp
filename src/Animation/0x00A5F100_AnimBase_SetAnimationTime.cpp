#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x00A5F100
bool AnimBase::SetAnimationTime(void* clip, float t, void* tree, int flag)
{
    bool result = false;
    Graphics::IBaseObject* src = modelLods->currentModel;
    if (src != 0) {
        Graphics::IAnimatable* player = src->AsAnimatable();
        if (player != 0) {
            Multithreading::ScopedLock lock(&mutex, true);
            void* tr = tree;
            if (tr == 0 || !treeNames.Contains(*static_cast<ECBase::ECString*>(tr))) {
                tr = FindTreeNameForClip(static_cast<ECBase::ECString*>(clip));
            }
            if (tr != 0) {
                result = player->SeekAnimationNode(tr, clip, t, flag);
            }
        }
    }
    return result;
}
