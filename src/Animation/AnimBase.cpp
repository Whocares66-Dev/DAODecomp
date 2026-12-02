#include "Graphics/ISceneInstance.h"
#include "AnimBase.h"
#include "AnimBaseVFX.h"
#include "Animation/KeyedEntryList.h"
#include "CAppearance.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "GraphicsStructures/Object.h"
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
#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "CRules.h"
#include "ECResMan/ResMan.h"
#include "LodManager.h"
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

extern ECBase::ECString g_emptyString;

extern char DAT_00adef14[];

static __forceinline int NodeLength(const ECBase::ECString &tree, AnimBase *self, void *name)
{
    Graphics::IAnimatable *node = self->modelLods->currentModel->AsAnimatable();
    int r = (int)(node->GetClipLength((ECBase::ECString *)name, &tree) * 1000.0);
    return r;
}

static __forceinline void SetNamedAnimation(AnimBase *self, int animId, float blend, const ECBase::ECString &name,
                                            const ECBase::ECString &treeName)
{
    self->SetCurrentAnimation(animId, 1.0f, blend, 0.0f, (void *)&name, (void *)&treeName, true);
}

template <> void std::vector<Math::Float4>::push_back(const Math::Float4 &value);
template <> void ECBase::PoolString::resize(ECBase::PoolString::size_type);
template <> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;
template <> std::vector<TintBlock>::size_type std::vector<TintBlock>::size() const;

static __forceinline void SetVector4Array(Graphics::IRenderableNode *node, const ECBase::ECString &name,
                                          ECBase::ECDynArray<Math::Float4> *values)
{
    static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
        ->SetVector4ArrayParameter((ECBase::ECString *)&name, values, false);
}

extern CRules *g_rules;

extern const unsigned int DAT_00AF046C;

static __forceinline const Vector3 &GetZeroVector()
{
    __pragma(inline_depth(0)) const Vector3 &z = Vector3::Zero();
    __pragma(inline_depth(255)) return z;
}

static __forceinline const ECBase::ECString &TreeNameAt(ECBase::ECDynArray<ECBase::ECString> &names, unsigned int i)
{
    ECBase::ECString *begin = (ECBase::ECString *volatile &)names.RawFirstRef();
    unsigned int count = begin == 0 ? 0 : (unsigned int)(names.RawLastRef() - begin);
    if (i < count)
    {
        return *((ECBase::ECString *volatile &)names.RawFirstRef() + i);
    }
    return ECBase::ECDynArray<ECBase::ECString>::s_default;
}

static __forceinline int ReadEventListOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline Gff4::ListReader ReadEventList(Gff4::StructReader &reader, Gff4::Field *field)
{
    Gff4::ListReader result;
    int offset;
    if (field && (offset = ReadEventListOffset(field->unk08, reader.dataPtr)) != -1)
    {
        result.elementType = static_cast<unsigned short>(field->typeWord);
        result.imageAddress = reinterpret_cast<int>(reader.image);
        result.base = reinterpret_cast<char *>(reader.image) + reader.image->dataBase + offset;
        result.imageSize = reader.imageSize;
    }
    else
    {
        result.base = 0;
        result.imageAddress = 0;
        result.imageSize = 0;
        result.elementType = static_cast<unsigned int>(-1);
    }
    return result;
}

static __forceinline bool HasTreeSuffix(const ECBase::ECString &name, const wchar_t *extension)
{
    ECBase::ECString suffix(extension);
    return name.EndsWithNoCase(suffix, 4);
}

// FUNCTION: 0x00A5DA60
bool AnimBase::PlayVoice(const ECBase::ECString &faceAnim, const ECBase::ECString &faceGroup,
                         const ECBase::ECString &eventName, bool faceSync, bool keepPrevious,
                         ECBase::ECString *reverbPreset)
{
    if (!eventName.empty() && keepPrevious && voiceEvent && voiceEvent->IsPlaying(1))
        return false;
    if (!keepPrevious)
    {
        StopVoice(false, false);
        SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&eventName));
    }
    SoundEventInstance *event = new SoundEventInstance;
    if (!event->Resolve(eventName, false, false, keepPrevious))
    {
        delete event;
        return false;
    }
    if (keepPrevious)
    {
        StopVoice(false, false);
        SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&eventName));
    }
    voiceEvent = event;
    if (reverbPreset)
        event->SetReverbPresetName(*reverbPreset);
    if (voiceEmitter == 0)
    {
        voiceEmitter = new SoundEmitter;
        {
            Quaternion orientation;
            voiceEmitter->SetFromRotation(static_cast<Quaternion *>(GetOrientation(&orientation)));
        }
        if (voiceAtListener)
        {
            Math::Vector4f listener;
            voiceEmitter->SetPosition(SoundManager::Get()->GetListenerPosition(&listener));
        }
        else
        {
            Math::Vector4f offset;
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 1.8f;
            Math::Vector4f cur;
            Math::Vector4f pos;
            pos.v = _mm_add_ps(static_cast<Math::Vector4f *>(GetPosition(&cur))->v, offset.v);
            voiceEmitter->SetPosition(&pos);
        }
    }
    voiceEmitter->AttachInstance(voiceEvent);
    if (voiceEvent != 0 && !faceAnim.empty() && !faceGroup.empty())
    {
        Graphics::IBaseObject *model = modelLods->currentModel;
        if (model)
        {
            FacialAnimation::IFaceAnimatable *face = model->AsFaceAnimatable();
            if (face)
            {
                FacialAnimation::FacialAnimationPlayer *player = face->GetFacialAnimationPlayer();
                if (player)
                {
                    if (FacialAnimation::FacialAnimationManager::Get()->LoadAnimSet(
                            const_cast<ECBase::ECString *>(&faceAnim)))
                    {
                        faceAnimName = faceAnim;
                        if (player->PlayAnimation(const_cast<ECBase::ECString *>(&faceAnim),
                                                  const_cast<ECBase::ECString *>(&faceGroup), faceSync ? voiceEvent : 0,
                                                  0, 0))
                            return true;
                    }
                }
            }
        }
        return voiceEvent->Start(0, false);
    }
    return false;
}

// From src/Animation/0x0069F620_AnimBase_SetWeightRequest.cpp
// FUNCTION: 0x0069F620
void AnimBase::SetWeightRequest(int slot, int mode, float value, float blend)
{
    weightRequests.SetRequest(slot, mode, value, blend);
}

// From src/Animation/0x006A1180_AnimBase_LoadAppearanceModels.cpp
// FUNCTION: 0x006A1180
bool AnimBase::LoadAppearanceModels(void *animBase, void *nameList, int mask, int unused, void *appearance)
{
    AnimBase *self = (AnimBase *)animBase;
    void *g = 0;
    Math::Vector4f position;
    Math::Vector4f rotation;
    volatile bool result;
    unsigned int key;

    key = 0xffffffff;
    if (appearance != 0)
    {
        CAppearance *ap = static_cast<CAppearance *>(appearance);
        if (ap->originalAppearanceType == ap->appearanceType)
        {
            g = KeyedEntryList::TakeByKey(mask, &key);
        }
        else
        {
            KeyedEntryList::Replace(mask, self->modelLods->currentModel, self->ownerLodLevel);
        }
    }
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 1.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    bool success = self->LoadModels(nameList, mask, mask, 2, &position.x, &rotation.x, unused, g);
    result = success;
    if (g != 0 && key != 0xffffffff)
    {
        self->SetOwnerLodLevel(key);
        return result;
    }
    return success;
}

// FUNCTION: 0x006A1470
bool __cdecl AnimBase::LoadAppearanceTree(AnimBase *animBase, int row, int arg3, unsigned int columnHash,
                                          unsigned char gender, unsigned char gender2, unsigned char isOverride)
{
    ECBase::ECString oldTree;
    ECBase::ECString newTree;
    bool hasOld = g_rules->GetString(2, row, columnHash, &oldTree);
    bool hasNew = g_rules->GetString(2, arg3, columnHash, &newTree);
    bool changed = false;

    if (hasOld && gender2 == 2 && oldTree.size() != 0)
    {
        unsigned int idx = oldTree.find(L'.', 0);
        if (idx != 0xffffffff)
        {
            ECBase::ECString femTree = oldTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree))
            {
                oldTree = femTree;
            }
        }
    }
    if (hasNew && gender == 2 && newTree.size() != 0)
    {
        unsigned int idx = newTree.find(L'.', 0);
        if (idx != 0xffffffff)
        {
            ECBase::ECString femTree = newTree.Left(idx) + L"_fem.anb";
            if (ECResMan::Manager()->HasResource(&femTree))
            {
                newTree = femTree;
            }
        }
    }
    bool diff = oldTree != &newTree;
    int position = 0;
    if (hasOld && (!hasNew || diff))
    {
        position = animBase->FindTreeIndex(oldTree);
        animBase->RemoveTree(&oldTree, 0xf);
        changed = true;
    }
    if (hasNew)
    {
        unsigned int flags = 0x0f;
        if (isOverride != 0)
        {
            flags = 0x1f;
        }
        animBase->AddTree(newTree, flags);
        if (changed)
        {
            animBase->SetBlendTreePriority(&newTree, position);
        }
        changed = true;
    }
    return changed;
}

// From src/Animation/0x00A385B0_AnimBase_ClipEventsEntry_ClipEventsEntry.cpp
// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString &clipName, unsigned id)
    : listData(0), listImage(0), listImageSize(0), listType(0), animId(id), valid(0)
{
    resource = Resources::Find((void *)&(clipName + L".evt"), DAT_00AF046C);
    if (resource.resource)
    {
        unsigned size = resource.Size();
        Gff4::ImageView view;
        view.data = resource.Data();
        view.size = size;
        if (view.IsValid())
        {
            Gff4::StructReader sr = view.GetRootStructReader();
            Gff4::Field *fld = sr.GetTemplateView().FindFieldById(0xfb4);
            *reinterpret_cast<Gff4::ListReader *>(&listData) = ReadEventList(sr, fld);
            if (listData)
            {
                valid = 1;
                unsigned idx = const_cast<ECBase::ECString &>(clipName).rfind(L".");
                unsigned count = clipName.size() - idx - 1;
                name = const_cast<ECBase::ECString &>(clipName).Right(count);
            }
        }
    }
}

