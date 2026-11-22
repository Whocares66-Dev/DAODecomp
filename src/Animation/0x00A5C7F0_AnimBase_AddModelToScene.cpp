#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
class AnimBase {
public:
    char pad0[0x14];
    Graphics::ISceneInstance* sceneInstance;
    void AddModelToScene(void* model);
};

// FUNCTION: 0x00A5C7F0
void AnimBase::AddModelToScene(void* model)
{
    if (sceneInstance != 0 && model != 0) {
        Graphics::IAnimatable* obj = reinterpret_cast<Graphics::IAnimatable*>((char*)model - 8);
        if (obj->vfA4() == 0) {
            sceneInstance->AddObject(static_cast<Graphics::IBaseObject*>(model), true);
        }
    }
}
