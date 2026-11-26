#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

class AnimModelLods;

class AnimModel;

class AnimModelInstance {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void SetModelFlags(unsigned int bits);
};


// From src/Animation/0x00A66880_AnimBaseWield_AnimBaseWield.cpp
// FUNCTION: 0x00A66880
AnimBaseWield::AnimBaseWield() : AnimBase()
{
    flags = flags | 2;
    for (int i = 0; i < 2; ++i) {
        weaponLods[i] = new AnimModelLods(this);
        weaponAttachIndex[i] = -1;
    }
}

// From src/Animation/0x00A66930_AnimBaseWield_RemoveFromScene.cpp
// FUNCTION: 0x00A66930
void AnimBaseWield::RemoveFromScene()
{
    RemoveWeaponsFromScene();
    AnimBase::RemoveFromScene();
}

// From src/Animation/0x00A66990_AnimBaseWield_UpdateModelLoads.cpp
// FUNCTION: 0x00A66990
void AnimBaseWield::UpdateModelLoads()
{
    AnimBase::UpdateModelLoads();
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->PollLoads();
        ++p;
    }
}

// From src/Animation/0x00A66A00_AnimBaseWield_ReleaseModelLod.cpp
// FUNCTION: 0x00A66A00
void AnimBaseWield::ReleaseModelLod(int lod)
{
    AnimBase::ReleaseModelLod(lod);
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->FUN_00A67CF0(lod);
        ++p;
    }
}

// From src/Animation/0x00A66A40_AnimBaseWield_RequestModelLod.cpp
// FUNCTION: 0x00A66A40
void AnimBaseWield::RequestModelLod(int lod, bool keep, bool async)
{
    AnimBase::RequestModelLod(lod, keep, async);
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->FUN_00A686E0(lod, keep, async);
        ++p;
    }
}

// From src/Animation/0x00A66A90_AnimBaseWield_AddToScene.cpp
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
                if (currentLods) model = (AnimModel *)(currentLods->currentModel);
                ((Graphics::ISceneInstance*)scene)->AddObject(reinterpret_cast<Graphics::IBaseObject*>(model), true);
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::AddToScene(scene);
}

// From src/Animation/0x00A66AF0_AnimBaseWield_RemoveWeaponsFromScene.cpp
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

// From src/Animation/0x00A66F10_AnimBaseWield_SetModelFlags.cpp
// FUNCTION: 0x00A66F10
void AnimBaseWield::SetModelFlags(unsigned int bits)
{
    AnimModelLods** p = weaponLods;
    int n = 2;
    do {
        if (*p != 0) {
            AnimModelInstance* m = (AnimModelInstance *)((*p)->currentModel);
            if (m != 0) {
                m->SetModelFlags(bits);
            }
        }
        ++p;
        --n;
    } while (n != 0);
    AnimBase::SetModelFlags(bits);
}

// From src/Animation/0x00A66FB0_AnimBaseWield_SetOpacity.cpp
// FUNCTION: 0x00A66FB0
bool AnimBaseWield::SetOpacity(float alpha, bool flag)
{
    for (int i = 0; i < 2; ++i) {
        if (weaponLods[i] != 0 && weaponLods[i]->currentModel != 0) {
            ApplyModelOpacity(weaponLods[i]->currentModel, alpha, flag);
        }
    }
    return AnimBase::SetOpacity(alpha, flag);
}

// From src/Animation/0x00A67010_AnimBaseWield_SetTintColor.cpp
// FUNCTION: 0x00A67010
void AnimBaseWield::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (skipCompare || Vector3::NotEquals(color, &tintColor)) {
        AnimModelLods** p = weaponLods;
        int n = 2;
        do {
            if (*p != 0) {
                Graphics::IBaseObject* model = (*p)->currentModel;
                if (model != 0) {
                    model->SetTintColor((void*)color);
                }
            }
            ++p;
            --n;
        } while (n != 0);
    }
    AnimBase::SetTintColor(color, false);
}

// From src/Animation/0x00A67180_AnimBaseWield_SetFlaggedMeshValue.cpp
// FUNCTION: 0x00A67180
bool AnimBaseWield::SetFlaggedMeshValue(int v)
{
    bool result = true;
    AnimModelLods** p = weaponLods;
    int n = 2;
    do {
        if (*p != 0 && (*p)->currentModel != 0) {
            bool ok = AnimBase::SetMeshes28((*p)->currentModel, v);
            result = result & ok;
        }
        ++p;
        --n;
    } while (n != 0);
    bool r = AnimBase::SetFlaggedMeshValue(v);
    r &= result;
    return r;
}

// From src/Animation/0x00A67230_AnimBaseWield_AnimBaseWield.cpp
// FUNCTION: 0x00A67230
AnimBaseWield::~AnimBaseWield()
{
    Unload();
    for (int i = 0; i < 2; ++i) {
        AnimModelLods* p = weaponLods[i];
        if (p) {
            delete p;
        }
    }
}
