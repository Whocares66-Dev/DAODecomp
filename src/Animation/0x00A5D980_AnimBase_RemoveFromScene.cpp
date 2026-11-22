#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

class AnimModelLods {
public:
    char pad0[0x4];
    void* currentModel;
};

class AnimBase {
public:
    Graphics::ISceneInstance* GetSceneInstance();
    char pad0[0x14];
    void* sceneInstance;
    AnimModelLods* modelLods;
    void RemoveFromScene();
};

// FUNCTION: 0x00A5D980
void AnimBase::RemoveFromScene()
{
    Graphics::ISceneInstance* scene = GetSceneInstance();
    if (scene != 0) {
        scene->RemoveObject(modelLods->currentModel, 0);
    }
    sceneInstance = 0;
}
