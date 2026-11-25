#include "Graphics/ISceneInstance.h"

class AnimModelLods {
public:
    char pad0[4];
    void* currentModel;
};

#include "AnimBase.h"


// FUNCTION: 0x00A5CB70
void AnimBase::AddToScene(void* scene)
{
    if (scene != 0) {
        sceneInstance = (Graphics::ISceneInstance*)scene;
        void* model = modelLods->currentModel;
        if (model != 0) {
            sceneInstance->AddObject(static_cast<Graphics::IBaseObject*>(model), true);
        }
    }
}
