#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
class AnimModel;


class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

#include "AnimBase.h"
#include "AnimBaseWield.h"


// FUNCTION: 0x00A66A90
void AnimBaseWield::AddToScene(void* scene)
{
    if (scene != 0) {
        AnimModelLods** p = weaponLods;
        int n = 2;
        do {
            AnimModelLods* lod = *p;
            if (lod != 0 && lod->currentModel != 0) {
                AnimModel* model = 0;
                AnimModelLods* currentLods = *p;
                if (currentLods) model = currentLods->currentModel;
                ((Graphics::ISceneInstance*)scene)->AddObject(reinterpret_cast<Graphics::IBaseObject*>(model), true);
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::AddToScene(scene);
}
