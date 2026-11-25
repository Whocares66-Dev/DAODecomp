#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"

// FUNCTION: 0x00A605E0
bool AnimBase::SetWeight(void* name, float weight, float blend, void* treeName)
{
    bool result = false;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* tree = model->AsAnimatable();
        if (tree != 0) {
            if (treeName == 0 || !treeNames.Contains(*static_cast<ECBase::ECString*>(treeName))) {
                treeName = FindTreeNameForClip(static_cast<ECBase::ECString*>(name));
            }
            if (treeName != 0) {
                result = tree->SetAnimationNodeWeight(treeName, *static_cast<ECBase::ECString*>(name), weight, blend);
                float v = tree->GetAnimationNodeWeight(treeName, *static_cast<ECBase::ECString*>(name));
                if (v != 0.0f) {
                    if (weight == 0.0f) {
                        ReleaseClipAttachments(*static_cast<ECBase::ECString*>(name));
                    }
                }
            }
        }
    }
    return result;
}
