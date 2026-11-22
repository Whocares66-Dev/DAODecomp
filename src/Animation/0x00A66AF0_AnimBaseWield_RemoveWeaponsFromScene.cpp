#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

class AnimModelLods {
public:
    int unk0;
    void* currentModel;
    char pad0[0xc8 - 8];
};

class AnimBase {
public:
    virtual ~AnimBase();
    char pad0[0xC];
    unsigned char flags;
    char pad1[3];
    void* sceneInstance;
    char pad2[0x230 - 0x18];
    Graphics::ISceneInstance* GetSceneInstance();
};

class AnimBaseWield : public AnimBase {
public:
    AnimBaseWield();
    virtual void RemoveWeaponsFromScene();
    virtual ~AnimBaseWield();
    AnimModelLods* weaponLods[2];
    int weaponAttachIndex[2];
};

// FUNCTION: 0x00A66AF0
void AnimBaseWield::RemoveWeaponsFromScene()
{
    Graphics::ISceneInstance* scene = GetSceneInstance();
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
