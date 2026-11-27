#include "Graphics/ISceneInstance.h"
#include "AnimBase.h"
#include "SoundEventInstance.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Quaternion.h"
#include "SoundEmitter.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GdaTables.h"
#include "Math/Vector4f.h"
#include "Multithreading/ScopedLock.h"
#include "SoundManager.h"
#include "Math/Float4.h"
#include <windows.h>
#include "ECBase/ECDynArray.h"
#include "Vec4Vector.h"
#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "CRules.h"
#include "ECResMan/ResMan.h"
#include "Map.h"
#include "Resources.h"
#include "Gff4/StructReader.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Physics/PhysicsObject.h"
#include "dao_vc8_intrin.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Graphics/MaterialStateOverride.h"
#include "AnimTbi.h"
#include "TintBlock.h"
#include "AnimBase/TreeClipCache.h"
#include <new>

class SoundEventInstance;

extern ECBase::ECString g_emptyString;

class AnimModelInstance;

class AppearanceData
{
public:
    char pad0[0x58];
    short a58;
    short a5a;
};

namespace KeyedEntryList {
void* __cdecl TakeByKey(unsigned int key, unsigned int* extra);
}


namespace KeyedEntryList {
void __cdecl Replace(unsigned int key, void* object, unsigned int extra);
}


struct __declspec(align(16)) AppearanceBlock {
    int pad0[2];
    short pad1;
    char pad2;
    bool result;
    unsigned int key;
    float v1, v2, v3, v4;
    float w1, w2, w3;
};

extern char DAT_00adef14[];

class SceneObj
{
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void* unk50();
    virtual void* unk54();
    virtual void* unk58();
    virtual void* unk5C();
    virtual void* unk60();
    virtual void* unk64();
    virtual void* unk68();
    virtual void* unk6C();
    virtual void* unk70();
    virtual void* unk74();
    virtual void* unk78();
    virtual void* unk7C();
    virtual void* unk80();
    virtual void* unk84();
    virtual void* unk88();
    virtual void* unk8C();
    virtual void* unk90();
    virtual void* unk94();
    virtual void* unk98();
    virtual void* unk9C();
    virtual void* unkA0();
    virtual void* GetSceneNode(); // slot 0xA4
};

extern "C" float __cdecl FUN_004EE570(const Vector3& direction);

extern "C" float __cdecl FUN_004EE5A0(const Vector3* direction);

#pragma comment(linker, "/alternatename:_FUN_004EE570=?ToAngle@Vector3@@SAMABV1@@Z")

#pragma comment(linker, "/alternatename:_FUN_004EE5A0=?Elevation@Vector3@@SAMPBV1@@Z")

struct RollArgument : Quaternion {
    RollArgument(const Quaternion& source) { Quaternion::operator=(source); }
    ~RollArgument() { }
};

class LodPart
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void GetOrientation(Quaternion* out);
};

class ModelObj
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void SetRotation(Quaternion* q);
};

class AnimModelState
{
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void ForwardAnimatable9C();
};

class AnimModel
{
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual AnimModelState* GetState();
};

namespace GdaTables {
void* __cdecl GetAnimName(int id, bool* out);
}


class VoiceB
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual char IsDone();
};

class VoiceA
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual VoiceB* GetB();
};

class SceneChild
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual VoiceA* GetA();
};

static __forceinline int NodeLength(const ECBase::ECString& tree, AnimBase* self, void* name)
{
    Graphics::IAnimatable* node = self->modelLods->currentModel->AsAnimatable();
    int r = (int)(node->GetClipLength((ECBase::ECString*)name, &tree) * 1000.0);
    return r;
}

static __forceinline void SetNamedAnimation(
    AnimBase* self, int animId, float blend, const ECBase::ECString& name, const ECBase::ECString& treeName)
{
    self->SetCurrentAnimation(animId, 1.0f, blend, 0.0f, (void*)&name, (void*)&treeName, true);
}

template <> void std::vector<Math::Float4>::push_back(const Math::Float4& value);
template <> void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template <> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template <> std::vector<TintBlock>::size_type std::vector<TintBlock>::size() const;

class ObjectWithMaterial
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual Graphics::MaterialObjectInstance* GetMaterialInstance();
};

static __forceinline void SetVector4Array(
    ObjectWithMaterial* node, const ECBase::ECString& name, ECBase::ECDynArray<Math::Float4>* values)
{
    node->GetMaterialInstance()->SetVector4ArrayParameter((ECBase::ECString*)&name, values, false);
}

class AnimBaseVFX : public AnimBase
{
public:
    AnimBaseVFX();
};

extern CRules* g_rules;

extern const unsigned int DAT_00AF046C;

static __forceinline const Vector3& GetZeroVector()
{
    __pragma(inline_depth(0)) const Vector3& z = Vector3::Zero();
    __pragma(inline_depth(255)) return z;
}

// From src/Animation/0x006A1180_AnimBase_LoadAppearanceModels.cpp
// FUNCTION: 0x006A1180
bool AnimBase::LoadAppearanceModels(void* animBase, void* nameList, int mask, int unused, void* appearance)
{
    AnimBase* self = (AnimBase*)animBase;
    void* g = 0;
    AppearanceBlock blk;

    blk.key = 0xffffffff;
    if (appearance != 0) {
        AppearanceData* ap = (AppearanceData*)appearance;
        if (ap->a5a == ap->a58) {
            g = KeyedEntryList::TakeByKey(mask, &blk.key);
        } else {
            KeyedEntryList::Replace(mask, self->modelLods->currentModel, self->ownerLodLevel);
        }
    }
    blk.v1 = 0.0f;
    blk.v2 = 0.0f;
    blk.v3 = 0.0f;
    blk.v4 = 1.0f;
    blk.w1 = 0.0f;
    blk.w2 = 0.0f;
    blk.w3 = 0.0f;
    blk.result = self->LoadModels(nameList, mask, mask, 2, &blk.w1, &blk.v1, unused, g);
    if (g != 0 && blk.key != 0xffffffff) {
        self->SetOwnerLodLevel(blk.key);
    }
    return blk.result;
}

// FUNCTION: 0x006A1470
bool __cdecl AnimBase::LoadAppearanceTree(AnimBase* animBase, int row, int arg3, unsigned int columnHash, unsigned char gender, unsigned char gender2, unsigned char isOverride)
{
    ECBase::ECString oldTree;
    ECBase::ECString newTree;
    bool hasOld = g_rules->GetString(2, row, columnHash, &oldTree);
    bool hasNew = g_rules->GetString(2, arg3, columnHash, &newTree);
    bool changed = false;

    if (hasOld && gender2 == 2 && oldTree.size() != 0) {
        unsigned int idx = oldTree.find(L'.', 0);
        if (idx != 0xffffffff) {
            ECBase::ECString femTree = oldTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree)) {
                oldTree = femTree;
            }
        }
    }
    if (hasNew && gender == 2 && newTree.size() != 0) {
        unsigned int idx = newTree.find(L'.', 0);
        if (idx != 0xffffffff) {
            ECBase::ECString femTree = newTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree)) {
                newTree = femTree;
            }
        }
    }
    bool diff = oldTree != &newTree;
    int position = 0;
    if (hasOld && (!hasNew || diff)) {
        position = animBase->FindTreeIndex(oldTree);
        animBase->RemoveTree(&oldTree, 0xf);
        changed = true;
    }
    if (hasNew) {
        unsigned int flags = 0x0f;
        if (isOverride != 0) {
            flags = 0x1f;
        }
        animBase->AddTree(newTree, flags);
        if (changed) {
            animBase->SetBlendTreePriority(&newTree, position);
        }
        changed = true;
    }
    return changed;
}

// From src/Animation/0x00A5C7F0_AnimBase_AddModelToScene.cpp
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

// From src/Animation/0x00A5C830_AnimBase_HasSceneInstance.cpp
// FUNCTION: 0x00A5C830
bool AnimBase::HasSceneInstance()
{
    return sceneInstance != 0;
}