// From src/Animation/0x00A5C7F0_AnimBase_AddModelToScene.cpp
// FUNCTION: 0x00A5C7F0
void AnimBase::AddModelToScene(void *model)
{
    if (sceneInstance != 0 && model != 0)
    {
        GraphicsStructures::Object *obj =
            &static_cast<GraphicsStructures::Object &>(*static_cast<Graphics::IBaseObject *>(model));
        if (obj->GetScene() == 0)
        {
            sceneInstance->AddObject(static_cast<Graphics::IBaseObject *>(model), true);
        }
    }
}

// From src/Animation/0x00A5C830_AnimBase_HasSceneInstance.cpp
// FUNCTION: 0x00A5C830
bool AnimBase::HasSceneInstance()
{
    return sceneInstance != 0;
}

// From src/Animation/0x00A5C840_AnimBase_SetWeightById.cpp
// FUNCTION: 0x00A5C840
bool AnimBase::SetWeightById(unsigned int animId, float weight, float blendTime, void *extra)
{
    bool found = false;
    if (animId == 0)
    {
        return false;
    }
    void *name = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
    if (found)
    {
        found = SetWeight(name, weight, blendTime, extra);
    }
    return found;
}

// From src/Animation/0x00A5C8A0_AnimBase_SetBlendCurveById.cpp
// FUNCTION: 0x00A5C8A0
bool AnimBase::SetBlendCurveById(unsigned int animId, void *curve, bool fadeIn, void *extra)
{
    bool found = false;
    if (animId == 0)
    {
        return false;
    }
    void *name = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
    if (found)
    {
        found = SetBlendCurve(name, curve, fadeIn, extra);
    }
    return found;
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

// From src/Animation/0x00A5C980_AnimBase_SetAnimationTimeById.cpp
// FUNCTION: 0x00A5C980
bool AnimBase::SetAnimationTimeById(int animId, float time)
{
    bool found = false;
    if (animId == 0)
        return false;
    void *clip = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
    bool result = found;
    if (result)
        result = SetAnimationTime(clip, time, 0, 0);
    return result;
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
    if (voiceEvent != 0)
    {
        if (voiceEvent->IsPlaying(1))
        {
            return true;
        }
    }
    return false;
}

// From src/Animation/0x00A5CA00_AnimBase_ReleaseTransitionMap.cpp
// FUNCTION: 0x00A5CA00
void AnimBase::ReleaseTransitionMap()
{
    if (transitionMap != 0)
    {
        transitionMap->Release();
        transitionMap = 0;
    }
}

// From src/Animation/0x00A5CA20_AnimBase_FormatModelKey.cpp
// FUNCTION: 0x00A5CA20
void AnimBase::FormatModelKey(unsigned int value, ECBase::ECString *dest)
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
    for (int i = 0; i < 4; ++i)
    {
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
    if (unavailableLevels != levels)
    {
        if (modelLods != 0)
        {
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
void AnimBase::CallModelSlot37(Graphics::IBaseObject *model, int arg)
{
    if (model != 0)
    {
        model->SetRoom((void *)arg);
    }
}

// From src/Animation/0x00A5CB50_AnimBase_HasAnimationByName.cpp
// FUNCTION: 0x00A5CB50
bool AnimBase::IsAnimationLoaded(void *name, void *treeName)
{
    return modelLods->currentModel->AsAnimatable()->HasAnimationNode(*(const ECBase::ECString *)name,
                                                                     *(const ECBase::ECString *)treeName);
}

// From src/Animation/0x00A5CB70_AnimBase_AddToScene.cpp
// FUNCTION: 0x00A5CB70
void AnimBase::AddToScene(void *scene)
{
    if (scene != 0)
    {
        sceneInstance = (Graphics::ISceneInstance *)scene;
        void *model = modelLods->currentModel;
        if (model != 0)
        {
            sceneInstance->AddObject(static_cast<Graphics::IBaseObject *>(model), true);
        }
    }
}

// From src/Animation/0x00A5CBA0_AnimBase_GetSceneInstance.cpp
// FUNCTION: 0x00A5CBA0
void *AnimBase::GetSceneInstance()
{
    Graphics::IBaseObject *cur = modelLods->currentModel;
    void *result = 0;
    if (cur != 0)
    {
        GraphicsStructures::Object *o = static_cast<GraphicsStructures::Object *>(cur);
        if (o->GetScene() != 0)
        {
            result = o->GetScene();
        }
    }
    return result;
}

// From src/Animation/0x00A5CBE0_AnimBase_SetFacingFromDirection.cpp
// FUNCTION: 0x00A5CBE0
bool AnimBase::SetFacingFromDirection(Vector3 *direction, bool useElevation)
{
    Graphics::IBaseObject *cur = modelLods->currentModel;
    if (cur != 0)
    {
        GraphicsStructures::Object *base = &static_cast<GraphicsStructures::Object &>(*cur);
        if (base != 0)
        {
            Graphics::IRenderable *part = static_cast<Graphics::IRenderable *>(base);
            Quaternion q = part->GetOrientation();
            float yaw = Vector3::ToAngle(*direction);
            float pitch = useElevation ? Vector3::Elevation(direction) : Quaternion::Pitch(&q);
            float roll = Quaternion::Roll(q);
            Quaternion out;
            Graphics::IBaseObject *model = static_cast<Graphics::IBaseObject *>(base);
            model->SetOrientation(Quaternion::FromYawPitchRoll(&out, yaw, pitch, roll));
            return true;
        }
    }
    return false;
}

// From src/Animation/0x00A5CCC0_AnimBase_SetOrientation.cpp
// FUNCTION: 0x00A5CCC0
bool AnimBase::SetOrientation(void *orientation)
{
    Graphics::IBaseObject *model = modelLods->currentModel;
    bool result = false;
    if (model)
    {
        model->SetOrientation(static_cast<const Quaternion *>(orientation));
        result = true;
    }
    SoundEmitter *emitter = voiceEmitter;
    if (emitter)
    {
        emitter->SetFromRotation(static_cast<const Quaternion *>(orientation));
    }
    return result;
}

// From src/Animation/0x00A5CD00_AnimBase_GetOrientation.cpp
// FUNCTION: 0x00A5CD00
void *AnimBase::GetOrientation(void *outQuat)
{
    Quaternion *out = (Quaternion *)outQuat;
    AnimModelLods *lods = modelLods;
    void *model = lods->currentModel;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    if (model)
    {
        *out = lods->currentModel->GetOrientation();
    }
    return outQuat;
}

// From src/Animation/0x00A5CD50_AnimBase_SetPosition_Math_Vector4f.cpp
// FUNCTION: 0x00A5CD50
bool AnimBase::SetPosition(Math::Vector4f *position)
{
    bool result = false;
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        m->SetPlaceXYZ(&position->x);
        result = true;
    }
    SoundEmitter *e = voiceEmitter;
    if (e != 0 && !voiceAtListener)
    {
        __m128 p = position->v;
        Math::Vector4f v(0.0f, 0.0f, 1.8f);
        v.v = _mm_add_ps(p, v.v);
        e->SetPosition(v);
    }
    return result;
}

// From src/Animation/0x00A5CDF0_AnimBase_SetPosition_Vector3.cpp
// FUNCTION: 0x00A5CDF0
bool AnimBase::SetPosition(Vector3 *position)
{
    Math::Vector4f p;
    bool result = false;
    AnimModelLods *lods = modelLods;
    if (lods->currentModel != 0)
    {
        Graphics::IBaseObject *model = (Graphics::IBaseObject *volatile &)lods->currentModel;
        p.x = position->x;
        p.y = position->y;
        p.z = position->z;
        p.w = 1.0f;
        model->SetPlaceTeleport(&p);
        result = true;
    }
    SoundEmitter *emitter = voiceEmitter;
    if (emitter != 0 && !voiceAtListener)
    {
        __m128 cur = *(__m128 *)position;
        p.x = 0.0;
        p.y = 0.0;
        p.z = 1.8f;
        cur = _mm_add_ps(cur, *(__m128 *)&p);
        *(__m128 *)&p = cur;
        if (Vector3::NotEquals((Vector3 *)&emitter->position, (Vector3 *)&p))
        {
            Math::Vector4f *dst = &emitter->position;
            *(__m128 *)dst = *(__m128 *)&p;
            emitter->dirty = 1;
        }
    }
    return result;
}

// From src/Animation/0x00A5CEB0_AnimBase_LoadModel.cpp
// FUNCTION: 0x00A5CEB0
bool AnimBase::LoadModel(void *a, unsigned int name, int b, int c, Math::Vector4f *d, void *e, int f)
{
    ECBase::ECString key;
    FormatModelKey(name, &key);
    bool ok = modelLods->LoadModel(a, key, name, b, c, f);
    if (ok)
    {
        SetPosition(d);
        SetOrientation(e);
    }
    return ok;
}

// From src/Animation/0x00A5CF90_AnimBase_LoadModels.cpp
// FUNCTION: 0x00A5CF90
bool AnimBase::LoadModels(void *a, unsigned int b, int name, int c, void *d, void *e, int f, void *g)
{
    ECBase::ECString key;
    FormatModelKey(b, &key);
    bool ok = modelLods->LoadModels(a, key, b, name, c, f, g);
    if (ok)
    {
        SetPosition(static_cast<Math::Vector4f *>(d));
        SetOrientation(e);
    }
    return ok;
}

// From src/Animation/0x00A5D070_AnimBase_AddModelByName.cpp
// FUNCTION: 0x00A5D070
bool AnimBase::AddModelByName(ECBase::ECString *name, int flag)
{
    // The startup initializer 0x00AD4B20 constructs L"M1" in this storage;
    // 0x00AD4B40 copies its size to the length.
    __declspec(align(4)) static unsigned char s_m1Suffix[sizeof(ECBase::ECString)];
    static int s_m1SuffixLength;

    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model)
    {
        if (((ECBase::ECString &)name->Right(s_m1SuffixLength)) == *reinterpret_cast<ECBase::ECString *>(s_m1Suffix))
        {
            bool result = true;
            for (int i = 1;; ++i)
            {
                int n = name->size() - s_m1SuffixLength + 1;
                ECBase::ECString s = name->Left(n);
                s.append((long)i);
                Graphics::IRenderableNode *p = modelLods->currentModel->FindRenderableNodeByName(&s);
                if (!p)
                    break;
                result &= SetTintMaskColors(p, (void *)flag);
            }
            return result;
        }
        Graphics::IRenderableNode *p = modelLods->currentModel->FindRenderableNodeByName(name);
        if (p)
            return SetTintMaskColors(p, (void *)flag);
    }
    return false;
}

// From src/Animation/0x00A5D210_AnimBase_SetTintMask.cpp
// FUNCTION: 0x00A5D210
bool AnimBase::SetTintMask(void *meshName, void *texture)
{
    const ECBase::ECString *textureName = (const ECBase::ECString *)texture;
    if (!textureName->empty())
    {
        Graphics::IRenderableNode *node =
            modelLods->currentModel->FindRenderableNodeByName((const ECBase::ECString *)meshName);
        if (node != 0)
        {
            static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
                ->SetTextureParameter(L"mml_tTintMask", *textureName);
        }
    }
    return true;
}

// From src/Animation/0x00A5D2B0_AnimBase_ForwardAnimatable9C.cpp
// FUNCTION: 0x00A5D2B0
void AnimBase::ForwardAnimatable9C()
{
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        Graphics::IAnimatable *s = m->AsAnimatable();
        if (s != 0)
        {
            s->ResetHeadBaseNodeToRest();
        }
    }
}

// From src/Animation/0x00A5D2E0_AnimBase_StopAnimationById.cpp
// FUNCTION: 0x00A5D2E0
bool AnimBase::StopAnimationById(int id)
{
    bool flag = false;
    void *clip;
    if (id == 0)
    {
        return false;
    }
    clip = GdaTables::GetAnimName(id, reinterpret_cast<unsigned char *>(&flag));
    bool result = flag;
    if (modelLods->currentModel != 0 && result == true)
    {
        result = StopAnimation(*(ECBase::ECString *)clip, 0);
    }
    return result;
}

// From src/Animation/0x00A5D330_AnimBase_ForwardAnimatable30.cpp
// FUNCTION: 0x00A5D330
void AnimBase::ForwardAnimatable30(int arg)
{
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m)
    {
        Graphics::IAnimatable *p = m->AsAnimatable();
        if (p)
        {
            p->SetAnimationScaleVector(reinterpret_cast<const Math::Vector4f *>(arg));
        }
    }
}

