#include "Graphics/ISceneInstance.h" // verified class header (tools/adopt.py)
#include "AnimBase.h"
#include "SoundEventInstance.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/ISceneInstance.h"
#include "Quaternion.h"
#include "SoundEmitter.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GdaTables.h"
#include "Math/Vector4f.h"
#include "Multithreading/ScopedLock.h"
#include "SoundManager.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "Quaternion.h" // verified class header (tools/adopt.py)
#include "Math/Float4.h"
#include <windows.h>
#include "ECBase/ECDynArray.h"
#include "Vec4Vector.h" // verified class header (tools/adopt.py)
#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"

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

namespace KeyedEntryList
{
void* __cdecl TakeByKey(unsigned int key, unsigned int* extra);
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

namespace ECBase
{

}

extern char DAT_00adef14[];

class AnimTbi
{
public:
    void Release();
};

namespace ECBase
{

}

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

// Bind the angle helpers to the static methods defined in src/Core.
extern "C" float __cdecl FUN_004EE570(const Vector3& direction);
extern "C" float __cdecl FUN_004EE5A0(const Vector3* direction);
#pragma comment(linker, "/alternatename:_FUN_004EE570=?ToAngle@Vector3@@SAMABV1@@Z")
#pragma comment(linker, "/alternatename:_FUN_004EE5A0=?Elevation@Vector3@@SAMPBV1@@Z")

// Roll takes its four floats by value with a memberwise copy.
struct RollArgument : Quaternion {
    RollArgument(const Quaternion& source) { Quaternion::operator=(source); }
    ~RollArgument() { }
};

// object at currentModel-4
class LodPart
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void GetOrientation(Quaternion* out);
};

// object at currentModel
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

namespace GdaTables
{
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

namespace Graphics
{

}

// The tree name is the caller's temporary, built before the node is reached (no /GS buffer cookie).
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

// The exe calls this instantiation's push_back as a function of its own.
template <> void std::vector<Math::Float4>::push_back(const Math::Float4& value);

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

// The parameter name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie).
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

// From src/Animation/0x00A5F250_AnimBase_FadeInTreeIfSilent.cpp
// FUNCTION: 0x00A5F250
void AnimBase::FadeInTreeIfSilent(void* tree, float blend)
{
    float w = GetWeight(tree, 0);
    if (w <= 0.0f) {
        SetWeight(tree, 1.0f, blend, 0);
    }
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
bool AnimBase::StopAnimation(ECBase::ECString& clip, const ECBase::ECString* tree)
{
    Graphics::IBaseObject* model;
    bool result = false;
    if (rootMotion.clip != 0) {
        ECBase::ECString* name = GdaTables::GetAnimNameOrEmpty(rootMotion.clip->id);
        if (clip == *name) {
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

// From src/Animation/0x00A60B30_AnimBase_AddLodModelName.cpp
// FUNCTION: 0x00A60B30
void AnimBase::AddLodModelName(void* name, unsigned int level)
{
    // 0x0054B380 (unnamed upstream) is ECDynArray<ECString>::FindOrAppend: VectorIndexOf, else the count and push_back
    lodModelNames[level].FindOrAppend(*(const ECBase::ECString*)name);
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

// From src/Animation/0x00A5FDA0_AnimBase_ReapplyCurrentAnimation.cpp
// FUNCTION: 0x00A5FDA0
void AnimBase::ReapplyCurrentAnimation()
{
    int animId = currentAnimId;
    SetNamedAnimation(this, 0, 2.5f, L"", L"");
    SetNamedAnimation(this, animId, -1.0f, L"", L"");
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