// From src/Animation/0x00A5C900_AnimBase_StopAll.cpp
// FUNCTION: 0x00A5C900
void AnimBase::StopAll()
{
    StopAnimationById(previousAnimId);
    StopAnimationById(currentAnimId);
    speed = 0.0f;
    blend = 0.0f;
    currentAnimId = 0;
    previousAnimId = 0;
    nextAnimId = 1;
    currentAnimName.Assign(DAT_00adef14);
    previousRootTree.Assign(DAT_00adef14);
    currentRootTree.Assign(DAT_00adef14);
}

// From src/Animation/0x00A5C9D0_AnimBase_HasVoice.cpp
// FUNCTION: 0x00A5C9D0
bool AnimBase::HasVoice()
{
    return voiceEvent != 0;
}

// From src/Animation/0x00A5C9E0_AnimBase_IsVoicePlaying.cpp
// FUNCTION: 0x00A5C9E0
bool AnimBase::IsVoicePlaying()
{
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1)) {
            return true;
        }
    }
    return false;
}

// From src/Animation/0x00A5CA00_AnimBase_ReleaseTransitionMap.cpp
// FUNCTION: 0x00A5CA00
void AnimBase::ReleaseTransitionMap()
{
    if (transitionMap != 0) {
        transitionMap->Release();
        transitionMap = 0;
    }
}

// From src/Animation/0x00A5CA20_AnimBase_FormatModelKey.cpp
// FUNCTION: 0x00A5CA20
void AnimBase::FormatModelKey(unsigned int value, ECBase::ECString* dest)
{
    ECBase::ECString::Format(dest, L"%u", value & 0x7fffffff);
}

// From src/Animation/0x00A5CA40_AnimBase_UpdateModelLoads.cpp
// FUNCTION: 0x00A5CA40
void AnimBase::UpdateModelLoads()
{
    modelLods->PollLoads();
}

// From src/Animation/0x00A5CA50_AnimBase_ReleaseModelLod.cpp
// FUNCTION: 0x00A5CA50
void AnimBase::ReleaseModelLod(int lod)
{
    modelLods->FUN_00A67CF0(lod);
}

// From src/Animation/0x00A5CA60_AnimBase_SetRequestedLods.cpp
// FUNCTION: 0x00A5CA60
void AnimBase::SetRequestedLods(unsigned int mask, bool arg)
{
    requestedLodMask = mask;
    for (int i = 0; i < 4; ++i) {
        RequestModelLod(i, (mask & (1u << i)) != 0, arg);
    }
}

// From src/Animation/0x00A5CAB0_AnimBase_IsLodRequested.cpp
// FUNCTION: 0x00A5CAB0
bool AnimBase::IsLodRequested(unsigned int level)
{
    return (requestedLodMask & (1u << level)) != 0;
}

// From src/Animation/0x00A5CAD0_AnimBase_RequestModelLod.cpp
// FUNCTION: 0x00A5CAD0
void AnimBase::RequestModelLod(int lod, bool keep, bool async)
{
    modelLods->FUN_00A686E0(lod, keep, async);
}

// From src/Animation/0x00A5CAE0_AnimBase_SetUnavailableLevels.cpp
// FUNCTION: 0x00A5CAE0
void AnimBase::SetUnavailableLevels(unsigned int levels)
{
    if (unavailableLevels != levels) {
        if (modelLods != 0) {
            modelLods->ReleaseCurrentLodsInMask(levels);
        }
        unavailableLevels = levels;
    }
}

// From src/Animation/0x00A5CB10_AnimBase_UnavailableLevels.cpp
// FUNCTION: 0x00A5CB10
unsigned int AnimBase::UnavailableLevels()
{
    return unavailableLevels | 2;
}

// From src/Animation/0x00A5CB20_AnimBase_HasAnyLodSlot.cpp
// FUNCTION: 0x00A5CB20
bool AnimBase::HasAnyLodSlot()
{
    bool r = false;
    if (modelLods)
        r = modelLods->HasAnyLodSlot();
    return r;
}

// From src/Animation/0x00A5CB30_AnimBase_CallModelSlot37.cpp
// FUNCTION: 0x00A5CB30
void AnimBase::CallModelSlot37(Graphics::IBaseObject* model, int arg)
{
    if (model != 0) {
        model->SetRoom((void*)arg);
    }
}

// From src/Animation/0x00A5CB50_AnimBase_HasAnimationByName.cpp
// FUNCTION: 0x00A5CB50
bool AnimBase::IsAnimationLoaded(void* name, void* treeName)
{
    return modelLods->currentModel->AsAnimatable()->HasAnimationNode(
        *(const ECBase::ECString*)name, *(const ECBase::ECString*)treeName);
}

// From src/Animation/0x00A5CB70_AnimBase_AddToScene.cpp
// FUNCTION: 0x00A5CB70
void AnimBase::AddToScene(void* scene)
{
    if (scene != 0) {
        sceneInstance = (Graphics::ISceneInstance*)scene;
        void* model = modelLods->currentModel;
        if (model != 0) {
            sceneInstance->AddObject(static_cast<Graphics::IBaseObject*>(model), true);
        }
    }
}

// From src/Animation/0x00A5CBA0_AnimBase_GetSceneInstance.cpp
// FUNCTION: 0x00A5CBA0
void* AnimBase::GetSceneInstance()
{
    void* cur = modelLods->currentModel;
    void* result = 0;
    if (cur != 0) {
        SceneObj* o = (SceneObj*)((char*)cur - 8);
        if (o->GetSceneNode() != 0) {
            result = o->GetSceneNode();
        }
    }
    return result;
}

// From src/Animation/0x00A5CBE0_AnimBase_SetFacingFromDirection.cpp
// FUNCTION: 0x00A5CBE0
bool AnimBase::SetFacingFromDirection(Vector3* direction, bool useElevation)
{
    char* cur = (char*)modelLods->currentModel;
    if (cur != 0) {
        char* base = cur - 8;
        if (base != 0) {
            LodPart* part = (LodPart*)(base + 4);
            Quaternion q;
            part->GetOrientation(&q);
            float yaw = FUN_004EE570(*direction);
            float pitch = useElevation ? FUN_004EE5A0(direction) : Quaternion::Pitch(&q);
            float roll = reinterpret_cast<float(__cdecl*)(RollArgument)>(&Quaternion::Roll)(q);
            Quaternion out;
            ModelObj* m = (ModelObj*)(base + 8);
            m->SetRotation(Quaternion::FromYawPitchRoll(&out, yaw, pitch, roll));
            return true;
        }
    }
    return false;
}

// From src/Animation/0x00A5CD00_AnimBase_GetOrientation.cpp
// FUNCTION: 0x00A5CD00
void* AnimBase::GetOrientation(void* outQuat)
{
    Quaternion* out = (Quaternion*)outQuat;
    AnimModelLods* lods = modelLods;
    void* model = lods->currentModel;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    if (model) {
        *out = lods->currentModel->GetOrientation();
    }
    return outQuat;
}

// From src/Animation/0x00A5CD50_AnimBase_SetPosition_Math_Vector4f.cpp
// FUNCTION: 0x00A5CD50
bool AnimBase::SetPosition(Math::Vector4f* position)
{
    bool result = false;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        m->SetPlaceXYZ(&position->x);
        result = true;
    }
    SoundEmitter* e = voiceEmitter;
    if (e != 0 && !voiceAtListener) {
        __m128 p = position->v;
        Math::Vector4f v(0.0f, 0.0f, 1.8f);
        v.v = _mm_add_ps(p, v.v);
        e->SetPosition(v);
    }
    return result;
}

// From src/Animation/0x00A5CEB0_AnimBase_LoadModel.cpp
// FUNCTION: 0x00A5CEB0
bool AnimBase::LoadModel(void* a, unsigned int name, int b, int c, Math::Vector4f* d, void* e, int f)
{
    ECBase::ECString key;
    FormatModelKey(name, &key);
    bool ok = modelLods->LoadModel(a, key, name, b, c, f);
    if (ok) {
        SetPosition(d);
        SetOrientation(e);
    }
    return ok;
}

// From src/Animation/0x00A5CF90_AnimBase_LoadModels.cpp
// FUNCTION: 0x00A5CF90
bool AnimBase::LoadModels(void* a, unsigned int b, int name, int c, void* d, void* e, int f, void* g)
{
    ECBase::ECString key;
    FormatModelKey(b, &key);
    bool ok = modelLods->LoadModels(a, key, b, name, c, f, g);
    if (ok) {
        SetPosition(static_cast<Math::Vector4f*>(d));
        SetOrientation(e);
    }
    return ok;
}