// FUNCTION: 0x00A5D360
bool AnimBase::StopVoice(bool deleteEmitter, bool cancelFade)
{
    bool result = true;
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        FacialAnimation::IFaceAnimatable *c = m->AsFaceAnimatable();
        if (c != 0)
        {
            FacialAnimation::FacialAnimationPlayer *p = c->GetFacialAnimationPlayer();
            if (p != 0)
            {
                unsigned char r = (unsigned char)p->StopAnimation(false, true);
                result = (r & 1) != 0;
                if (cancelFade)
                {
                    p->CancelFadeOut();
                }
            }
        }
    }
    SoundEventInstance *ev = voiceEvent;
    if (ev != 0)
    {
        delete ev;
        voiceEvent = 0;
    }
    if (deleteEmitter)
    {
        SoundEmitter *em = voiceEmitter;
        if (em != 0)
        {
            delete em;
            voiceEmitter = 0;
        }
    }
    if (faceAnimName.size() != 0)
    {
        FacialAnimation::FacialAnimationManager *mgr = FacialAnimation::FacialAnimationManager::Get();
        mgr->UnloadAnimSet(&faceAnimName);
    }
    faceAnimName = g_emptyString;
    return result;
}

// From src/Animation/0x00A5D440_AnimBase_IsVoiceFinished.cpp
// FUNCTION: 0x00A5D440
bool AnimBase::IsVoiceFinished()
{
    if (voiceEvent != 0)
    {
        if (voiceEvent->IsPlaying(1))
            return false;
    }
    AnimModelLods *lods = modelLods;
    Graphics::IBaseObject *child = lods->currentModel;
    if (child != 0)
    {
        FacialAnimation::IFaceAnimatable *a = child->AsFaceAnimatable();
        if (a != 0)
        {
            FacialAnimation::FacialAnimationPlayer *b = a->GetFacialAnimationPlayer();
            if (b != 0)
                return b->IsPlaying() == 0;
        }
    }
    return true;
}

// From src/Animation/0x00A5D4A0_AnimBase_SetModelVisibleFlag.cpp
// FUNCTION: 0x00A5D4A0
void AnimBase::SetModelVisibleFlag()
{
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        m->SetFlagBits(0x20);
        modelLods->currentModel->SetTransformsDirty(true);
    }
}

// From src/Animation/0x00A5D4D0_AnimBase_GetVoiceLength.cpp
// FUNCTION: 0x00A5D4D0
float AnimBase::GetVoiceLength()
{
    Graphics::IBaseObject *lod = modelLods->currentModel;
    if (lod != 0)
    {
        FacialAnimation::IFaceAnimatable *m = lod->AsFaceAnimatable();
        if (m != 0)
        {
            FacialAnimation::FacialAnimationPlayer *a = m->GetFacialAnimationPlayer();
            if (a != 0 && a->IsPlaying())
            {
                return a->GetAnimDuration();
            }
        }
    }
    if (voiceEvent != 0)
    {
        if (voiceEvent->IsPlaying(1))
        {
            union {
                unsigned __int64 q;
                struct
                {
                    unsigned lo;
                    unsigned hi;
                } p;
            } len;
            len.p.lo = 0;
            len.p.hi = 0;
            if (voiceEvent->GetLengthMs(&len.q, false))
            {
                return (float)((double)(unsigned __int64)len.q / 1000.0);
            }
        }
    }
    return 0.0f;
}

// From src/Animation/0x00A5D5A0_AnimBase_LoadTransitionMap.cpp
// FUNCTION: 0x00A5D5A0
void AnimBase::LoadTransitionMap(void *name)
{
    AnimTbi *tbi = AnimTbi::Acquire(*static_cast<const ECBase::ECString *>(name));
    if (transitionMap != 0)
    {
        ReleaseTransitionMap();
    }
    transitionMap = tbi;
}

// FUNCTION: 0x00A5D5D0
char AnimBase::LodLevelFromBand(int level, bool band)
{
    bool changed = false;
    unsigned int unavailable = UnavailableLevels();
    const int *row = reinterpret_cast<const int *>(LodManager::LevelOrderRow(level));
    int &selectedLevel = level;
    int i = 0;
    do
    {
        int candidate = row[i];
        if ((unavailable & (1 << candidate)) == 0)
        {
            selectedLevel = candidate;
            break;
        }
        ++i;
    } while (i < 4);
    if (selectedLevel != ownerLodLevel)
    {
        ownerLodLevel = selectedLevel;
        modelLods->ReloadModel(band);
        changed = true;
    }
    return changed;
}

// From src/Animation/0x00A5D640_AnimBase_SetOwnerLodLevel.cpp
// FUNCTION: 0x00A5D640
void AnimBase::SetOwnerLodLevel(int level)
{
    ownerLodLevel = level;
    if (modelLods != 0)
    {
        modelLods->ownerLodLevel = level;
    }
}

// From src/Animation/0x00A5D660_AnimBase_OnModelActivated.cpp
// FUNCTION: 0x00A5D660
void AnimBase::OnModelActivated(int state)
{
    if (state == 0)
    {
        AddModelToScene(modelLods->currentModel);
        ResetGore();
    }
    void(__cdecl * cb)(unsigned int, int) = modelActivatedCallback;
    currentLodLevel = ownerLodLevel;
    if (cb != 0)
    {
        cb(modelActivatedCallbackArg, state);
    }
    if (state == 1)
    {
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

// From src/Animation/0x00A5D720_AnimBase_ClearModelFlags.cpp
// FUNCTION: 0x00A5D720
void AnimBase::ClearModelFlags(unsigned bits)
{
    modelLods->currentModel->ClearFlagBits(bits);
}

// From src/Animation/0x00A5D730_AnimBase_SetTintColor.cpp
// FUNCTION: 0x00A5D730
void AnimBase::SetTintColor(const Vector3 *color, bool skipCompare)
{
    if (!skipCompare && !Vector3::NotEquals(color, &tintColor))
    {
        return;
    }
    volatile float *dst = &tintColor.x;
    dst[0] = color->x;
    dst[1] = color->y;
    dst[2] = color->z;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        model->SetTintColor((void *)color);
    }
}

// From src/Animation/0x00A5D780_AnimBase_SetColorAlpha.cpp
// FUNCTION: 0x00A5D780
void AnimBase::SetColorAlpha(float a)
{
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        m->SetTintAlpha(&a);
    }
}

// From src/Animation/0x00A5D7A0_AnimBase_SetColor.cpp
// FUNCTION: 0x00A5D7A0
void AnimBase::SetColor(void *vec4)
{
    if (Math::VectorUA4f::NotEquals4(static_cast<float *>(vec4), &color.x))
    {
        color.Math::VectorUA4f::VectorUA4f(vec4);
        Graphics::IBaseObject *model = modelLods->currentModel;
        if (model != 0)
        {
            // Slot 70 takes a tint pointer. The shared IBaseObject header still
            // declares it without arguments.
            typedef void(__thiscall * SetTint)(Graphics::IBaseObject *, const void *);
            reinterpret_cast<SetTint>((*reinterpret_cast<void ***>(model))[70])(model, vec4);
        }
    }
}

// FUNCTION: 0x00A5D7E0
void AnimBase::ForwardModel134(int arg)
{
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        reinterpret_cast<void(__thiscall *)(Graphics::IBaseObject *, int)>((*reinterpret_cast<void ***>(m))[77])(m,
                                                                                                                 arg);
    }
}

