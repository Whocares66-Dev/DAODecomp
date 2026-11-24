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
        GraphicsStructures::Object* obj = reinterpret_cast<GraphicsStructures::Object*>((char*)model - 8);
        if (obj->GetScene() == 0) {
            sceneInstance->AddObject(static_cast<Graphics::IBaseObject*>(model), true);
        }
    }
}
