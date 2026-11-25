#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x00A5F860
bool AnimBase::PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend)
{
    bool result = false;
    Graphics::IBaseObject* holder = modelLods->currentModel;
    if (holder != 0) {
        Graphics::IAnimatable* model = holder->AsAnimatable();
        if (model != 0) {
            Multithreading::ScopedLock lock(&mutex, true);
            void* tree = treeName;
            if (treeName == 0 || !treeNames.Contains(*static_cast<ECBase::ECString*>(treeName))) {
                tree = FindTreeNameForClip(static_cast<ECBase::ECString*>(name));
            }
            if (tree != 0) {
                if (!model->IsAnimationNodeAdditive(name, tree)) {
                    FadeInTreeIfSilent(tree, blend);
                }
                result = model->PlayAnimationNode(tree, name, speed, startOffset);
                if (result) {
                    result = model->SetAnimationNodeWeight(tree, *static_cast<ECBase::ECString*>(name), weight, blend);
                }
            }
        }
    }
    return result;
}