// FUNCTION: 0x00A5D800
unsigned int AnimBase::GetModelStateBits()
{
    unsigned int r = 0;
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        Physics::PhysicsObject *p = static_cast<GraphicsStructures::Object &>(*m).physicsObject;
        if (p != 0)
        {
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
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        Graphics::IAnimatable *s = m->AsAnimatable();
        if (s != 0)
        {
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
bool AnimBase::HasAnimationById(unsigned int id, void *arg)
{
    bool result = false;
    if (id == 0)
    {
        return false;
    }
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        if (model->AsAnimatable())
        {
            unsigned char found = 0;
            ECBase::ECString *name = GdaTables::GetAnimName(id, reinterpret_cast<unsigned char *>(&found));
            if (found != 0)
            {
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
    Graphics::ISceneInstance *scene = (Graphics::ISceneInstance *)(GetSceneInstance());
    if (scene != 0)
    {
        scene->RemoveObject(modelLods->currentModel, 0);
    }
    sceneInstance = 0;
}

// From src/Animation/0x00A5D9B0_AnimBase_GetPosition.cpp
// FUNCTION: 0x00A5D9B0
void *AnimBase::GetPosition(void *outPosition)
{
    Math::Vector4f *__restrict out = (Math::Vector4f *)outPosition;
    AnimModelLods *lods = modelLods;
    float zero = 0.0f;
    out->x = zero;
    out->y = zero;
    out->z = zero;
    if (lods->currentModel)
    {
        Math::Vector4f v;
        const Math::Vector4f *p = &static_cast<const Math::Vector4f &>(lods->currentModel->GetPlace());
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
        v.w = p->w;
        v.NormalizeW();
        out->v = v.v;
    }
    return outPosition;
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
    if (index >= 0)
    {
        do
        {
            void *tree;
            if ((unsigned int)index < treeNames.InlineSize())
            {
                tree = &treeNames.RawFirst()[index];
            }
            else
            {
                tree = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            }
            result = result & this->RemoveTree(tree, 5);
            --index;
        } while (index >= 0);
    }
    ReleaseTransitionMap();
    return result;
}

static __forceinline TintBlock *OverrideAtChest(ECBase::ECDynArray<TintBlock> *vec, const volatile unsigned int &i,
                                                unsigned int offset)
{
    TintBlock *first = vec->RawFirst();
    if (first != 0)
    {
        unsigned int n = static_cast<unsigned int>(vec->RawLast() - first);
        if (i < n)
        {
            return reinterpret_cast<TintBlock *>(reinterpret_cast<char *>((TintBlock *volatile &)vec->RawFirstRef()) +
                                                 offset);
        }
    }
    return &ECBase::ECDynArray<TintBlock>::s_default;
}

static __forceinline TintBlock *OverrideChecked(ECBase::ECDynArray<TintBlock> *vec, unsigned int i, unsigned int offset)
{
    unsigned int count = vec->RawFirst() ? static_cast<unsigned int>(vec->RawLast() - vec->RawFirst()) : 0;
    if (i >= count)
    {
        _invalid_parameter_noinfo();
    }
    return reinterpret_cast<TintBlock *>(reinterpret_cast<char *>(vec->RawFirst()) + offset);
}

static __forceinline TintBlock *OverrideAt(ECBase::ECDynArray<TintBlock> *vec, unsigned int i, unsigned int offset)
{
    unsigned int n = vec->RawFirst() ? static_cast<unsigned int>(vec->RawLast() - vec->RawFirst()) : 0;
    if (i < n)
    {
        return OverrideChecked(vec, i, offset);
    }
    return &ECBase::ECDynArray<TintBlock>::s_default;
}

// FUNCTION: 0x00A5DEC0
bool AnimBase::ApplyMaterialOverrides(std::vector<TintBlock> *overrides)
{
    // The startup initializer constructs ArmorM1, RobeM1 and ClothesM1 in this
    // storage.
    __declspec(align(4)) static unsigned char s_chestNodeNames[3][sizeof(ECBase::ECString)];
    if (modelLods->currentModel != 0)
    {
        ECBase::ECDynArray<TintBlock> *vec = reinterpret_cast<ECBase::ECDynArray<TintBlock> *>(overrides);
        unsigned int i = 0;
        if (i < vec->size())
        {
            unsigned int offset = 0;
            do
            {
                TintBlock *block = OverrideAt(vec, i, offset);
                bool chest = block->name == L"<chest>";
                if (chest)
                {
                    const ECBase::ECString *name = reinterpret_cast<const ECBase::ECString *>(s_chestNodeNames);
                    const unsigned namesSize = sizeof(s_chestNodeNames);
                    for (unsigned nameOffset = 0; nameOffset < namesSize; nameOffset += sizeof(*name), ++name)
                    {
                        Graphics::IRenderableNode *node = modelLods->currentModel->FindRenderableNodeByName(name);
                        if (node != 0)
                        {
                            TintBlock *tint = OverrideAtChest(vec, i, offset);
                            SetTintMaskColors(node, tint);
                            break;
                        }
                    }
                }
                else
                {
                    Graphics::IBaseObject *model = modelLods->currentModel;
                    const TintBlock &tint = *OverrideAt(vec, i, offset);
                    Graphics::IRenderableNode *node = model->FindRenderableNodeByName(&tint.name);
                    if (node != 0)
                    {
                        TintBlock *t = OverrideAt(vec, i, offset);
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
void AnimBase::SwapTreesIfOutOfOrder(ECBase::ECString *a, ECBase::ECString *b)
{
    Multithreading::ScopedLock lock(&mutex, true);
    int index = treeNames.IndexOf(*a);
    int index2 = treeNames.IndexOf(*b);
    if (index >= 0 && index2 >= 0 && index > index2)
    {
        *static_cast<ECBase::ECString *>(treeNames.At(index2)) = *a;
        *static_cast<ECBase::ECString *>(treeNames.At(index)) = *b;
    }
}

// FUNCTION: 0x00A5E150
int AnimBase::FindTreeIndex(const ECBase::ECString &name)
{
    ECBase::ECString s(name);
    if (s.EndsWithNoCase(L".anb", 4))
    {
        s.resize(s.size() - 4);
    }
    Multithreading::ScopedLock lock(&mutex, true);
    return treeNames.IndexOf(s);
}

// From src/Animation/0x00A5E390_AnimBase_GetNodeById.cpp
// FUNCTION: 0x00A5E390
AnimClip *AnimBase::GetNodeById(unsigned int animId)
{
    AnimClip *node = 0;
    WStringMap<void *>::Map::iterator end;
    if (animId == 0)
        return 0;
    {
        Multithreading::ScopedLock lock(&mutex, true);
        WStringMap<void *>::Map::iterator it;
        for (unsigned int i = 0; i < treeNames.InlineSize(); ++i)
        {
            const ECBase::ECString &name = treeNames[i];
            WStringMap<void *> *records = &treeRecords;
            it = records->map.find(name);
            end = records->map.end();
            void *&value = it != end ? it->second : records->defaultValue;
            TreeRecord *record = static_cast<TreeRecord *>(value);
            Map<int, AnimClip *> *cache;
            if (record && (cache = record->gadCache) != 0)
            {
                node = cache->FindValue(static_cast<int>(animId));
                if (node)
                    break;
            }
        }
    }
    return node;
}

// From src/Animation/0x00A5E500_AnimBase_FindNodeByAnimationId.cpp
// FUNCTION: 0x00A5E500
AnimBase::ClipEventsEntry *AnimBase::FindNodeByAnimationId(unsigned int animId)
{
    ClipEventsEntry *entry = 0;
    WStringMap<void *>::Map::iterator end;
    if (animId == 0)
        return 0;
    {
        Multithreading::ScopedLock lock(&mutex, true);
        WStringMap<void *>::Map::iterator it;
        for (unsigned int i = 0; i < treeNames.InlineSize(); ++i)
        {
            const ECBase::ECString &name = treeNames[i];
            WStringMap<void *> *records = &treeRecords;
            it = records->map.find(name);
            end = records->map.end();
            void *&value = it != end ? it->second : records->defaultValue;
            TreeRecord *record = static_cast<TreeRecord *>(value);
            if (!record)
                continue;
            Map<int, ClipEventsEntry *> *cache = record->eventsCache;
            if (cache)
            {
                entry = cache->FindValue(static_cast<int>(animId));
                if (entry)
                    break;
            }
        }
    }
    return entry;
}

// From src/Animation/0x00A5E670_AnimBase_PlayAnimationById.cpp
// FUNCTION: 0x00A5E670
bool AnimBase::PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend,
                                 void *treeName, bool startRootMotion)
{
    Quaternion orientation;
    bool found = false;
    if (animId == 0)
    {
        return false;
    }
    void *name = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
    if (found)
    {
        found = PlayAnimationByName(name, treeName, speed, startOffset, weight, blend);
        if (startRootMotion && found)
        {
            AnimClip *node = GetNodeById(animId);
            Math::Vector4f pos;
            rootMotion.Start(node, GetPosition(&pos), GetOrientation(&orientation), speed);
        }
    }
    return found;
}

// FUNCTION: 0x00A5E730
void *AnimBase::FindTreeNameForClip(const ECBase::ECString *clipName)
{
    void *found = 0;
    Graphics::IBaseObject *cur = modelLods->currentModel;
    Graphics::IAnimatable *m = 0;
    if (cur && (m = cur->AsAnimatable()))
    {
        Multithreading::ScopedLock lock(&mutex, true);
        for (unsigned int i = 0; i < treeNames.InlineSize(); ++i)
        {
            unsigned char *r = (unsigned char *)treeRecords.GetOrDefault(TreeNameAt(treeNames, i));
            if (r == 0 || r[0xc] == 0)
            {
                if (m->HasAnimationNode(*clipName, TreeNameAt(treeNames, i)))
                {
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
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        unsigned char flag = 0;
        ECBase::ECString *clipName = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&flag));
        if (flag != 0)
        {
            Graphics::IAnimatable *sub = model->AsAnimatable();
            if (sub != 0)
            {
                void *tree = FindTreeNameForClip(clipName);
                if (tree != 0)
                {
                    if (sub->IsAnimationNodeAdditive(clipName, tree))
                    {
                        result = 1;
                    }
                    else if (sub->IsAnimationNodeOverride(clipName, tree))
                    {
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
    if (modelLods->currentModel)
    {
        unsigned int id = animId;
        found = 0;
        ECBase::ECString *clip = GdaTables::GetAnimName(id, reinterpret_cast<unsigned char *>(&found));
        if (found)
        {
            Graphics::IAnimatable *obj = modelLods->currentModel->AsAnimatable();
            if (obj)
            {
                void *tree = FindTreeNameForClip(clip);
                if (tree)
                    result = obj->IsAnimationNodeLooping(clip, tree);
                else
                {
                    if (GdaTables::AnimTypeHasFlag(id, 1) == 1)
                        result = true;
                    else
                        result = false;
                }
            }
        }
    }
    else
    {
        if (GdaTables::AnimTypeHasFlag(animId, 1) == 1)
            result = true;
        else
            result = false;
    }
    return result;
}

// From src/Animation/0x00A5EE50_AnimBase_GetNodeLengthByName.cpp
// FUNCTION: 0x00A5EE50
int AnimBase::GetNodeLengthByName(void *param_1)
{
    void *tree = FindTreeNameForClip((const ECBase::ECString *)param_1);
    if (tree != 0)
    {
        Graphics::IAnimatable *node = modelLods->currentModel->AsAnimatable();
        return (int)(node->GetClipLength((ECBase::ECString *)param_1, tree) * 1000.0);
    }
    return NodeLength(L"", this, param_1);
}

// FUNCTION: 0x00A5EF30
bool AnimBase::SetBlendCurve(void *name, void *curve, bool fadeIn, void *treeName)
{
    bool result = false;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model)
    {
        Graphics::IAnimatable *node = model->AsAnimatable();
        if (node)
        {
            if (!treeName)
            {
                treeName = FindTreeNameForClip((const ECBase::ECString *)name);
                if (!treeName)
                    goto done;
            }
            result = reinterpret_cast<bool(__thiscall *)(Graphics::IAnimatable *, void *, void *, void *, bool)>(
                (*reinterpret_cast<void ***>(node))[20])(node, treeName, name, curve, fadeIn);
        }
    }
done:
    return result;
}

// FUNCTION: 0x00A5EFA0
float AnimBase::GetWeight(void *name, void *treeName)
{
    volatile float result = 0.0f;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *tree = model->AsAnimatable();
        if (tree != 0)
        {
            if (treeName == 0)
            {
                treeName = FindTreeNameForClip((const ECBase::ECString *)name);
            }
            if (treeName != 0)
            {
                result = tree->GetAnimationNodeWeight(treeName, *static_cast<const ECBase::ECString *>(name));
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
bool AnimBase::ForwardClipGroup40(void *clips, float a, float b)
{
    bool result = false;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *m2 = model->AsAnimatable();
        if (m2 != 0)
        {
            ECBase::ECDynArray<ECBase::ECString> *clipList = static_cast<ECBase::ECDynArray<ECBase::ECString> *>(clips);
            void *tree = clipList->At(0);
            tree = FindTreeNameForClip(static_cast<const ECBase::ECString *>(tree));
            if (tree != 0)
            {
                result = m2->PlayAnimationNodes(static_cast<ECBase::ECString *>(tree), clipList, a, b);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A5F090
bool AnimBase::SetSpeed(void *name, float rate, void *treeName)
{
    bool result = false;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *node = model->AsAnimatable();
        if (node != 0)
        {
            if (treeName == 0)
            {
                treeName = FindTreeNameForClip((const ECBase::ECString *)name);
            }
            if (treeName != 0)
            {
                result = node->SetAnimationNodeSpeed(treeName, name, rate);
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5F100_AnimBase_SetAnimationTime.cpp
// FUNCTION: 0x00A5F100
bool AnimBase::SetAnimationTime(void *clip, float t, void *tree, int flag)
{
    bool result = false;
    Graphics::IBaseObject *src = modelLods->currentModel;
    if (src != 0)
    {
        Graphics::IAnimatable *player = src->AsAnimatable();
        if (player != 0)
        {
            Multithreading::ScopedLock lock(&mutex, true);
            void *tr = tree;
            if (tr == 0 || !treeNames.Contains(*static_cast<ECBase::ECString *>(tr)))
            {
                tr = FindTreeNameForClip(static_cast<ECBase::ECString *>(clip));
            }
            if (tr != 0)
            {
                result = player->SeekAnimationNode(tr, clip, t, flag);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A5F1E0
int AnimBase::GetAnimationTime(void *name)
{
    int result = 0;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *tree = model->AsAnimatable();
        if (tree != 0)
        {
            void *clip = FindTreeNameForClip((const ECBase::ECString *)name);
            if (clip != 0)
            {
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
void AnimBase::FadeInTreeIfSilent(void *tree, float blend)
{
    float w = GetWeight(tree, 0);
    if (w <= 0.0f)
    {
        SetWeight(tree, 1.0f, blend, 0);
    }
}

// From src/Animation/0x00A5F2A0_AnimBase_SetRootWeightById.cpp
// FUNCTION: 0x00A5F2A0
void AnimBase::SetRootWeightById(int animId, float weight, float blend)
{
    if (animId != 0)
    {
        bool found = false;
        void *name = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
        if (found)
        {
            void *tree = FindTreeNameForClip((const ECBase::ECString *)(name));
            if (tree != 0)
            {
                SetWeight(tree, weight, blend, 0);
            }
        }
    }
}

// From src/Animation/0x00A5F300_AnimBase_SetRootBlendCurveById.cpp
// FUNCTION: 0x00A5F300
void AnimBase::SetRootBlendCurveById(int animId, void *curve, bool fadeIn)
{
    if (animId != 0)
    {
        bool found = false;
        void *name = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
        if (found)
        {
            void *tree = FindTreeNameForClip((const ECBase::ECString *)(name));
            if (tree != 0)
                SetBlendCurve(tree, curve, fadeIn, 0);
        }
    }
}

// FUNCTION: 0x00A5F350
void *AnimBase::FindBlendCurve(int idA, int idB, void *treeA, void *treeB)
{
    AnimBase *self = this;
    void *result = 0;
    Graphics::IBaseObject *model = self->modelLods->currentModel;
    if (model != 0 && self->transitionMap != 0)
    {
        Graphics::IAnimatable *lod = model->AsAnimatable();
        if (lod != 0)
        {
            void *clipA = GdaTables::GetAnimName(idA, reinterpret_cast<unsigned char *>(&idA));
            bool okB;
            void *clipB = GdaTables::GetAnimName(idB, reinterpret_cast<unsigned char *>(&okB));
            if ((char)idA != 0 && okB)
            {
                void *tA = treeA;
                if (treeA == 0)
                {
                    tA = self->FindTreeNameForClip(static_cast<const ECBase::ECString *>(clipA));
                }
                void *tB = treeB;
                if (treeB == 0)
                {
                    tB = self->FindTreeNameForClip(static_cast<const ECBase::ECString *>(clipB));
                }
                if (tA != 0 && tB != 0)
                {
                    void *curveA = lod->GetAnimationNodeClipName(tA, clipA);
                    void *curveB = lod->GetAnimationNodeClipName(tB, clipB);
                    if (curveA != 0 && curveB != 0)
                    {
                        result = self->transitionMap->FindBlendCurve(curveA, curveB);
                    }
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5F440_AnimBase_GetClipRootTreeName.cpp
// FUNCTION: 0x00A5F440
void *AnimBase::GetClipRootTreeName(int clipId)
{
    void *result = 0;
    bool found = false;
    void *name = GdaTables::GetAnimName(clipId, reinterpret_cast<unsigned char *>(&found));
    if (found)
    {
        result = FindTreeNameForClip((const ECBase::ECString *)(name));
    }
    return result;
}

// From src/Animation/0x00A5F480_AnimBase_SetNextAnimationIfNotLooping.cpp
// FUNCTION: 0x00A5F480
void AnimBase::SetNextAnimationIfNotLooping(unsigned int animId)
{
    if (!IsAnimationLooping(animId))
    {
        unsigned int t = GdaTables::GetAnimTransitionTo(animId);
        if (t != 0)
        {
            nextAnimId = (unsigned short)t;
        }
    }
}

// From src/Animation/0x00A5F7A0_AnimBase_GetNodeLengthById.cpp
// FUNCTION: 0x00A5F7A0
int AnimBase::GetNodeLengthById(unsigned int id)
{
    int result = 0;
    if (id == 0)
        return 0;
    AnimClip *clip = GetNodeById(id);
    if (clip)
    {
        result = clip->GetLengthMs();
    }
    else
    {
        Graphics::IBaseObject *model = modelLods->currentModel;
        if (model && model->AsAnimatable())
        {
            unsigned char found = 0;
            ECBase::ECString *name = GdaTables::GetAnimName(id, reinterpret_cast<unsigned char *>(&found));
            if (found)
                result = GetNodeLengthByName(name);
        }
    }
    return result;
}

// From src/Animation/0x00A5F810_AnimBase_GetWeightById.cpp
// FUNCTION: 0x00A5F810
float AnimBase::GetWeightById(int animId, void *treeName)
{
    float result = 0.0f;
    if (animId == 0)
    {
        return result;
    }
    int id = animId;
    *(unsigned char *)&animId = 0;
    void *name = GdaTables::GetAnimName(id, (unsigned char *)&animId);
    if ((char)animId != 0)
    {
        result = GetWeight(name, treeName);
    }
    return result;
}

// From src/Animation/0x00A5F860_AnimBase_PlayAnimationByName.cpp
// FUNCTION: 0x00A5F860
bool AnimBase::PlayAnimationByName(void *name, void *treeName, float speed, float startOffset, float weight,
                                   float blend)
{
    bool result = false;
    Graphics::IBaseObject *holder = modelLods->currentModel;
    if (holder != 0)
    {
        Graphics::IAnimatable *model = holder->AsAnimatable();
        if (model != 0)
        {
            Multithreading::ScopedLock lock(&mutex, true);
            void *tree = treeName;
            if (treeName == 0 || !treeNames.Contains(*static_cast<ECBase::ECString *>(treeName)))
            {
                tree = FindTreeNameForClip(static_cast<ECBase::ECString *>(name));
            }
            if (tree != 0)
            {
                if (!model->IsAnimationNodeAdditive(name, tree))
                {
                    FadeInTreeIfSilent(tree, blend);
                }
                result = model->PlayAnimationNode(tree, name, speed, startOffset);
                if (result)
                {
                    result = model->SetAnimationNodeWeight(tree, *static_cast<ECBase::ECString *>(name), weight, blend);
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A5F980_AnimBase_GetAnimationTimeById.cpp
// FUNCTION: 0x00A5F980
int AnimBase::GetAnimationTimeById(int animId)
{
    int result = 0;
    if (animId != 0)
    {
        bool found = false;
        void *name = GdaTables::GetAnimName(animId, reinterpret_cast<unsigned char *>(&found));
        if (found)
        {
            result = GetAnimationTime(name);
        }
    }
    return result;
}

// From src/Animation/0x00A5F9C0_AnimBase_PlayCurrentAnimation.cpp
// FUNCTION: 0x00A5F9C0
void AnimBase::PlayCurrentAnimation(float startOffset, bool startRootMotion)
{
    Quaternion orientation;
    unsigned char ok = 0;
    bool looping = IsAnimationLooping(currentAnimId);
    ECBase::ECString *prevTree = &previousRootTree;
    ECBase::ECString *curTree = &currentRootTree;
    bool idChanged = currentAnimId != previousAnimId;
    bool notEqual = !curTree->EqualsNoCase(prevTree);
    if (looping == true && !idChanged && !notEqual)
    {
        return;
    }
    if (currentAnimName.size() != 0)
    {
        ok = PlayAnimationByName(&currentAnimName, &currentRootTree, speed, startOffset, 1.0f, blend);
        if (startRootMotion && ok)
        {
            AnimClip *node = GetNodeById(currentAnimId);
            Math::Vector4f pos;
            rootMotion.Start(node, GetPosition(&pos), GetOrientation(&orientation), speed);
        }
    }
    else
    {
        PlayAnimationById(currentAnimId, speed, startOffset, 1.0f, blend, &currentRootTree, startRootMotion);
    }
    if (idChanged || notEqual)
    {
        void *curve = FindBlendCurve(previousAnimId, currentAnimId, prevTree, curTree);
        if (curve != 0)
        {
            SetBlendCurveById(previousAnimId, curve, false, prevTree);
            SetBlendCurveById(currentAnimId, curve, true, curTree);
            if (notEqual == true)
            {
                SetBlendCurve(prevTree, curve, false, 0);
                SetBlendCurve(curTree, curve, true, 0);
            }
        }
        else
        {
            if (treeNames.Contains(*prevTree))
            {
                SetWeightById(previousAnimId, 0.0f, blend, prevTree);
            }
            if (notEqual == true)
            {
                SetWeight(curTree, 1.0f, blend, 0);
                SetWeight(prevTree, 0.0f, blend, 0);
            }
        }
    }
    if (!looping)
    {
        const float *curve = static_cast<const float *>(FindBlendCurve(currentAnimId, nextAnimId, 0, 0));
        if (curve != 0)
        {
            ECBase::ECString *name = GdaTables::GetAnimName(currentAnimId, &ok);
            if (ok)
            {
                Graphics::IBaseObject *m = modelLods->currentModel;
                if (m != 0)
                {
                    Graphics::IAnimatable *part = m->AsAnimatable();
                    if (part != 0)
                    {
                        void *tree = FindTreeNameForClip(name);
                        if (tree != 0)
                        {
                            float start = curve[6]; // Start time is at offset 0x18 in the blend curve.
                            int len = GetNodeLengthById(currentAnimId);
                            float t = (float)len * 0.0010000000474974513 - start;
                            part->SetAnimationNodeNotifyTime(tree, name, t);
                        }
                    }
                }
            }
        }
    }
}

// From src/Animation/0x00A5FCC0_AnimBase_SetCurrentAnimation.cpp
// FUNCTION: 0x00A5FCC0
void AnimBase::SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void *name, void *treeName,
                                   bool startRootMotion)
{
    if (IsAnimationLooping(animId))
    {
        nextAnimId = animId;
    }
    previousAnimId = currentAnimId;
    previousRootTree = currentRootTree;
    currentAnimId = animId;
    currentAnimName = g_emptyString;
    if (((ECBase::ECString *)name)->size() == 0 && currentAnimId != 0)
    {
        currentAnimName = *(ECBase::ECString *)GdaTables::GetAnimNameOrEmpty(currentAnimId);
    }
    else
    {
        currentAnimName = *(ECBase::ECString *)name;
    }
    if (((ECBase::ECString *)treeName)->size() == 0)
    {
        currentRootTree = g_emptyString;
        void *found = FindTreeNameForClip(&currentAnimName);
        if (found != 0)
        {
            currentRootTree = *(ECBase::ECString *)found;
        }
    }
    else
    {
        currentRootTree = *(ECBase::ECString *)treeName;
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
bool AnimBase::CacheClipGad(Map<int, AnimClip *> *cache, const ECBase::ECString &clip, unsigned int hash)
{
    bool ok = false;
    const unsigned int id = hash;
    if (id != 0)
    {
        AnimClip *entry = cache->FindValue(static_cast<int>(id));
        if (entry == 0)
        {
            Resources res = Resources::Find((void *)&(clip + L".gad"), DAT_00AF046C);
            if (res.resource != 0)
            {
                entry = new AnimClip(res, id);
            }
        }
        if (entry != 0)
        {
            if (static_cast<unsigned char>(reinterpret_cast<Gff4::StructReader *>(entry)->HasGff4Header()) != 0)
            {
                std::pair<const int, AnimClip *> item(id, entry);
                ok = cache->entries.insert(item).second;
            }
            else
            {
                delete entry;
            }
        }
    }
    return ok;
}

// From src/Animation/0x00A60150_AnimBase_CacheClipEvents.cpp
// FUNCTION: 0x00A60150
bool AnimBase::CacheClipEvents(Map<int, ClipEventsEntry *> *cache, const ECBase::ECString &clip, unsigned int hash)
{
    bool ok = false;
    const unsigned int id = hash;
    if (id != 0)
    {
        ClipEventsEntry *entry = cache->FindValue(static_cast<int>(id));
        if (entry == 0)
            entry = new ClipEventsEntry(clip, id);
        if (entry != 0)
        {
            if (entry->resource.resource != 0)
            {
                std::pair<const int, ClipEventsEntry *> item(id, entry);
                ok = cache->entries.insert(item).second;
            }
            else
            {
                delete entry;
            }
        }
    }
    return ok;
}

// From src/Animation/0x00A60220_AnimBase_SetCurrentAnimationByName.cpp
// FUNCTION: 0x00A60220
void AnimBase::SetCurrentAnimationByName(void *name, float speed, float blend, float startOffset, void *treeName,
                                         bool startRootMotion)
{
    SetCurrentAnimation(0, speed, blend, startOffset, name, treeName, startRootMotion);
}

// From src/Animation/0x00A60260_AnimBase_KeepClipEventHandle.cpp
// FUNCTION: 0x00A60260
void AnimBase::KeepClipEventHandle(const ECBase::ECString &clipName, void *handle)
{
    if (handle)
    {
        typedef std::multimap<ECBase::ECString, void *> Handles;
        std::pair<Handles::iterator, Handles::iterator> range;
        range = clipSoundHandles.equal_range(clipName);
        if (range.first != clipSoundHandles.end())
        {
            for (; range.first != range.second; ++range.first)
            {
                if (range.first->second == handle)
                    return;
            }
        }
        clipSoundHandles.insert(std::pair<ECBase::ECString, void *>(clipName, handle));
    }
}

// From src/Animation/0x00A603C0_AnimBase_ReleaseClipAttachments.cpp
// FUNCTION: 0x00A603C0
void AnimBase::ReleaseClipAttachments(const ECBase::ECString &clip)
{
    typedef std::multimap<ECBase::ECString, void *> M;
    std::pair<M::iterator, M::iterator> r;
    r = clipSoundHandles.equal_range(clip);
    if (r.first != clipSoundHandles.end())
    {
        if (GetNodeLengthByName((void *)&clip) > 0)
        {
            for (; r.first != r.second; ++r.first)
            {
                void *ev = (*r.first).second;
                SoundManager::Get()->StopEvent(ev);
            }
        }
        clipSoundHandles.erase(clip);
    }
}

// From src/Animation/0x00A604A0_AnimBase_SetTintMaskColors.cpp
// FUNCTION: 0x00A604A0
bool AnimBase::SetTintMaskColors(void *node, void *tintBlock)
{
    TintBlock *block = static_cast<TintBlock *>(tintBlock);
    if (node != 0)
    {
        ECBase::ECDynArray<Math::Float4> values(0);
        values.Reserve(10);
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(0)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(1)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(3)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(7)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(4)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(8)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(5)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(9)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(2)));
        values.push_back(reinterpret_cast<const Math::Float4 &>(block->Colour(6)));
        SetVector4Array((Graphics::IRenderableNode *)node, L"mml_vTintMaskColours", &values);
    }
    return true;
}

// From src/Animation/0x00A605E0_AnimBase_SetWeight.cpp
// FUNCTION: 0x00A605E0
bool AnimBase::SetWeight(void *name, float weight, float blend, void *treeName)
{
    bool result = false;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *tree = model->AsAnimatable();
        if (tree != 0)
        {
            if (treeName == 0 || !treeNames.Contains(*static_cast<ECBase::ECString *>(treeName)))
            {
                treeName = FindTreeNameForClip(static_cast<ECBase::ECString *>(name));
            }
            if (treeName != 0)
            {
                result = tree->SetAnimationNodeWeight(treeName, *static_cast<ECBase::ECString *>(name), weight, blend);
                float v = tree->GetAnimationNodeWeight(treeName, *static_cast<ECBase::ECString *>(name));
                if (v != 0.0f)
                {
                    if (weight == 0.0f)
                    {
                        ReleaseClipAttachments(*static_cast<ECBase::ECString *>(name));
                    }
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A606B0_AnimBase_StopAnimation.cpp
// FUNCTION: 0x00A606B0
bool AnimBase::StopAnimation(const ECBase::ECString &clip, const ECBase::ECString *tree)
{
    Graphics::IBaseObject *model;
    bool result = false;
    if (rootMotion.clip != 0)
    {
        ECBase::ECString *name = GdaTables::GetAnimNameOrEmpty(rootMotion.clip->id);
        if (const_cast<ECBase::ECString &>(clip) == *name)
        {
            rootMotion.Reset();
        }
    }
    AnimModelLods *__restrict lods = modelLods;
    model = lods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *m = model->AsAnimatable();
        if (m != 0)
        {
            if (tree == 0 || tree->size() == 0)
            {
                tree = (const ECBase::ECString *)FindTreeNameForClip(&clip);
            }
            if (tree != 0)
            {
                result = m->StopAnimationNode(tree, clip);
                ReleaseClipAttachments(clip);
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A60740
bool AnimBase::StopClipGroup(void *clips)
{
    AnimBase *volatile self = this;
    ECBase::ECDynArray<ECBase::ECString> *v = (ECBase::ECDynArray<ECBase::ECString> *)clips;
    bool result = false;
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (model != 0)
    {
        Graphics::IAnimatable *m = model->AsAnimatable();
        if (m != 0)
        {
            void *tree = FindTreeNameForClip(static_cast<const ECBase::ECString *>(v->At(0)));
            if (tree != 0)
            {
                result = m->StopAnimationNodes(tree, v);
                unsigned int i = 0;
                if (v->size() > 0)
                {
                    unsigned int off = 0;
                    do
                    {
                        ECBase::ECString *clip;
                        if (v->RawFirst() == 0 || i >= v->InlineSize())
                        {
                            clip = &ECBase::ECDynArray<ECBase::ECString>::s_default;
                        }
                        else
                        {
                            clip = reinterpret_cast<ECBase::ECString *>(*(char *volatile *)&v->RawFirstRef() + off);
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
void AnimBase::SetBlendTreePriority(void *treeName, int position)
{
    ECBase::ECString *tree = (ECBase::ECString *)treeName;
    if (!tree->empty())
    {
        ECBase::ECString name(*tree);
        if (name.EndsWithNoCase(L".anb", 4))
        {
            name.resize(name.size() - 4);
        }
        Multithreading::ScopedLock lock(&mutex, true);
        int idx = treeNames.IndexOf(name);
        if (idx != -1)
        {
            if (position != 0)
            {
                if (position != 0x7fffffff)
                {
                    if (idx != position)
                    {
                        treeNames.RemoveAt(idx);
                        treeNames.InsertAt(name, position);
                    }
                }
                else if (idx != (int)(treeNames.size() - 1))
                {
                    treeNames.RemoveAt(idx);
                    treeNames.push_back(name);
                }
            }
            else if (idx != 0)
            {
                treeNames.RemoveAt(idx);
                treeNames.InsertAt(name, 0);
            }
        }
    }
}

static __forceinline void StripAnbSuffix(ECBase::ECString &s)
{
    if (s.EndsWithNoCase(L".anb", 4))
    {
        s.resize(s.size() - 4);
    }
}

// FUNCTION: 0x00A60980
void AnimBase::MoveTreeBefore(void *treeName, void *beforeName)
{
    ECBase::ECString treeCopy(*(const ECBase::ECString *)treeName);
    StripAnbSuffix(treeCopy);
    ECBase::ECString beforeCopy(*(const ECBase::ECString *)beforeName);
    StripAnbSuffix(beforeCopy);
    Multithreading::ScopedLock lock(&mutex, true);
    int from = treeNames.IndexOf(treeCopy);
    int to = treeNames.IndexOf(beforeCopy);
    if (from >= 0 && to >= 0 && to < from)
    {
        treeNames.RemoveAt(from);
        treeNames.InsertAt(treeCopy, to);
    }
}

// From src/Animation/0x00A60B30_AnimBase_AddLodModelName.cpp
// FUNCTION: 0x00A60B30
void AnimBase::AddLodModelName(void *name, unsigned int level)
{
    // 0x0054B380 (unnamed upstream) is ECDynArray<ECString>::FindOrAppend:
    // VectorIndexOf, else the count and push_back
    lodModelNames[level].FindOrAppend(*(const ECBase::ECString *)name);
}

// FUNCTION: 0x00A60B50
AnimBase::AnimBase()
    : flags(1), sceneInstance(0), modelLods(0), tintColor(GetZeroVector()), color(0.0f, 1.0f, 0.0f, 0.0f),
      treeRecords(0), treeNames(0), rootMotion(), transitionMap(0), mutex(true, 0), clipSoundHandles(),
      currentAnimName(), speed(0.0f), blend(0.0f), currentAnimId(0), nextAnimId(1), previousAnimId(0),
      ownerLodLevel(-1), requestedLodMask(0), unavailableLevels(0), modelActivatedCallback(0),
      modelActivatedCallbackArg(0), voiceAtListener(false), voiceEvent(0), voiceEmitter(0), faceAnimName(),
      previousRootTree(), currentRootTree(), weightRequests(this, 99)
{
    modelLods = new AnimModelLods(this);
}

static __forceinline void SetHeraldryTexture(const ECBase::ECString &name, ECBase::ECDynArray<void *> &list,
                                             unsigned int index, void *texture)
{
    void **p = reinterpret_cast<void **>(list.At(index));
    static_cast<Graphics::MaterialObjectInstance *>(static_cast<Graphics::IRenderableNode *>(*p)->GetMaterialInstance())
        ->SetTextureParameter(name, *static_cast<const ECBase::ECString *>(texture));
}

// FUNCTION: 0x00A60D50
bool AnimBase::SetHeraldryMap(unsigned char index, void *texture)
{
    if (index < 3 && !static_cast<const ECBase::ECString *>(texture)->empty() && modelLods->currentModel != 0)
    {
        ECBase::ECDynArray<void *> local38(0);
        modelLods->currentModel->GetNodesOfKind(1, reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&local38));
        if (index < local38.InlineSize())
        {
            SetHeraldryTexture(L"mml_tHeraldryMap", local38, index, texture);
        }
    }
    return true;
}

static __forceinline void SetGoreThreshold(Graphics::MaterialObjectInstance *mo, const ECBase::ECString &name,
                                           float *value)
{
    mo->SetFloatParameter((void *)&name, value, false);
}

// FUNCTION: 0x00A60E50
bool AnimBase::ResetGore()
{
    Graphics::IBaseObject *cur = modelLods->currentModel;
    if (cur != 0)
    {
        float zero;
        ECBase::ECDynArray<unsigned int> list(0);
        modelLods->currentModel->GetNodesOfKind(1, &list);
        int count = (int)list.InlineSize();
        for (int i = 0; i < count; ++i)
        {
            Graphics::IRenderableNode *elem = reinterpret_cast<Graphics::IRenderableNode *>(list[i]);
            Graphics::MaterialObjectInstance *mo =
                static_cast<Graphics::MaterialObjectInstance *>(elem->GetMaterialInstance());
            if (mo != 0)
            {
                mo->SetTextureParameter(L"mml_tGoreMap", L"Gore_Default");
                zero = 0.0f;
                SetGoreThreshold(mo, L"mml_fGoreThreshold", &zero);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00A60FC0
void AnimBase::StopTreeAnimations(const ECBase::ECString &tree)
{
    Graphics::IBaseObject *model = modelLods->currentModel;
    if (!(model ? model->AsAnimatable() : 0))
    {
        return;
    }
    ECBase::ECString treeName(tree);
    if (!treeName.EndsWithNoCase(L".anb", 4) && !treeName.EndsWithNoCase(L".cub", 4) &&
        !treeName.EndsWithNoCase(L".dlb", 4))
    {
        treeName.append(".anb");
    }
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    Multithreading::SynchSafePointer<Animation::AnimationTree> found = mgr->FindTree(treeName);
    if (found.target != 0)
    {
        ECBase::ECDynArray<unsigned int> nodes(0);
        found.Get()->GetNodesWithClips(nodes);
        for (unsigned int i = 0; i < nodes.size(); ++i)
        {
            StopAnimation((const wchar_t *)nodes[i], &tree);
        }
    }
}

// FUNCTION: 0x00A61280
bool AnimBase::ApplyModelOpacity(void *modelPtr, float opacity, bool flag)
{
    static float s_lastOpacity;

    Graphics::IBaseObject *model = static_cast<Graphics::IBaseObject *>(modelPtr);
    ECBase::ECDynArray<unsigned int> nodes(0);
    if (model)
    {
        model->GetNodesOfKind(1, &nodes);
        if (opacity < 0.0f)
            opacity = 0.0f;
        s_lastOpacity = opacity;
        Graphics::IRenderableNode **list = (Graphics::IRenderableNode **)nodes.Begin();
        unsigned count = nodes.size();
        if (opacity < 1.0f)
        {
            unsigned bits = 0x10;
            if (flag)
                bits = 0x80010;
            for (unsigned i = 0; i < count; ++i)
            {
                Graphics::MaterialObjectInstance *mat =
                    static_cast<Graphics::MaterialObjectInstance *>(list[i]->GetMaterialInstance());
                Graphics::MaterialStateOverride *state = &mat->stateOverride;
                if (!state->SetMaterialOpacity(4, opacity))
                {
                    if (state->IsIdle())
                    {
                        state->Reset(4);
                        state->AddState(11, 1);
                        state->AddState(5, 12);
                        state->AddState(6, 13);
                        state->SetMaterialOpacity(4, opacity);
                        Graphics::IRenderableNode *node = list[i];
                        unsigned old = node->flags;
                        unsigned value = old | bits;
                        node->flags = value;
                        if (value != old)
                            node->SyncUmbraProperties(old);
                    }
                }
                else
                {
                    Graphics::IRenderableNode *node = list[i];
                    unsigned old = node->flags;
                    unsigned value = old | bits;
                    node->flags = value;
                    if (value != old)
                        node->SyncUmbraProperties(old);
                    if (!flag && (list[i]->flags & 0x80000))
                    {
                        node = list[i];
                        old = node->flags;
                        value = old & ~0x80000;
                        node->flags = value;
                        if (value != old)
                            node->SyncUmbraProperties(old);
                    }
                }
            }
            model->ClearFlagBits(0x4000);
        }
        else
        {
            unsigned count2 = nodes.size();
            list = (Graphics::IRenderableNode **)nodes.Begin();
            for (unsigned i = 0; i < count2; ++i)
            {
                Graphics::MaterialObjectInstance *mat =
                    static_cast<Graphics::MaterialObjectInstance *>(list[i]->GetMaterialInstance());
                mat->stateOverride.End();
                Graphics::IRenderableNode *node = list[i];
                unsigned old = node->flags;
                unsigned value = old & ~0x80010;
                node->flags = value;
                if (value != old)
                    node->SyncUmbraProperties(old);
            }
            model->SetFlagBits(0x4000);
        }
        return true;
    }
    return false;
}

// From src/Animation/0x00A61500_AnimBase_SetMeshes28.cpp
// FUNCTION: 0x00A61500
bool AnimBase::SetMeshes28(void *model, int value)
{
    bool found = false;
    if (model != 0)
    {
        ECBase::ECDynArray<unsigned int> list(0);
        Graphics::IBaseObject *m = static_cast<Graphics::IBaseObject *>(model);
        m->GetNodesOfKind(1, &list);
        unsigned int flags = m->GetFlags();
        bool all = ((flags >> 16) & 1) != 0;
        unsigned int *base;
        if (list.RawFirst() != 0 && (list.RawFirst() == 0 ? 0 : (int)(list.RawLast() - list.RawFirst())) != 0)
        {
            base = list.RawFirst();
            if (list.RawFirst() > list.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            if (base >= list.RawLast())
            {
                _invalid_parameter_noinfo();
            }
        }
        else
        {
            base = 0;
        }
        unsigned int count;
        if (list.RawFirst() == 0)
        {
            count = 0;
        }
        else
        {
            count = list.RawLast() - list.RawFirst();
        }
        for (unsigned int i = 0; i < count; ++i)
        {
            Graphics::IRenderableNode *node = reinterpret_cast<Graphics::IRenderableNode *>(base[i]);
            if (all || (node->flags & 0x4000))
            {
                node->unk28 = value;
                found = true;
            }
        }
    }
    return found;
}

// From src/Animation/0x00A61770_AnimBase_Create.cpp
// FUNCTION: 0x00A61770
AnimBase *AnimBase::Create(int type)
{
    AnimBase *result = 0;
    switch (type)
    {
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
    Graphics::IBaseObject *m = ((AnimModelLods *volatile &)modelLods)->currentModel;
    return ApplyModelOpacity(m, a, b);
}

// From src/Animation/0x00A61920_AnimBase_SetFlaggedMeshValue.cpp
// FUNCTION: 0x00A61920
bool AnimBase::SetFlaggedMeshValue(int value)
{
    AnimModelLods *l = modelLods;
    return SetMeshes28(l->currentModel, value);
}

// FUNCTION: 0x00A61940
bool AnimBase::AddTreeResource(Multithreading::SynchSafePointer<int> treeRef)
{
    Multithreading::ScopedLock lock(&mutex, true);
    const wchar_t *s = reinterpret_cast<Animation::AnimationTree *>(treeRef.Get())->treeName;
    bool missing = !treeNames.Contains(s);
    if (missing)
    {
        TreeRecord *rec = new TreeRecord;
        treeRecords.Insert(s, rec);
        treeNames.push_back(s);
    }
    TreeRecord *rec2 = static_cast<TreeRecord *>(treeRecords.GetOrDefault(s));
    rec2->flags |= 1;
    Graphics::IBaseObject *m = modelLods->currentModel;
    if (m != 0)
    {
        Graphics::IAnimatable *h = m->AsAnimatable();
        if (h != 0)
        {
            if (h->AddAnimationTree(
                    *reinterpret_cast<Multithreading::SynchSafePointer<Animation::AnimationTree> *>(&treeRef)))
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x00A61B10
bool AnimBase::AddTree(const ECBase::ECString &tree, unsigned int flags)
{
    bool result = true;
    if (!tree.empty())
    {
        ECBase::ECString name(tree);
        if (HasTreeSuffix(name, L".anb"))
            name.resize(name.size() - 4);
        else if (HasTreeSuffix(name, L".cub"))
            name.resize(name.size() - 4);
        else if (HasTreeSuffix(name, L".dlb"))
            name.resize(name.size() - 4);

        Multithreading::ScopedLock lock(&mutex, true);
        if (!treeNames.Contains(name))
        {
            TreeRecord *added = new TreeRecord;
            treeRecords.Insert(name, added);
            treeNames.push_back(name);
        }

        TreeRecord *record = static_cast<TreeRecord *>(treeRecords.GetOrDefault(name));
        record->isOverrideTree = (flags >> 4) & 1;
        bool loadTree = (flags & 1) && !(record->flags & 1);
        bool loadGad = (flags & 12) && !(record->flags & 12);
        bool loadEvents = (flags & 2) && !(record->flags & 2);
        record->flags |= flags & 14;

        if (loadTree)
        {
            Graphics::IBaseObject *model = modelLods->currentModel;
            if (model)
            {
                Graphics::IAnimatable *anim = model->AsAnimatable();
                if (anim)
                {
                    Multithreading::SynchSafePointer<Animation::AnimationTree> ptr =
                        Animation::AnimationManager::Get()->GetTree(tree);
                    if (ptr.target)
                    {
                        result = anim->AddAnimationTree(ptr) & 1;
                        record->flags |= 1;
                    }
                }
            }
        }

        if (loadGad || loadEvents)
        {
            TreeClipCache *cache = s_treesByName.GetOrDefault(name);
            if (!cache)
            {
                cache = new TreeClipCache;
                {
                    TreeClipCache *newCache = cache;
                    ECBase::ECDynArray<ECBase::ECString> names(0);
                    {
                        ECBase::ECDynArray<ECBase::ECString> clips(0);
                        if (Animation::AnimationManager::Get()->ListTreeClips(tree, &names, &clips))
                        {
                            ECBase::ECString clip;
                            for (unsigned i = 0; i < clips.InlineSize(); ++i)
                            {
                                clip = *static_cast<ECBase::ECString *>(clips.At(i));
                                clip.resize(clip.size() - 4);
                                unsigned hash = GdaTables::GetAnimId(static_cast<ECBase::ECString *>(names.At(i)));
                                if (loadGad)
                                    result &= this->CacheClipGad(&cache->gadByRow, clip, hash);
                                if (loadEvents)
                                    result &= this->CacheClipEvents(&cache->eventsByRow, clip, hash);
                            }
                        }
                        s_treesByName.Insert(name, newCache);
                    }
                }
            }
            if (!record->gadCache && !record->eventsCache)
            {
                ++cache->refCount;
                record->gadCache = &cache->gadByRow;
                record->eventsCache = &cache->eventsByRow;
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A61FC0
template <> void WStringMap<AnimBase::TreeClipCache *>::EraseSharedTreeClipCache(FindResult *r)
{
    if (r->found)
    {
        AnimBase::TreeClipCache *p = r->it->second;
        if (p != 0)
        {
            delete p;
        }
        map.erase(r->it);
        r->found = false;
    }
}

// FUNCTION: 0x00A62030
bool AnimBase::RemoveTree(void *tree, unsigned int flags)
{
    const ECBase::ECString *treeName = static_cast<const ECBase::ECString *>(tree);
    bool result = true;
    unsigned int len = treeName->size();
    if (len > 0)
    {
        Multithreading::ScopedLock lock(&mutex, true);
        ECBase::ECString name(*treeName);
        if (name.EndsWithNoCase(L".anb", 4))
        {
            name.resize(name.size() - 4);
        }
        else if (name.EndsWithNoCase(L".cub", 4))
        {
            name.resize(name.size() - 4);
        }
        else if (name.EndsWithNoCase(L".dlb", 4))
        {
            name.resize(name.size() - 4);
        }
        TreeRecord *rec = static_cast<TreeRecord *>(treeRecords.GetOrDefault(name));
        if (rec != 0)
        {
            rec->flags &= ~flags;
            unsigned int remaining = rec->flags;
            bool stopMain = (flags & 1) != 0 && (remaining & 1) == 0;
            bool clear0 = (flags & 0xc) != 0 && (remaining & 0xc) == 0;
            bool clear4 = (flags & 2) != 0 && (remaining & 2) == 0;
            if (stopMain)
            {
                Graphics::IBaseObject *model = modelLods->currentModel;
                if (model != 0)
                {
                    Graphics::IAnimatable *anim = model->AsAnimatable();
                    if (anim != 0)
                    {
                        StopTreeAnimations(*treeName);
                        result = (anim->RemoveAnimationTree(&name) & 1) != 0;
                    }
                }
            }
            if (clear0)
                rec->gadCache = 0;
            if (clear4)
                rec->eventsCache = 0;
            if (rec->flags == 0)
            {
                WStringMap<TreeClipCache *>::FindResult findResult = s_treesByName.Find(name);
                if (findResult.found)
                {
                    TreeClipCache *cache = s_treesByName.GetFoundValue(findResult);
                    --cache->refCount;
                    if (cache->refCount == 0)
                        s_treesByName.EraseSharedTreeClipCache(&findResult);
                }
                treeRecords.map.erase(name);
                delete rec;
                treeNames.Vector_RemoveValue(name);
            }
            else if ((flags & 0xa) != 0)
            {
                rec->unkD = true;
            }
        }
    }
    return result;
}

template <> void WStringMap<void *>::Map::_Mybase::const_iterator::_Inc();
template <>
WStringMap<void *>::Map::_Mybase::iterator WStringMap<void *>::Map::_Mybase::erase(
    WStringMap<void *>::Map::_Mybase::iterator);
template <>
std::multimap<ECBase::ECString, void *>::_Mybase::iterator std::multimap<ECBase::ECString, void *>::_Mybase::erase(
    std::multimap<ECBase::ECString, void *>::_Mybase::iterator,
    std::multimap<ECBase::ECString, void *>::_Mybase::iterator);

// FUNCTION: 0x00A62300
AnimBase::~AnimBase()
{
    struct Iter
    {
        WStringMap<void *>::Map::iterator pos;
        bool valid;
        __forceinline bool Next(WStringMap<void *> *m)
        {
            ++pos;
            bool result;
            if (pos == m->map.end())
            {
                result = false;
                valid = result;
            }
            else
            {
                result = valid;
            }
            return result;
        }
    };
    Iter it;
    Multithreading::ScopedLock lock(&mutex, true);
    WStringMap<void *> *map = &treeRecords;
    if (!map->map.empty())
    {
        it.pos = map->map.begin();
        bool cont = true;
        it.valid = cont;
        do
        {
            Iter old;
            old.pos = it.pos;
            old.valid = cont;
            const ECBase::ECString *tree;
            if (cont)
            {
                cont = it.Next(map);
                tree = &old.pos->first;
            }
            else
            {
                tree = &treeRecords.name;
            }
            if (tree->size() > 0)
            {
                RemoveTree((void *)tree, 0xf);
            }
            else if (old.valid)
            {
                map->map.erase(old.pos);
            }
        } while (cont);
    }
    if (voiceEvent != 0)
    {
        delete voiceEvent;
        voiceEvent = 0;
    }
    if (voiceEmitter != 0)
    {
        delete voiceEmitter;
        voiceEmitter = 0;
    }
    if (modelLods != 0)
    {
        delete modelLods;
        modelLods = 0;
    }
}

