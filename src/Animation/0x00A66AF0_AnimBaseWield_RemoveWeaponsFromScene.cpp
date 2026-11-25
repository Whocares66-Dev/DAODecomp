#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}




// FUNCTION: 0x00A66AF0
void AnimBaseWield::RemoveWeaponsFromScene()
{
    Graphics::ISceneInstance* scene = (Graphics::ISceneInstance *)(GetSceneInstance());
    if (scene != 0) {
        AnimModelLods** p = weaponLods;
        for (int i = 2; i != 0; --i) {
            AnimModelLods* lod = *p;
            if (lod != 0 && lod->currentModel != 0) {
                void* model = 0;
                AnimModelLods*& other = *p;
                if (other) model = other->currentModel;
                scene->RemoveObject(model, 0);
            }
            ++p;
        }
    }
}
