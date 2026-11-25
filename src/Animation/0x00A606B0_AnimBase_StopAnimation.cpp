#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"
#include "GdaTables.h"

// FUNCTION: 0x00A606B0
bool AnimBase::StopAnimation(ECBase::ECString& clip, const ECBase::ECString* tree)
{
    Graphics::IBaseObject* model;
    bool result = false;
    if (rootMotion.clip != 0) {
        ECBase::ECString* name = GdaTables::GetAnimNameOrEmpty(rootMotion.clip->id);
        if (clip == *name) {
            rootMotion.Reset();
        }
    }
    AnimModelLods* __restrict lods = modelLods;
    model = lods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* m = model->AsAnimatable();
        if (m != 0) {
            if (tree == 0 || tree->size() == 0) {
                tree = (const ECBase::ECString*)FindTreeNameForClip(&clip);
            }
            if (tree != 0) {
                result = m->StopAnimationNode(tree, clip);
                ReleaseClipAttachments(clip);
            }
        }
    }
    return result;
}