// From src/Animation/0x00A5D070_AnimBase_AddModelByName.cpp
// FUNCTION: 0x00A5D070
bool AnimBase::AddModelByName(ECBase::ECString* name, int flag)
{
    // The startup initializer 0x00AD4B20 constructs L"M1" in this storage; 0x00AD4B40 copies its size to the length.
    __declspec(align(4)) static unsigned char s_m1Suffix[sizeof(ECBase::ECString)];
    static int s_m1SuffixLength;

    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model) {
        if (((ECBase::ECString&)name->Right(s_m1SuffixLength)) == *reinterpret_cast<ECBase::ECString*>(s_m1Suffix)) {
            bool result = true;
            for (int i = 1;; ++i) {
                int n = name->size() - s_m1SuffixLength + 1;
                ECBase::ECString s = name->Left(n);
                s.append((long)i);
                Graphics::IRenderableNode* p = modelLods->currentModel->FindRenderableNodeByName(&s);
                if (!p)
                    break;
                result &= SetTintMaskColors(p, (void*)flag);
            }
            return result;
        }
        Graphics::IRenderableNode* p = modelLods->currentModel->FindRenderableNodeByName(name);
        if (p)
            return SetTintMaskColors(p, (void*)flag);
    }
    return false;
}

// From src/Animation/0x00A5D210_AnimBase_SetTintMask.cpp
// FUNCTION: 0x00A5D210
bool AnimBase::SetTintMask(void* meshName, void* texture)
{
    const ECBase::ECString* textureName = (const ECBase::ECString*)texture;
    if (!textureName->empty()) {
        Graphics::IRenderableNode* node
            = modelLods->currentModel->FindRenderableNodeByName((const ECBase::ECString*)meshName);
        if (node != 0) {
            static_cast<Graphics::MaterialObjectInstance*>(node->GetMaterialInstance())
                ->SetTextureParameter(L"mml_tTintMask", *textureName);
        }
    }
    return true;
}

// From src/Animation/0x00A5D2B0_AnimBase_ForwardAnimatable9C.cpp
// FUNCTION: 0x00A5D2B0
void AnimBase::ForwardAnimatable9C()
{
    AnimModel* m = (AnimModel*)(modelLods->currentModel);
    if (m != 0) {
        AnimModelState* s = m->GetState();
        if (s != 0) {
            s->ForwardAnimatable9C();
        }
    }
}

// From src/Animation/0x00A5D2E0_AnimBase_StopAnimationById.cpp
// FUNCTION: 0x00A5D2E0
bool AnimBase::StopAnimationById(int id)
{
    bool flag = false;
    void* clip;
    if (id == 0) {
        return false;
    }
    clip = GdaTables::GetAnimName(id, &flag);
    bool result = flag;
    if (modelLods->currentModel != 0 && result == true) {
        result = StopAnimation(*(ECBase::ECString*)clip, 0);
    }
    return result;
}

// FUNCTION: 0x00A5D360
bool AnimBase::StopVoice(bool deleteEmitter, bool cancelFade)
{
    bool result = true;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        FacialAnimation::IFaceAnimatable* c = m->AsFaceAnimatable();
        if (c != 0) {
            FacialAnimation::FacialAnimationPlayer* p = c->GetFacialAnimationPlayer();
            if (p != 0) {
                unsigned char r = (unsigned char)p->StopAnimation(false, true);
                result = (r & 1) != 0;
                if (cancelFade) {
                    p->CancelFadeOut();
                }
            }
        }
    }
    SoundEventInstance* ev = voiceEvent;
    if (ev != 0) {
        delete ev;
        voiceEvent = 0;
    }
    if (deleteEmitter) {
        SoundEmitter* em = voiceEmitter;
        if (em != 0) {
            delete em;
            voiceEmitter = 0;
        }
    }
    if (faceAnimName.size() != 0) {
        FacialAnimation::FacialAnimationManager* mgr = FacialAnimation::FacialAnimationManager::Get();
        mgr->UnloadAnimSet(&faceAnimName);
    }
    faceAnimName = g_emptyString;
    return result;
}

// From src/Animation/0x00A5D440_AnimBase_IsVoiceFinished.cpp
// FUNCTION: 0x00A5D440
bool AnimBase::IsVoiceFinished()
{
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1))
            return false;
    }
    AnimModelLods* lods = modelLods;
    SceneChild* child = (SceneChild*)(lods->currentModel);
    if (child != 0) {
        VoiceA* a = child->GetA();
        if (a != 0) {
            VoiceB* b = a->GetB();
            if (b != 0)
                return b->IsDone() == 0;
        }
    }
    return true;
}

// From src/Animation/0x00A5D4A0_AnimBase_SetModelVisibleFlag.cpp
// FUNCTION: 0x00A5D4A0
void AnimBase::SetModelVisibleFlag()
{
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        m->SetFlagBits(0x20);
        modelLods->currentModel->SetTransformsDirty(true);
    }
}

// From src/Animation/0x00A5D640_AnimBase_SetOwnerLodLevel.cpp
// FUNCTION: 0x00A5D640
void AnimBase::SetOwnerLodLevel(int level)
{
    ownerLodLevel = level;
    if (modelLods != 0) {
        modelLods->ownerLodLevel = level;
    }
}

// From src/Animation/0x00A5D660_AnimBase_OnModelActivated.cpp
// FUNCTION: 0x00A5D660
void AnimBase::OnModelActivated(int state)
{
    if (state == 0) {
        AddModelToScene(modelLods->currentModel);
        ResetGore();
    }
    void(__cdecl * cb)(unsigned int, int) = modelActivatedCallback;
    currentLodLevel = ownerLodLevel;
    if (cb != 0) {
        cb(modelActivatedCallbackArg, state);
    }
    if (state == 1) {
        Math::VectorUA4f previous(&color);
        color.Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(0.0f, 0.0f, 0.0f, -1.0f));
        SetColor(&previous);
        SetTintColor(&tintColor, true);
    }
}

// From src/Animation/0x00A5D710_AnimBase_SetModelFlags.cpp
// FUNCTION: 0x00A5D710
void AnimBase::SetModelFlags(unsigned int bits)
{
    modelLods->currentModel->SetFlagBits(bits);
}

// From src/Animation/0x00A5D730_AnimBase_SetTintColor.cpp
// FUNCTION: 0x00A5D730
void AnimBase::SetTintColor(const Vector3* color, bool skipCompare)
{
    if (!skipCompare && !Vector3::NotEquals(color, &tintColor)) {
        return;
    }
    volatile float* dst = &tintColor.x;
    dst[0] = color->x;
    dst[1] = color->y;
    dst[2] = color->z;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        model->SetTintColor((void*)color);
    }
}

// FUNCTION: 0x00A5D7E0
void AnimBase::ForwardModel134(int arg)
{
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        reinterpret_cast<void (__thiscall*)(Graphics::IBaseObject*, int)>((*reinterpret_cast<void***>(m))[77])(m, arg);
    }
}

// FUNCTION: 0x00A5D800
unsigned int AnimBase::GetModelStateBits()
{
    unsigned int r = 0;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        Physics::PhysicsObject* p = reinterpret_cast<GraphicsStructures::Object*>((char*)m - 8)->physicsObject;
        if (p != 0) {
            r = p->GetCombinedGroupsMask();
        }
    }
    return r;
}

// From src/Animation/0x00A5D820_AnimBase_SetAnimationPaused.cpp
// FUNCTION: 0x00A5D820
void AnimBase::SetAnimationPaused(unsigned char paused)
{
    float f = paused ? 0.0f : 1.0f;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        Graphics::IAnimatable* s = m->AsAnimatable();
        if (s != 0) {
            s->SetAnimationSpeed((double)f);
        }
    }
    rootMotion.pauseFactor = f;
}

// From src/Animation/0x00A5D870_AnimBase_ForwardModel37.cpp
// FUNCTION: 0x00A5D870
void AnimBase::ForwardModel37(unsigned int arg)
{
    CallModelSlot37(modelLods->currentModel, arg);
}

