#include "AnimBaseWield.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderableNode.h"
#include "ECBase/ECDynArray.h"

class AnimModelLods;

class AnimModel;

class AnimModelInstance
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void SetModelFlags(unsigned int bits);
};

class AnimModel
{
public:
    virtual ~AnimModel();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void V0B();
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void V0F();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1A();
    virtual void V1B();
    virtual void V1C();
    virtual void V1D();
    virtual void V1E();
    virtual void V1F();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28(unsigned bits);
};

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}


// From src/Animation/AnimBaseWield.cpp
// FUNCTION: 0x00A66880
AnimBaseWield::AnimBaseWield()
    : AnimBase()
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

// FUNCTION: 0x00A66950
void AnimBaseWield::ResetWeaponLods(unsigned char slot)
{
    if (slot >= 3 && slot <= 4) {
        unsigned char idx = slot - 3;
        weaponLods[idx]->Reset();
    }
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
                if (currentLods)
                    model = (AnimModel*)(currentLods->currentModel);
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
    Graphics::ISceneInstance* scene = (Graphics::ISceneInstance*)(GetSceneInstance());
    if (scene != 0) {
        AnimModelLods** p = weaponLods;
        for (int i = 2; i != 0; --i) {
            AnimModelLods* lod = *p;
            if (lod != 0 && lod->currentModel != 0) {
                void* model = 0;
                AnimModelLods*& other = *p;
                if (other)
                    model = other->currentModel;
                scene->RemoveObject(model, 0);
            }
            ++p;
        }
    }
}

// FUNCTION: 0x00A66ED0
void AnimBaseWield::UnloadWeapons()
{
    for (int i = 0; i < 2; ++i) {
        DetachWeapon(i + 3);
        weaponLods[i]->Reset();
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
            AnimModelInstance* m = (AnimModelInstance*)((*p)->currentModel);
            if (m != 0) {
                m->SetModelFlags(bits);
            }
        }
        ++p;
        --n;
    } while (n != 0);
    AnimBase::SetModelFlags(bits);
}

// From src/Animation/0x00A66F60_AnimBaseWield_ClearModelFlags.cpp
// FUNCTION: 0x00A66F60
void AnimBaseWield::ClearModelFlags(unsigned int bits)
{
    AnimModelLods** p = weaponLods;
    int n = 2;
    do {
        AnimModelLods* l = *p;
        if (l != 0) {
            AnimModel* m = (AnimModel*)(l->currentModel);
            if (m != 0) {
                m->V28(bits);
            }
        }
        ++p;
        --n;
    } while (n != 0);
    AnimBase::ClearModelFlags(bits);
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

// FUNCTION: 0x00A67220
void AnimBaseWield::Unload()
{
    UnloadWeapons();
    AnimBase::Unload();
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

// From src/Animation/0x00A67510_AnimBaseWield_ApplyWeaponTint.cpp
// FUNCTION: 0x00A67510
bool AnimBaseWield::ApplyWeaponTint(void* tint, unsigned char slot)
{
    if ((unsigned char)(slot - 3) <= 1) {
        Graphics::IBaseObject* weapon = GetWeapon((int)slot);
        if (weapon != 0) {
            ECBase::ECDynArray<unsigned int> list(0);
            weapon->GetNodesOfKind(1, &list);
            for (unsigned int i = 0; i < list.InlineSize(); ++i) {
                Graphics::IRenderableNode** p = i < list.InlineSize() ? (Graphics::IRenderableNode**)&list.CheckedAt(i)
                                                                      : &PtrVector_AtOrDefault::s_default;
                SetTintMaskColors(*p, tint);
            }
        }
    }
    return true;
}
