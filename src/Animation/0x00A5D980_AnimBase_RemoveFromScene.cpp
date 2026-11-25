#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}



// FUNCTION: 0x00A5D980
void AnimBase::RemoveFromScene()
{
    Graphics::ISceneInstance* scene = (Graphics::ISceneInstance *)(GetSceneInstance());
    if (scene != 0) {
        scene->RemoveObject(modelLods->currentModel, 0);
    }
    sceneInstance = 0;
}