// From src/Animation/0x00A5D920_AnimBase_HasAnimationById.cpp
// FUNCTION: 0x00A5D920
bool AnimBase::HasAnimationById(unsigned int id, void* arg)
{
    bool result = false;
    if (id == 0) {
        return false;
    }
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        if (model->AsAnimatable()) {
            unsigned char found = 0;
            ECBase::ECString* name = GdaTables::GetAnimName(id, &found);
            if (found != 0) {
                result = IsAnimationLoaded(name, arg);
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5D980_AnimBase_RemoveFromScene.cpp
// FUNCTION: 0x00A5D980
void AnimBase::RemoveFromScene()
{
    Graphics::ISceneInstance* scene = (Graphics::ISceneInstance*)(GetSceneInstance());
    if (scene != 0) {
        scene->RemoveObject(modelLods->currentModel, 0);
    }
    sceneInstance = 0;
}

// From src/Animation/0x00A5D9B0_AnimBase_GetPosition.cpp
// FUNCTION: 0x00A5D9B0
void* AnimBase::GetPosition(void* outPosition)
{
    Math::Vector4f* __restrict out = (Math::Vector4f*)outPosition;
    AnimModelLods* lods = modelLods;
    float zero = 0.0f;
    out->x = zero;
    out->y = zero;
    out->z = zero;
    if (lods->currentModel) {
        Math::Vector4f v;
        const Math::Vector4f* p = &static_cast<const Math::Vector4f&>(lods->currentModel->GetPlace());
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        v.NormalizeW();
        out->v = v.v;
    }
    return out;
}

// From src/Animation/0x00A5DA20_AnimBase_Unload.cpp
// FUNCTION: 0x00A5DA20
void AnimBase::Unload()
{
    RemoveAllTrees();
    StopVoice(true, false);
    modelLods->Reset();
    sceneInstance = 0;
    currentRootTree = g_emptyString;
}

// FUNCTION: 0x00A5DD20
bool AnimBase::RemoveAllTrees()
{
    bool result = true;
    Multithreading::ScopedLock lock(&mutex, true);
    int index = treeNames.InlineSize() - 1;
    if (index >= 0) {
        do {
            void* tree;
            if ((unsigned int)index < treeNames.InlineSize()) {
                tree = &treeNames.RawFirst()[index];
            } else {
                tree = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            }
            result = result & this->RemoveTree(tree, 5);
            --index;
        } while (index >= 0);
    }
    ReleaseTransitionMap();
    return result;
}

static __forceinline TintBlock* OverrideAtChest(
    ECBase::ECDynArray<TintBlock>* vec, const volatile unsigned int& i, unsigned int offset)
{
    TintBlock* first = vec->RawFirst();
    if (first != 0) {
        unsigned int n = static_cast<unsigned int>(vec->RawLast() - first);
        if (i < n) {
            return reinterpret_cast<TintBlock*>(
                reinterpret_cast<char*>((TintBlock* volatile&)vec->RawFirstRef()) + offset);
        }
    }
    return &ECBase::ECDynArray<TintBlock>::s_default;
}

static __forceinline TintBlock* OverrideChecked(
    ECBase::ECDynArray<TintBlock>* vec, unsigned int i, unsigned int offset)
{
    unsigned int count = vec->RawFirst()
        ? static_cast<unsigned int>(vec->RawLast() - vec->RawFirst()) : 0;
    if (i >= count) {
        _invalid_parameter_noinfo();
    }
    return reinterpret_cast<TintBlock*>(reinterpret_cast<char*>(vec->RawFirst()) + offset);
}

static __forceinline TintBlock* OverrideAt(
    ECBase::ECDynArray<TintBlock>* vec, unsigned int i, unsigned int offset)
{
    unsigned int n = vec->RawFirst()
        ? static_cast<unsigned int>(vec->RawLast() - vec->RawFirst()) : 0;
    if (i < n) {
        return OverrideChecked(vec, i, offset);
    }
    return &ECBase::ECDynArray<TintBlock>::s_default;
}

// FUNCTION: 0x00A5DEC0
bool AnimBase::ApplyMaterialOverrides(std::vector<TintBlock>* overrides)
{
    // The startup initializer constructs ArmorM1, RobeM1 and ClothesM1 in this storage.
    __declspec(align(4)) static unsigned char s_chestNodeNames[3][sizeof(ECBase::ECString)];
    if (modelLods->currentModel != 0) {
        ECBase::ECDynArray<TintBlock>* vec = reinterpret_cast<ECBase::ECDynArray<TintBlock>*>(overrides);
        unsigned int i = 0;
        if (i < vec->size()) {
            unsigned int offset = 0;
            do {
                TintBlock* block = OverrideAt(vec, i, offset);
                bool chest = block->name == L"<chest>";
                if (chest) {
                    const ECBase::ECString* name = reinterpret_cast<const ECBase::ECString*>(s_chestNodeNames);
                    for (unsigned nameOffset = 0; nameOffset < sizeof(s_chestNodeNames);
                         nameOffset += sizeof(*name), ++name) {
                        Graphics::IRenderableNode* node = modelLods->currentModel->FindRenderableNodeByName(name);
                        if (node != 0) {
                            TintBlock* tint = OverrideAtChest(vec, i, offset);
                            SetTintMaskColors(node, tint);
                            break;
                        }
                    }
                } else {
                    Graphics::IBaseObject* model = modelLods->currentModel;
                    const TintBlock& tint = *OverrideAt(vec, i, offset);
                    Graphics::IRenderableNode* node = model->FindRenderableNodeByName(&tint.name);
                    if (node != 0) {
                        TintBlock* t = OverrideAt(vec, i, offset);
                        SetTintMaskColors(node, t);
                    }
                }
                offset += sizeof(TintBlock);
                i++;
            } while (i < vec->size());
        }
    }
    return true;
}

// FUNCTION: 0x00A5E090
void AnimBase::SwapTreesIfOutOfOrder(ECBase::ECString* a, ECBase::ECString* b)
{
    Multithreading::ScopedLock lock(&mutex, true);
    int index = treeNames.IndexOf(*a);
    int index2 = treeNames.IndexOf(*b);
    if (index >= 0 && index2 >= 0 && index > index2) {
        *static_cast<ECBase::ECString*>(treeNames.At(index2)) = *a;
        *static_cast<ECBase::ECString*>(treeNames.At(index)) = *b;
    }
}

// FUNCTION: 0x00A5E150
int AnimBase::FindTreeIndex(const ECBase::ECString& name)
{
    ECBase::ECString s(name);
    if (s.EndsWithNoCase(L".anb", 4)) {
        s.resize(s.size() - 4);
    }
    Multithreading::ScopedLock lock(&mutex, true);
    return treeNames.IndexOf(s);
}

static __forceinline const ECBase::ECString& TreeNameAt(
    ECBase::ECDynArray<ECBase::ECString>& names, unsigned int i)
{
    ECBase::ECString* begin = (ECBase::ECString* volatile&)names.RawFirstRef();
    unsigned int count = begin == 0 ? 0 : (unsigned int)(names.RawLastRef() - begin);
    if (i < count) {
        return *((ECBase::ECString* volatile&)names.RawFirstRef() + i);
    }
    return ECBase::ECDynArray<ECBase::ECString>::s_default;
}

// FUNCTION: 0x00A5E730
void* AnimBase::FindTreeNameForClip(const ECBase::ECString* clipName)
{
    void* found = 0;
    Graphics::IBaseObject* cur = modelLods->currentModel;
    Graphics::IAnimatable* m = 0;
    if (cur && (m = cur->AsAnimatable())) {
        Multithreading::ScopedLock lock(&mutex, true);
        for (unsigned int i = 0; i < treeNames.InlineSize(); ++i) {
            unsigned char* r = (unsigned char*)treeRecords.GetOrDefault(TreeNameAt(treeNames, i));
            if (r == 0 || r[0xc] == 0) {
                if (m->HasAnimationNode(*clipName, TreeNameAt(treeNames, i))) {
                    found = treeNames.At(i);
                    break;
                }
            }
        }
    }
    return found;
}

// FUNCTION: 0x00A5E8A0
int AnimBase::GetAnimationState(unsigned int animId)
{
    int result = 0;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        unsigned char flag = 0;
        ECBase::ECString* clipName = GdaTables::GetAnimName(animId, &flag);
        if (flag != 0) {
            Graphics::IAnimatable* sub = model->AsAnimatable();
            if (sub != 0) {
                void* tree = FindTreeNameForClip(clipName);
                if (tree != 0) {
                    if (sub->IsAnimationNodeAdditive(clipName, tree)) {
                        result = 1;
                    } else if (sub->IsAnimationNodeOverride(clipName, tree)) {
                        result = 2;
                    }
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5E940_AnimBase_IsAnimationLooping.cpp
// FUNCTION: 0x00A5E940
bool AnimBase::IsAnimationLooping(unsigned int animId)
{
    bool result = false;
    unsigned char found;
    if (modelLods->currentModel) {
        unsigned int id = animId;
        found = 0;
        ECBase::ECString* clip = GdaTables::GetAnimName(id, &found);
        if (found) {
            Graphics::IAnimatable* obj = modelLods->currentModel->AsAnimatable();
            if (obj) {
                void* tree = FindTreeNameForClip(clip);
                if (tree)
                    result = obj->IsAnimationNodeLooping(clip, tree);
                else {
                    if (GdaTables::AnimTypeHasFlag(id, 1) == 1)
                        result = true;
                    else
                        result = false;
                }
            }
        }
    } else {
        if (GdaTables::AnimTypeHasFlag(animId, 1) == 1)
            result = true;
        else
            result = false;
    }
    return result;
}

// From src/Animation/0x00A5EE50_AnimBase_GetNodeLengthByName.cpp
// FUNCTION: 0x00A5EE50
int AnimBase::GetNodeLengthByName(void* param_1)
{
    void* tree = FindTreeNameForClip((const ECBase::ECString*)param_1);
    if (tree != 0) {
        Graphics::IAnimatable* node = modelLods->currentModel->AsAnimatable();
        return (int)(node->GetClipLength((ECBase::ECString*)param_1, tree) * 1000.0);
    }
    return NodeLength(L"", this, param_1);
}

// FUNCTION: 0x00A5EF30
bool AnimBase::SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName)
{
    bool result = false;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model) {
        Graphics::IAnimatable* node = model->AsAnimatable();
        if (node) {
            if (!treeName) {
                treeName = FindTreeNameForClip((const ECBase::ECString*)name);
                if (!treeName) goto done;
            }
            result = reinterpret_cast<bool (__thiscall*)(Graphics::IAnimatable*, void*, void*, void*, bool)>(
                (*reinterpret_cast<void***>(node))[20])(node, treeName, name, curve, fadeIn);
        }
    }
done:
    return result;
}

// FUNCTION: 0x00A5EFA0
float AnimBase::GetWeight(void* name, void* treeName)
{
    volatile float result = 0.0f;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* tree = model->AsAnimatable();
        if (tree != 0) {
            if (treeName == 0) {
                treeName = FindTreeNameForClip((const ECBase::ECString*)name);
            }
            if (treeName != 0) {
                result = tree->GetAnimationNodeWeight(treeName, *static_cast<const ECBase::ECString*>(name));
            }
            return result;
        }
        _ReadWriteBarrier();
        return result;
    }
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x00A5F010
bool AnimBase::ForwardClipGroup40(void* clips, float a, float b)
{
    bool result = false;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* m2 = model->AsAnimatable();
        if (m2 != 0) {
            ECBase::ECDynArray<ECBase::ECString>* clipList = static_cast<ECBase::ECDynArray<ECBase::ECString>*>(clips);
            void* tree = clipList->At(0);
            tree = FindTreeNameForClip(static_cast<const ECBase::ECString*>(tree));
            if (tree != 0) {
                result = m2->PlayAnimationNodes(static_cast<ECBase::ECString*>(tree), clipList, a, b);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A5F090
bool AnimBase::SetSpeed(void* name, float rate, void* treeName)
{
    bool result = false;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* node = model->AsAnimatable();
        if (node != 0) {
            if (treeName == 0) {
                treeName = FindTreeNameForClip((const ECBase::ECString*)name);
            }
            if (treeName != 0) {
                result = node->SetAnimationNodeSpeed(treeName, name, rate);
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5F100_AnimBase_SetAnimationTime.cpp
// FUNCTION: 0x00A5F100
bool AnimBase::SetAnimationTime(void* clip, float t, void* tree, int flag)
{
    bool result = false;
    Graphics::IBaseObject* src = modelLods->currentModel;
    if (src != 0) {
        Graphics::IAnimatable* player = src->AsAnimatable();
        if (player != 0) {
            Multithreading::ScopedLock lock(&mutex, true);
            void* tr = tree;
            if (tr == 0 || !treeNames.Contains(*static_cast<ECBase::ECString*>(tr))) {
                tr = FindTreeNameForClip(static_cast<ECBase::ECString*>(clip));
            }
            if (tr != 0) {
                result = player->SeekAnimationNode(tr, clip, t, flag);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A5F1E0
int AnimBase::GetAnimationTime(void* name)
{
    int result = 0;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* tree = model->AsAnimatable();
        if (tree != 0) {
            void* clip = FindTreeNameForClip((const ECBase::ECString*)name);
            if (clip != 0) {
                float t = tree->GetAnimationNodeTime(clip, name);
                float ms = (float)(t * 1000.0);
                result = (int)ms;
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5F250_AnimBase_FadeInTreeIfSilent.cpp
// FUNCTION: 0x00A5F250
void AnimBase::FadeInTreeIfSilent(void* tree, float blend)
{
    float w = GetWeight(tree, 0);
    if (w <= 0.0f) {
        SetWeight(tree, 1.0f, blend, 0);
    }
}

// FUNCTION: 0x00A5F350
void* AnimBase::FindBlendCurve(int idA, int idB, void* treeA, void* treeB)
{
    AnimBase* self = this;
    void* result = 0;
    Graphics::IBaseObject* model = self->modelLods->currentModel;
    if (model != 0 && self->transitionMap != 0) {
        Graphics::IAnimatable* lod = model->AsAnimatable();
        if (lod != 0) {
            void* clipA = GdaTables::GetAnimName(idA, (bool*)&idA);
            bool okB;
            void* clipB = GdaTables::GetAnimName(idB, &okB);
            if ((char)idA != 0 && okB) {
                void* tA = treeA;
                if (treeA == 0) {
                    tA = self->FindTreeNameForClip(static_cast<const ECBase::ECString*>(clipA));
                }
                void* tB = treeB;
                if (treeB == 0) {
                    tB = self->FindTreeNameForClip(static_cast<const ECBase::ECString*>(clipB));
                }
                if (tA != 0 && tB != 0) {
                    void* curveA = lod->GetAnimationNodeClipName(tA, clipA);
                    void* curveB = lod->GetAnimationNodeClipName(tB, clipB);
                    if (curveA != 0 && curveB != 0) {
                        result = self->transitionMap->FindBlendCurve(curveA, curveB);
                    }
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5F7A0_AnimBase_GetNodeLengthById.cpp
// FUNCTION: 0x00A5F7A0
int AnimBase::GetNodeLengthById(unsigned int id)
{
    int result = 0;
    if (id == 0)
        return 0;
    AnimClip* clip = GetNodeById(id);
    if (clip) {
        result = clip->GetLengthMs();
    } else {
        Graphics::IBaseObject* model = modelLods->currentModel;
        if (model && model->AsAnimatable()) {
            unsigned char found = 0;
            ECBase::ECString* name = GdaTables::GetAnimName(id, &found);
            if (found)
                result = GetNodeLengthByName(name);
        }
    }
    return result;
}

// From src/Animation/0x00A5F810_AnimBase_GetWeightById.cpp
// FUNCTION: 0x00A5F810
float AnimBase::GetWeightById(int animId, void* treeName)
{
    float result = 0.0f;
    if (animId == 0) {
        return result;
    }
    int id = animId;
    *(unsigned char*)&animId = 0;
    void* name = GdaTables::GetAnimName(id, (unsigned char*)&animId);
    if ((char)animId != 0) {
        result = GetWeight(name, treeName);
    }
    return result;
}

// From src/Animation/0x00A5F860_AnimBase_PlayAnimationByName.cpp
// FUNCTION: 0x00A5F860
bool AnimBase::PlayAnimationByName(
    void* name, void* treeName, float speed, float startOffset, float weight, float blend)
{
    bool result = false;
    Graphics::IBaseObject* holder = modelLods->currentModel;
    if (holder != 0) {
        Graphics::IAnimatable* model = holder->AsAnimatable();
        if (model != 0) {
            Multithreading::ScopedLock lock(&mutex, true);
            void* tree = treeName;
            if (treeName == 0 || !treeNames.Contains(*static_cast<ECBase::ECString*>(treeName))) {
                tree = FindTreeNameForClip(static_cast<ECBase::ECString*>(name));
            }
            if (tree != 0) {
                if (!model->IsAnimationNodeAdditive(name, tree)) {
                    FadeInTreeIfSilent(tree, blend);
                }
                result = model->PlayAnimationNode(tree, name, speed, startOffset);
                if (result) {
                    result = model->SetAnimationNodeWeight(tree, *static_cast<ECBase::ECString*>(name), weight, blend);
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5FCC0_AnimBase_SetCurrentAnimation.cpp
// FUNCTION: 0x00A5FCC0
void AnimBase::SetCurrentAnimation(
    int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion)
{
    if (IsAnimationLooping(animId)) {
        nextAnimId = animId;
    }
    previousAnimId = currentAnimId;
    previousRootTree = currentRootTree;
    currentAnimId = animId;
    currentAnimName = g_emptyString;
    if (((ECBase::ECString*)name)->size() == 0 && currentAnimId != 0) {
        currentAnimName = *(ECBase::ECString*)GdaTables::GetAnimNameOrEmpty(currentAnimId);
    } else {
        currentAnimName = *(ECBase::ECString*)name;
    }
    if (((ECBase::ECString*)treeName)->size() == 0) {
        currentRootTree = g_emptyString;
        void* found = FindTreeNameForClip(&currentAnimName);
        if (found != 0) {
            currentRootTree = *(ECBase::ECString*)found;
        }
    } else {
        currentRootTree = *(ECBase::ECString*)treeName;
    }
    this->speed = speed;
    this->blend = blend;
    SetNextAnimationIfNotLooping(animId);
    PlayCurrentAnimation(startOffset, startRootMotion);
}

// From src/Animation/0x00A5FDA0_AnimBase_ReapplyCurrentAnimation.cpp
// FUNCTION: 0x00A5FDA0
void AnimBase::ReapplyCurrentAnimation()
{
    int animId = currentAnimId;
    SetNamedAnimation(this, 0, 2.5f, L"", L"");
    SetNamedAnimation(this, animId, -1.0f, L"", L"");
}

// FUNCTION: 0x00A60010
bool __stdcall AnimBase::CacheClipGad(Map<int, AnimClip*>* cache, const ECBase::ECString& clip, unsigned int hash)
{
    bool ok = false;
    const unsigned int id = hash;
    if (id != 0) {
        AnimClip* entry = cache->FindValue(static_cast<int>(id));
        if (entry == 0) {
            Resources res = Resources::Find((void*)&(clip + L".gad"), DAT_00AF046C);
            if (res.resource != 0) {
                entry = new AnimClip(res, id);
            }
        }
        if (entry != 0) {
            if (static_cast<unsigned char>(reinterpret_cast<Gff4::StructReader*>(entry)->HasGff4Header()) != 0) {
                std::pair<const int, AnimClip*> item(id, entry);
                ok = cache->entries.insert(item).second;
            } else {
                delete entry;
            }
        }
    }
    return ok;
}

// From src/Animation/0x00A60220_AnimBase_SetCurrentAnimationByName.cpp
// FUNCTION: 0x00A60220
void AnimBase::SetCurrentAnimationByName(
    void* name, float speed, float blend, float startOffset, void* treeName, bool startRootMotion)
{
    SetCurrentAnimation(0, speed, blend, startOffset, name, treeName, startRootMotion);
}

// From src/Animation/0x00A60260_AnimBase_KeepClipEventHandle.cpp
// FUNCTION: 0x00A60260
void AnimBase::KeepClipEventHandle(const ECBase::ECString& clipName, void* handle)
{
    if (handle) {
        typedef std::multimap<ECBase::ECString, void*> Handles;
        std::pair<Handles::iterator, Handles::iterator> range;
        range = clipSoundHandles.equal_range(clipName);
        if (range.first != clipSoundHandles.end()) {
            for (; range.first != range.second; ++range.first) {
                if (range.first->second == handle)
                    return;
            }
        }
        clipSoundHandles.insert(std::pair<ECBase::ECString, void*>(clipName, handle));
    }
}

// From src/Animation/0x00A603C0_AnimBase_ReleaseClipAttachments.cpp
// FUNCTION: 0x00A603C0
void AnimBase::ReleaseClipAttachments(const ECBase::ECString& clip)
{
    typedef std::multimap<ECBase::ECString, void*> M;
    std::pair<M::iterator, M::iterator> r;
    r = clipSoundHandles.equal_range(clip);
    if (r.first != clipSoundHandles.end()) {
        if (GetNodeLengthByName((void*)&clip) > 0) {
            for (; r.first != r.second; ++r.first) {
                void* ev = (*r.first).second;
                SoundManager::Get()->StopEvent(ev);
            }
        }
        clipSoundHandles.erase(clip);
    }
}

// From src/Animation/0x00A604A0_AnimBase_SetTintMaskColors.cpp
// FUNCTION: 0x00A604A0
bool AnimBase::SetTintMaskColors(void* node, void* tintBlock)
{
    if (node != 0) {
        ECBase::ECDynArray<Math::Float4> values(0);
        reinterpret_cast<Vec4Vector*>(&values)->Reserve(10);
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x1c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x2c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x4c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x8c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x5c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x9c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x6c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0xac));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x3c));
        values.push_back(*(Math::Float4*)((char*)tintBlock + 0x7c));
        SetVector4Array((ObjectWithMaterial*)node, L"mml_vTintMaskColours", &values);
    }
    return true;
}

// From src/Animation/0x00A605E0_AnimBase_SetWeight.cpp
// FUNCTION: 0x00A605E0
bool AnimBase::SetWeight(void* name, float weight, float blend, void* treeName)
{
    bool result = false;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* tree = model->AsAnimatable();
        if (tree != 0) {
            if (treeName == 0 || !treeNames.Contains(*static_cast<ECBase::ECString*>(treeName))) {
                treeName = FindTreeNameForClip(static_cast<ECBase::ECString*>(name));
            }
            if (treeName != 0) {
                result = tree->SetAnimationNodeWeight(treeName, *static_cast<ECBase::ECString*>(name), weight, blend);
                float v = tree->GetAnimationNodeWeight(treeName, *static_cast<ECBase::ECString*>(name));
                if (v != 0.0f) {
                    if (weight == 0.0f) {
                        ReleaseClipAttachments(*static_cast<ECBase::ECString*>(name));
                    }
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A606B0_AnimBase_StopAnimation.cpp
// FUNCTION: 0x00A606B0
bool AnimBase::StopAnimation(const ECBase::ECString& clip, const ECBase::ECString* tree)
{
    Graphics::IBaseObject* model;
    bool result = false;
    if (rootMotion.clip != 0) {
        ECBase::ECString* name = GdaTables::GetAnimNameOrEmpty(rootMotion.clip->id);
        if (const_cast<ECBase::ECString&>(clip) == *name) {
            rootMotion.Reset();
        }
    }
    AnimModelLods* __restrict lods = modelLods;
    model = lods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* m = model->AsAnimatable();
        if (m != 0) {
            if (tree == 0 || tree->size() == 0) {
                tree = (const ECBase::ECString*)FindTreeNameForClip(&clip);
            }
            if (tree != 0) {
                result = m->StopAnimationNode(tree, clip);
                ReleaseClipAttachments(clip);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A60740
bool AnimBase::StopClipGroup(void* clips)
{
    AnimBase* volatile self = this;
    ECBase::ECDynArray<ECBase::ECString>* v = (ECBase::ECDynArray<ECBase::ECString>*)clips;
    bool result = false;
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model != 0) {
        Graphics::IAnimatable* m = model->AsAnimatable();
        if (m != 0) {
            void* tree = FindTreeNameForClip(static_cast<const ECBase::ECString*>(v->At(0)));
            if (tree != 0) {
                result = m->StopAnimationNodes(tree, v);
                unsigned int i = 0;
                if (v->size() > 0) {
                    unsigned int off = 0;
                    do {
                        ECBase::ECString* clip;
                        if (v->RawFirst() == 0 || i >= v->InlineSize()) {
                            clip = &ECBase::ECDynArray<ECBase::ECString>::s_default;
                        } else {
                            clip = reinterpret_cast<ECBase::ECString*>(*(char* volatile*)&v->RawFirstRef() + off);
                        }
                        self->ReleaseClipAttachments(*clip);
                        ++i;
                        off += sizeof(ECBase::ECString);
                    } while (i < v->size());
                }
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A60810
void AnimBase::SetBlendTreePriority(void* treeName, int position)
{
    ECBase::ECString* tree = (ECBase::ECString*)treeName;
    if (!tree->empty()) {
        ECBase::ECString name(*tree);
        if (name.EndsWithNoCase(L".anb", 4)) {
            name.resize(name.size() - 4);
        }
        Multithreading::ScopedLock lock(&mutex, true);
        int idx = treeNames.IndexOf(name);
        if (idx != -1) {
            if (position != 0) {
                if (position != 0x7fffffff) {
                    if (idx != position) {
                        treeNames.RemoveAt(idx);
                        treeNames.InsertAt(name, position);
                    }
                } else if (idx != (int)(treeNames.size() - 1)) {
                    treeNames.RemoveAt(idx);
                    treeNames.push_back(name);
                }
            } else if (idx != 0) {
                treeNames.RemoveAt(idx);
                treeNames.InsertAt(name, 0);
            }
        }
    }
}

static __forceinline void StripAnbSuffix(ECBase::ECString& s)
{
    if (s.EndsWithNoCase(L".anb", 4)) {
        s.resize(s.size() - 4);
    }
}

// FUNCTION: 0x00A60980
void AnimBase::MoveTreeBefore(void* treeName, void* beforeName)
{
    ECBase::ECString treeCopy(*(const ECBase::ECString*)treeName);
    StripAnbSuffix(treeCopy);
    ECBase::ECString beforeCopy(*(const ECBase::ECString*)beforeName);
    StripAnbSuffix(beforeCopy);
    Multithreading::ScopedLock lock(&mutex, true);
    int from = treeNames.IndexOf(treeCopy);
    int to = treeNames.IndexOf(beforeCopy);
    if (from >= 0 && to >= 0 && to < from) {
        treeNames.RemoveAt(from);
        treeNames.InsertAt(treeCopy, to);
    }
}

// From src/Animation/0x00A60B30_AnimBase_AddLodModelName.cpp
// FUNCTION: 0x00A60B30
void AnimBase::AddLodModelName(void* name, unsigned int level)
{
    // 0x0054B380 (unnamed upstream) is ECDynArray<ECString>::FindOrAppend: VectorIndexOf, else the count and push_back
    lodModelNames[level].FindOrAppend(*(const ECBase::ECString*)name);
}

// FUNCTION: 0x00A60B50
AnimBase::AnimBase()
    : flags(1), sceneInstance(0), modelLods(0),
      tintColor(GetZeroVector()),
      color(0.0f, 1.0f, 0.0f, 0.0f), treeRecords(0), treeNames(0), rootMotion(),
      transitionMap(0), mutex(true, 0), clipSoundHandles(), currentAnimName(),
      speed(0.0f), blend(0.0f), currentAnimId(0), nextAnimId(1), previousAnimId(0),
      ownerLodLevel(-1), requestedLodMask(0), unavailableLevels(0),
      modelActivatedCallback(0), modelActivatedCallbackArg(0),
      voiceAtListener(false), voiceEvent(0), voiceEmitter(0),
      faceAnimName(), previousRootTree(), currentRootTree(), weightRequests(this, 99)
{
    modelLods = new AnimModelLods(this);
}

static __forceinline void SetHeraldryTexture(
    const ECBase::ECString& name, ECBase::ECDynArray<void*>& list, unsigned int index, void* texture)
{
    void** p = reinterpret_cast<void**>(list.At(index));
    static_cast<Graphics::MaterialObjectInstance*>(
        static_cast<Graphics::IRenderableNode*>(*p)->GetMaterialInstance())
        ->SetTextureParameter(name, *static_cast<const ECBase::ECString*>(texture));
}

// FUNCTION: 0x00A60D50
bool AnimBase::SetHeraldryMap(unsigned char index, void* texture)
{
    if (index < 3 && !static_cast<const ECBase::ECString*>(texture)->empty() && modelLods->currentModel != 0) {
        ECBase::ECDynArray<void*> local38(0);
        modelLods->currentModel->GetNodesOfKind(1, reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(&local38));
        if (index < local38.InlineSize()) {
            SetHeraldryTexture(L"mml_tHeraldryMap", local38, index, texture);
        }
    }
    return true;
}

static __forceinline void SetGoreThreshold(
    Graphics::MaterialObjectInstance* mo, const ECBase::ECString& name, float* value)
{
    mo->SetFloatParameter((void*)&name, value, false);
}

// FUNCTION: 0x00A60E50
bool AnimBase::ResetGore()
{
    Graphics::IBaseObject* cur = modelLods->currentModel;
    if (cur != 0) {
        float zero;
        ECBase::ECDynArray<unsigned int> list(0);
        modelLods->currentModel->GetNodesOfKind(1, &list);
        int count = (int)list.InlineSize();
        for (int i = 0; i < count; ++i) {
            Graphics::IRenderableNode* elem = reinterpret_cast<Graphics::IRenderableNode*>(list[i]);
            Graphics::MaterialObjectInstance* mo =
                static_cast<Graphics::MaterialObjectInstance*>(elem->GetMaterialInstance());
            if (mo != 0) {
                mo->SetTextureParameter(L"mml_tGoreMap", L"Gore_Default");
                zero = 0.0f;
                SetGoreThreshold(mo, L"mml_fGoreThreshold", &zero);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00A60FC0
void AnimBase::StopTreeAnimations(const ECBase::ECString& tree)
{
    Graphics::IBaseObject* model = modelLods->currentModel;
    if (!(model ? model->AsAnimatable() : 0)) {
        return;
    }
    ECBase::ECString treeName(tree);
    if (!treeName.EndsWithNoCase(L".anb", 4) &&
        !treeName.EndsWithNoCase(L".cub", 4) &&
        !treeName.EndsWithNoCase(L".dlb", 4)) {
        treeName.append(".anb");
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    Multithreading::SynchSafePointer<Animation::AnimationTree> found = mgr->FindTree(treeName);
    if (found.target != 0) {
        ECBase::ECDynArray<unsigned int> nodes(0);
        found.Get()->GetNodesWithClips(nodes);
        for (unsigned int i = 0; i < nodes.size(); ++i) {
            StopAnimation((const wchar_t*)nodes[i], &tree);
        }
    }
}

// FUNCTION: 0x00A61280
bool AnimBase::ApplyModelOpacity(void* modelPtr, float opacity, bool flag)
{
    static float s_lastOpacity;

    Graphics::IBaseObject* model = static_cast<Graphics::IBaseObject*>(modelPtr);
    ECBase::ECDynArray<unsigned int> nodes(0);
    if (model) {
        model->GetNodesOfKind(1, &nodes);
        if (opacity < 0.0f) opacity = 0.0f;
        s_lastOpacity = opacity;
        Graphics::IRenderableNode** list = (Graphics::IRenderableNode**)nodes.Begin();
        unsigned count = nodes.size();
        if (opacity < 1.0f) {
            unsigned bits = 0x10;
            if (flag) bits = 0x80010;
            for (unsigned i = 0; i < count; ++i) {
                Graphics::MaterialObjectInstance* mat =
                    static_cast<Graphics::MaterialObjectInstance*>(list[i]->GetMaterialInstance());
                Graphics::MaterialStateOverride* state = &mat->stateOverride;
                if (!state->SetMaterialOpacity(4, opacity)) {
                    if (state->IsIdle()) {
                        state->Reset(4);
                        state->AddState(11, 1);
                        state->AddState(5, 12);
                        state->AddState(6, 13);
                        state->SetMaterialOpacity(4, opacity);
                        Graphics::IRenderableNode* node = list[i];
                        unsigned old = node->flags;
                        unsigned value = old | bits;
                        node->flags = value;
                        if (value != old) node->SyncUmbraProperties(old);
                    }
                } else {
                    Graphics::IRenderableNode* node = list[i];
                    unsigned old = node->flags;
                    unsigned value = old | bits;
                    node->flags = value;
                    if (value != old) node->SyncUmbraProperties(old);
                    if (!flag && (list[i]->flags & 0x80000)) {
                        node = list[i];
                        old = node->flags;
                        value = old & ~0x80000;
                        node->flags = value;
                        if (value != old) node->SyncUmbraProperties(old);
                    }
                }
            }
            model->ClearFlagBits(0x4000);
        } else {
            unsigned count2 = nodes.size();
            list = (Graphics::IRenderableNode**)nodes.Begin();
            for (unsigned i = 0; i < count2; ++i) {
                Graphics::MaterialObjectInstance* mat =
                    static_cast<Graphics::MaterialObjectInstance*>(list[i]->GetMaterialInstance());
                mat->stateOverride.End();
                Graphics::IRenderableNode* node = list[i];
                unsigned old = node->flags;
                unsigned value = old & ~0x80010;
                node->flags = value;
                if (value != old) node->SyncUmbraProperties(old);
            }
            model->SetFlagBits(0x4000);
        }
        return true;
    }
    return false;
}

// From src/Animation/0x00A61770_AnimBase_Create.cpp
// FUNCTION: 0x00A61770
AnimBase* AnimBase::Create(int type)
{
    AnimBase* result = 0;
    switch (type) {
    case 1:
        result = new AnimBase();
        break;
    case 2:
        result = new AnimBaseWield();
        break;
    case 4:
        result = new AnimBaseHead();
        break;
    case 8:
        result = new AnimBaseParts();
        break;
    case 0x10:
        result = new AnimBaseVFX();
        break;
    }
    return result;
}

// From src/Animation/0x00A61900_AnimBase_SetOpacity.cpp
// FUNCTION: 0x00A61900
bool AnimBase::SetOpacity(float a, bool b)
{
    AnimModelInstance* m = (AnimModelInstance*)(((AnimModelLods* volatile&)modelLods)->currentModel);
    return ApplyModelOpacity(m, a, b);
}

// From src/Animation/0x00A61920_AnimBase_SetFlaggedMeshValue.cpp
// FUNCTION: 0x00A61920
bool AnimBase::SetFlaggedMeshValue(int value)
{
    AnimModelLods* l = modelLods;
    return SetMeshes28(l->currentModel, value);
}

// FUNCTION: 0x00A61940
bool AnimBase::AddTreeResource(Multithreading::SynchSafePointer<int> treeRef)
{
    Multithreading::ScopedLock lock(&mutex, true);
    const wchar_t* s = reinterpret_cast<const wchar_t*>(
        reinterpret_cast<Animation::AnimationTree*>(treeRef.Get())->unk14);
    bool missing = !treeNames.Contains(s);
    if (missing) {
        TreeRecord* rec = new TreeRecord;
        treeRecords.Insert(s, rec);
        treeNames.push_back(s);
    }
    TreeRecord* rec2 = static_cast<TreeRecord*>(treeRecords.GetOrDefault(s));
    rec2->flags |= 1;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        Graphics::IAnimatable* h = m->AsAnimatable();
        if (h != 0) {
            if (h->AddAnimationTree(*reinterpret_cast<Multithreading::SynchSafePointer<Animation::AnimationTree>*>(&treeRef))) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x00A61FC0
void AnimBase::EraseSharedTreeClipCache(void* result)
{
    WStringMap<TreeClipCache*>::FindResult* r =
        static_cast<WStringMap<TreeClipCache*>::FindResult*>(result);
    if (r->found) {
        TreeClipCache* p = r->it->second;
        if (p != 0) {
            delete p;
        }
        reinterpret_cast<WStringMap<TreeClipCache*>*>(this)->map.erase(r->it);
        r->found = false;
    }
}

// FUNCTION: 0x00A62030
bool AnimBase::RemoveTree(void* tree, unsigned int flags)
{
    const ECBase::ECString* treeName = static_cast<const ECBase::ECString*>(tree);
    bool result = true;
    unsigned int len = treeName->size();
    if (len > 0) {
        Multithreading::ScopedLock lock(&mutex, true);
        ECBase::ECString name(*treeName);
        if (name.EndsWithNoCase(L".anb", 4)) {
            name.resize(name.size() - 4);
        } else if (name.EndsWithNoCase(L".cub", 4)) {
            name.resize(name.size() - 4);
        } else if (name.EndsWithNoCase(L".dlb", 4)) {
            name.resize(name.size() - 4);
        }
        TreeRecord* rec = static_cast<TreeRecord*>(treeRecords.GetOrDefault(name));
        if (rec != 0) {
            rec->flags &= ~flags;
            unsigned int remaining = rec->flags;
            bool stopMain = (flags & 1) != 0 && (remaining & 1) == 0;
            bool clear0 = (flags & 0xc) != 0 && (remaining & 0xc) == 0;
            bool clear4 = (flags & 2) != 0 && (remaining & 2) == 0;
            if (stopMain) {
                Graphics::IBaseObject* model = modelLods->currentModel;
                if (model != 0) {
                    Graphics::IAnimatable* anim = model->AsAnimatable();
                    if (anim != 0) {
                        StopTreeAnimations(*treeName);
                        result = (anim->RemoveAnimationTree(&name) & 1) != 0;
                    }
                }
            }
            if (clear0) rec->gadCache = 0;
            if (clear4) rec->eventsCache = 0;
            if (rec->flags == 0) {
                WStringMap<TreeClipCache*>::FindResult findResult = s_treesByName.Find(name);
                if (findResult.found) {
                    TreeClipCache* cache = s_treesByName.GetFoundValue(findResult);
                    --cache->refCount;
                    if (cache->refCount == 0)
                        reinterpret_cast<AnimBase*>(&s_treesByName)->EraseSharedTreeClipCache(&findResult);
                }
                treeRecords.map.erase(name);
                delete rec;
                treeNames.Vector_RemoveValue(name);
            } else if ((flags & 0xa) != 0) {
                rec->unkD = true;
            }
        }
    }
    return result;
}

template <> void WStringMap<void*>::Map::_Mybase::const_iterator::_Inc();
template <> WStringMap<void*>::Map::_Mybase::iterator WStringMap<void*>::Map::_Mybase::erase(
    WStringMap<void*>::Map::_Mybase::iterator);
template <> std::multimap<ECBase::ECString, void*>::_Mybase::iterator
    std::multimap<ECBase::ECString, void*>::_Mybase::erase(
        std::multimap<ECBase::ECString, void*>::_Mybase::iterator,
        std::multimap<ECBase::ECString, void*>::_Mybase::iterator);

// FUNCTION: 0x00A62300
AnimBase::~AnimBase()
{
    struct Iter {
        WStringMap<void*>::Map::iterator pos;
        bool valid;
        __forceinline bool Next(WStringMap<void*>* m) {
            ++pos;
            bool result;
            if (pos == m->map.end()) {
                result = false;
                valid = result;
            } else {
                result = valid;
            }
            return result;
        }
    };
    Iter it;
    Multithreading::ScopedLock lock(&mutex, true);
    WStringMap<void*>* map = &treeRecords;
    if (!map->map.empty()) {
        it.pos = map->map.begin();
        bool cont = true;
        it.valid = cont;
        do {
            Iter old;
            old.pos = it.pos;
            old.valid = cont;
            const ECBase::ECString* tree;
            if (cont) {
                cont = it.Next(map);
                tree = &old.pos->first;
            } else {
                tree = &treeRecords.name;
            }
            if (tree->size() > 0) {
                RemoveTree((void*)tree, 0xf);
            } else if (old.valid) {
                map->map.erase(old.pos);
            }
        } while (cont);
    }
    if (voiceEvent != 0) {
        delete voiceEvent;
        voiceEvent = 0;
    }
    if (voiceEmitter != 0) {
        delete voiceEmitter;
        voiceEmitter = 0;
    }
    if (modelLods != 0) {
        delete modelLods;
        modelLods = 0;
    }
}
