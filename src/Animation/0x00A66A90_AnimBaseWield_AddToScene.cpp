#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
class AnimModel;


class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    char pad0[0x230 - 4];
};

class AnimBaseWield : public AnimBase {
public:
    virtual void RemoveWeaponsFromScene();
    virtual ~AnimBaseWield();
    virtual void AddToScene(void* scene);
    AnimModelLods* weaponLods[2];
    int weaponAttachIndex[2];
};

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
