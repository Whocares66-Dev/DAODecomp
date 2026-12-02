#include "EC/Cutscene/Actor.h"
#include "EC/Cutscene/Actor/ActionAnimateFace.h"
#include "EC/Cutscene/Actor/ActionAutoAdjustHeight.h"
#include "EC/Cutscene/Actor/ActionCameraFOV.h"
#include "EC/Cutscene/Actor/ActionChangeVisibility.h"
#include "EC/Cutscene/Actor/ActionDrawWeapon.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "EC/Cutscene/Actor/ActionHeadtracking.h"
#include "EC/Cutscene/Actor/ActionJumpToCamera.h"
#include "EC/Cutscene/Actor/ActionJumpToPlace.h"
#include "EC/Cutscene/Actor/ActionLightColor.h"
#include "EC/Cutscene/Actor/ActionLightIntensity.h"
#include "EC/Cutscene/Actor/ActionLightRadius.h"
#include "EC/Cutscene/Actor/ActionLinkToActor.h"
#include "EC/Cutscene/Actor/ActionMakeActiveCamera.h"
#include "EC/Cutscene/Actor/ActionMoveSpline.h"
#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "EC/Cutscene/Actor/ActionPlayMovie.h"
#include "EC/Cutscene/Actor/ActionRotate.h"
#include "EC/Cutscene/Actor/ActionSetFog.h"
#include "EC/Cutscene/Actor/ActionSetGore.h"
#include "EC/Cutscene/Actor/ActionShake.h"
#include "EC/Cutscene/Actor/ActionSkipMarker.h"
#include "EC/Cutscene/Actor/ActionSnapToWalkmesh.h"
#include "EC/Cutscene/Actor/ActionSound.h"
#include "EC/Cutscene/Actor/ActionSpeakLine.h"
#include "EC/Cutscene/Actor/ActionTogglePhysics.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCArea.h"
#include "CRoom.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "AnimWeightRequests.h"
#include "Animation/AnimationManager.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimationTree.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Physics/IPhysicsScene.h"
#include "Pathfinding/World.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/VectorUA4f.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Conversation.h"
#include "LookAt.h"
#include "Stage.h"
#include "CRules.h"
#include "CAppearance.h"
#include "CutscenePlayer.h"
#include "SoundEmitter.h"
#include "WStringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Quaternion.h"
#include <math.h>
#include <xmmintrin.h>
#include <list>
#include <map>
#include <vector>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

extern CClientExoApp *g_clientExoApp;
extern Eclipse::IGraphicsInternal *g_graphics;
extern CRules *g_rules;
extern const double DAT_00ADE210;
extern Math::CollisionOutputParameter g_collisionOutputParameter;

class AnimBaseWield;
bool EquipWeaponModel(unsigned char slot, CAppearance *app, AnimBaseWield *wield, volatile unsigned id);
bool BuildAppearanceModel(CAppearance *appearance, AnimBase *entity, bool mode, unsigned id);

template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(
    std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::size_type);

template <> ECBase::ECDynArray<Math::CollisionOutputParameter>::ECDynArray(unsigned int count);
template <> std::vector<Math::CollisionOutputParameter>::~vector();
template <>
inline __declspec(noinline) std::vector<Math::CollisionOutputParameter>::size_type std::vector<
    Math::CollisionOutputParameter>::size() const
{
    return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst);
}

#include "Core/Vector.h"

template <> std::vector<unsigned int>::vector(std::vector<unsigned int>::size_type);
template <> std::vector<unsigned int>::vector(const std::vector<unsigned int> &);
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> void std::vector<unsigned int>::_Tidy() throw();
template <> ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::ECDynArray(unsigned int);
template <> void std::vector<EC::Cutscene::Actor::Action *>::_Tidy() throw();
template <> ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray(unsigned int);
template __declspec(noinline) std::vector<EC::Cutscene::Actor::ClipRecord>::~vector();
template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::~ECDynArray()
{
}
template <> ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::ECDynArray(unsigned int);
template <> void std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::~ECDynArray()
{
}
template <> void std::vector<void *>::_Tidy() throw();

namespace
{
class LookAtHolder
{
  public:
    LookAtHolder(LookAt *p) : ptr(p)
    {
    }
    ~LookAtHolder()
    {
        ptr = 0;
    }
    LookAt *ptr;
};

__declspec(align(16)) struct RealignPose
{
    float f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

static __forceinline float GetClipLength(const ECBase::ECString &clip)
{
    return Animation::AnimationManager::Get()->GetAnimationLength(clip);
}

static __forceinline float RoundFloat(volatile float x)
{
    return x;
}

static __forceinline Math::Vector4f *CallGetPosition(EC::Cutscene::Actor *a, Math::Vector4f *out)
{
    typedef Math::Vector4f *(EC::Cutscene::Actor::*GetPosOut)(Math::Vector4f *);
    return (a->*reinterpret_cast<GetPosOut>(&EC::Cutscene::Actor::GetPosition))(out);
}

static __forceinline Math::CollisionOutputParameter *ElemAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &v,
                                                            unsigned int i)
{
    if (i < v.InlineSize())
        return &v.CheckedAt(i);
    return &g_collisionOutputParameter;
}

static __forceinline float MaxHeight(float a, float b)
{
    if (b > a)
        return b;
    return a;
}

static __forceinline void RaycastDown(Physics::IPhysicsScene *scene,
                                      ECBase::ECDynArray<Math::CollisionOutputParameter> *hits,
                                      const Math::Vector4f *from, const Math::Vector4f &dir, unsigned int mask,
                                      int zero)
{
    scene->RaycastAllRay(hits, &from->x, &dir.x, mask, zero);
}

static __forceinline unsigned char GetFlagByte(const Math::CollisionOutputParameter *e)
{
    unsigned int f = *(const unsigned int *)(const float *)&e->collisionMask;
    return (unsigned char)(f >> 24);
}

static __forceinline EC::Cutscene::Actor::ClipRecord *ClipAt(ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord> &arr,
                                                             unsigned int i)
{
    if (i < arr.InlineSize())
        return &((EC::Cutscene::Actor::ClipRecord *volatile &)arr.RawFirstRef())[i];
    return &ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::s_default;
}

static __forceinline unsigned int &CrustAt(const std::vector<unsigned int> &values, unsigned int i)
{
    const ECBase::ECDynArray<unsigned int> *arr = reinterpret_cast<const ECBase::ECDynArray<unsigned int> *>(&values);
    unsigned int *p = arr->RawFirst();
    if (p)
    {
        unsigned int count = (unsigned int)(arr->RawLast() - p);
        p += i;
        if (i < count)
            return *p;
    }
    return *(unsigned int *)&ECBase::ECDynArray<int>::s_default;
}

static __forceinline int GetActorIdOf(const EC::Cutscene::Actor *a)
{
    return a->actorId;
}

static __forceinline bool IsPartyLeader(CCObject *object)
{
    CCParty *party = g_clientExoApp->GetParty();
    unsigned leader = party->leader.Get();
    return leader == object->CGameObject_data.Get();
}

static __forceinline void SetModelPlaceImpl(Math::Vector4f *arg, EC::Cutscene::Actor *self, unsigned char storeBase)
{
    Math::Vector4f v;
    float *__restrict pos = (float *)arg;
    float local_54 = 0.0f;
    CClientExoApp *app = g_clientExoApp;
    CutscenePlayer *pl = self->player;
    CCArea *area = pl ? pl->area : 0;
    bool bVar6 = pl->lightOcclusion;
    bool bVar8 = false;
    int cell = -1;
    if (bVar6 && app && area)
    {
        struct
        {
            Math::Vector4f pos;
            float x, y, z, w;
            int area;
        } loc;
        loc.x = 0.0;
        loc.y = 0.0;
        loc.z = 0.0;
        loc.area = (int)area->CGameObject_data.Get();
        Pathfinding::World *w = app->pathfindingWorld;
        *(__m128 *)&loc.pos = *(__m128 *)pos;
        if (w && w->GetCellData(&loc, 0, &cell))
        {
            bVar8 = cell != self->lightSubsetCell;
        }
    }
    if (self->mappedCreatureId != 0xffffffff)
    {
        if (app)
        {
            CCCreature *c = self->GetMappedCreature();
            if (c)
            {
                AnimBase *anim = c->GetAnimation();
                anim->SetPosition((Math::Vector4f *)pos);
                if (bVar6)
                {
                    c->SetLightSubsetIndex(cell);
                }
                CAppearance *ap = c->appearance;
                local_54 = 0.9f;
                if (ap)
                {
                    local_54 = ap->height * 0.5;
                }
            }
        }
    }
    else
    {
        if (self->model != 0)
        {
            self->model->SetPlaceXYZ((const float *)((Math::Vector4f *)pos));
            if (bVar6 && bVar8)
            {
                self->model->vfunction12(cell);
                self->lightSubsetCell = cell;
            }
        }
        else if (self->assembledEntity != 0)
        {
            self->assembledEntity->SetPosition((Math::Vector4f *)pos);
            if (bVar6 && bVar8 && self->assembledEntity->SetFlaggedMeshValue(cell))
                self->lightSubsetCell = cell;
        }
    }
    v.x = pos[0];
    v.y = pos[1];
    v.z = pos[2] + local_54;
    if (Vector3::NotEquals((const Vector3 *)&self->soundEmitter.position, (const Vector3 *)&v))
    {
        *(__m128 *)&self->soundEmitter.position = *(__m128 *)&v;
        self->soundEmitter.dirty = 1;
    }
    if (storeBase != 0)
    {
        *(__m128 *)&self->basePosition = *(__m128 *)pos;
    }
    *(__m128 *)&self->position = *(__m128 *)pos;
}
} // namespace

extern double g_secondsPerAnimationFrame;
template <> void std::list<EC::Cutscene::Actor *>::push_back(EC::Cutscene::Actor *const &);
template <> std::vector<float>::iterator std::vector<float>::insert(iterator, const float &);

namespace EC
{
namespace Cutscene
{
template <class T> int __fastcall VectorContains(std::vector<T> *records, void *, const T *value);
}
} // namespace EC

template <>
__forceinline EC::Cutscene::Actor::Action *&ECBase::ECDynArray<EC::Cutscene::Actor::Action *>::operator[](unsigned i)
{
    if (i < size())
        return std::vector<EC::Cutscene::Actor::Action *>::operator[](i);
    _ReadWriteBarrier();
    return s_default;
}

// FUNCTION: 0x007CD140
void EC::Cutscene::Actor::SetMappedObject(unsigned int objectId)
{
    mappedCreatureId = objectId;
    modelNotOwned = true;
}

// From src/Conversation/0x007CD160_EC_Cutscene_Actor_ForceModelLevel.cpp
// FUNCTION: 0x007CD160
void EC::Cutscene::Actor::ForceModelLevel(AnimBase *modelHolder)
{
    if (modelHolder != 0)
    {
        Stub::NoOp(9);
        modelHolder->SetUnavailableLevels(~(1u << lod) & 0xf);
        modelHolder->LodLevelFromBand(lod, 0);
        Stub::NoOp(9);
    }
}

// FUNCTION: 0x007CD1C0
void EC::Cutscene::Actor::ClearUnmaskedSlots(void *appearance)
{
    CAppearance *a = (CAppearance *)appearance;
    if ((inventoryMask & 1) == 0)
        a->ClearInventorySlot(0, 0);
    if ((inventoryMask & 2) == 0)
    {
        a->ClearInventorySlot(1, 0);
        a->ClearInventorySlot(2, 0);
    }
    if ((inventoryMask & 4) == 0)
        a->ClearInventorySlot(4, 0);
    if ((inventoryMask & 8) == 0)
        a->ClearInventorySlot(5, 0);
    if ((inventoryMask & 0x10) == 0)
        a->ClearInventorySlot(6, 0);
    if ((inventoryMask & 0x20) == 0)
        a->ClearInventorySlot(7, 0);
}

// FUNCTION: 0x007CD250
void *EC::Cutscene::Actor::FindConversationParticipant()
{
    return player->FindConversationParticipant(mappedCreatureId);
}

// FUNCTION: 0x007CD270
void *EC::Cutscene::Actor::GetModelComponents()
{
    void *r = 0;
    if (model)
    {
        typedef void *(__thiscall * GetComponentsFn)(Graphics::IBaseObject *);
        r = (*reinterpret_cast<GetComponentsFn **>(model))[45](model);
    }
    return r;
}

// FUNCTION: 0x007CDD10
CCCreature *EC::Cutscene::Actor::GetMappedCreature()
{
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0)
    {
        return g_clientExoApp->GetCreatureById(mappedCreatureId);
    }
    return 0;
}

// FUNCTION: 0x007CDD30
Math::Vector4f EC::Cutscene::Actor::GetPosition()
{
    Math::Vector4f out;
    __declspec(align(16)) float local[4];
    Math::Vector4f v;
    if (mappedCreatureId != 0xffffffff)
    {
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                float *r = (float *)creature->GetAnimation()->GetPosition(local);
                _mm_store_ps(&out.x, _mm_load_ps(r));
                return out;
            }
        }
        return out;
    }
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (model != 0)
    {
        typedef void *(__thiscall * GetPlaceFn)(Graphics::IBaseObject *, void *);
        void *p = (*reinterpret_cast<GetPlaceFn **>(model))[13](model, local);
        float *r = (float *)reinterpret_cast<Vector3 *>(&v)->FromHomogeneous(p);
        _mm_store_ps(&out.x, _mm_load_ps(r));
        return out;
    }
    if (assembledEntity != 0)
    {
        float *r = (float *)assembledEntity->GetPosition(&v);
        _mm_store_ps(&out.x, _mm_load_ps(r));
    }
    return out;
}

// FUNCTION: 0x007CDDE0
void EC::Cutscene::Actor::SetOrientation(const Quaternion &quaternion, bool storeAlso)
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature)
            {
                creature->GetAnimation()->SetOrientation((void *)&quaternion);
            }
        }
    }
    else
    {
        if (model != 0)
        {
            ((Graphics::IBaseObject *volatile &)model)->SetOrientation(&quaternion);
        }
        else
        {
            AnimBase *anim = assembledEntity;
            if (anim)
                anim->SetOrientation((void *)&quaternion);
        }
    }
    soundEmitter.SetFromRotation(&quaternion);
    if (storeAlso)
    {
        baseOrientation.x = quaternion.x;
        baseOrientation.y = quaternion.y;
        baseOrientation.z = quaternion.z;
        baseOrientation.w = quaternion.w;
    }
    orientation.x = quaternion.x;
    orientation.y = quaternion.y;
    orientation.z = quaternion.z;
    orientation.w = quaternion.w;
}

// FUNCTION: 0x007CDEA0
void *EC::Cutscene::Actor::GetOrientation(void *outQuaternion)
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                void *q = outQuaternion;
                creature->GetAnimation()->GetOrientation(q);
                return outQuaternion;
            }
        }
    }
    else
    {
        if (model != 0)
        {
            typedef void *(__thiscall * GetOriFn)(Graphics::IBaseObject *, void *);
            (*reinterpret_cast<GetOriFn **>(model))[14](model, outQuaternion);
            return outQuaternion;
        }
        if (assembledEntity != 0)
        {
            assembledEntity->GetOrientation(outQuaternion);
            return outQuaternion;
        }
    }
    float *o = (float *)outQuaternion;
    o[0] = 0.0f;
    o[1] = 0.0f;
    o[2] = 0.0f;
    o[3] = 1.0f;
    return outQuaternion;
}

// FUNCTION: 0x007CDF30
void EC::Cutscene::Actor::AddAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName, float time)
{
    if (!clipName->empty())
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *mapped = GetMappedCreature();
                if (mapped != 0)
                {
                    static_cast<SEffectsHolder *>(mapped)->GetAnimation()->SetCurrentAnimationByName(
                        clipName, 0.0f, -1.0f, time, treeName, false);
                }
            }
        }
        else
        {
            if (model != 0)
            {
                char cVar1;
                ECBase::ECString local_2c(*treeName);
                {
                    cVar1 = local_2c.EndsWithNoCase(L".anb", 4);
                }
                if (cVar1 != 0)
                    local_2c.resize(local_2c.size() - 4);
                Graphics::IAnimatable *node = model->AsAnimatable();
                node->PlayAnimationNode(&local_2c, clipName, 0.0f, time);
            }
            else
            {
                if (assembledEntity != 0)
                    assembledEntity->PlayAnimationByName(clipName, treeName, 0.0f, time, 1.0f, -1.0f);
            }
        }
    }
}

// FUNCTION: 0x007CE0D0
void EC::Cutscene::Actor::SetAnimationWeight(ECBase::ECString *treeName, ECBase::ECString *clipName, float weight)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *mc = GetMappedCreature();
                if (mc != 0)
                {
                    AnimBase *p = static_cast<SEffectsHolder *>(mc)->GetAnimation();
                    p->SetWeight(clipName, weight, -1.0f, treeName);
                    return;
                }
            }
        }
        else if (model != 0)
        {
            if (treeName->size() > 4)
            {
                Graphics::IAnimatable *p = model->AsAnimatable();
                p->SetAnimationNodeWeight(treeName, *clipName, weight, -1.0f);
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetWeight(clipName, weight, -1.0f, treeName);
            return;
        }
    }
}

// FUNCTION: 0x007CE1B0
void EC::Cutscene::Actor::SetAnimationTime(void *treeName, void *clipName, float clipTime)
{
    if (((int *)clipName)[5] != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *c = GetMappedCreature();
                if (c != 0)
                {
                    AnimBase *p = c->GetAnimation();
                    p->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
                    return;
                }
            }
        }
        else
        {
            if (model != 0)
            {
                Graphics::IAnimatable *p = model->AsAnimatable();
                p->SeekAnimationNode(treeName, clipName, clipTime, player->animSoundEvents);
                return;
            }
            if (assembledEntity != 0)
            {
                assembledEntity->SetAnimationTime(clipName, clipTime, treeName, player->animSoundEvents);
            }
        }
    }
}

// FUNCTION: 0x007CE290
void EC::Cutscene::Actor::RemoveAnimation(ECBase::ECString *treeName, ECBase::ECString *clipName)
{
    if (clipName->size() != 0)
    {
        if (mappedCreatureId != 0xffffffff)
        {
            if (g_clientExoApp != 0)
            {
                CCCreature *creature = GetMappedCreature();
                if (creature != 0)
                {
                    AnimBase *sub = static_cast<SEffectsHolder *>(creature)->GetAnimation();
                    sub->StopAnimation(*clipName, treeName);
                    return;
                }
            }
        }
        else if (model != 0)
        {
            if (treeName->size() > 4)
            {
                Graphics::IAnimatable *obj = model->AsAnimatable();
                obj->StopAnimationNode(treeName, *clipName);
            }
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->StopAnimation(*clipName, treeName);
        }
    }
}

// FUNCTION: 0x007CE330
void EC::Cutscene::Actor::PlayOrUpdateAnimation(bool *playing, void *treeName, void *clipName, float clipTime,
                                                float weight)
{
    if (*playing != false)
    {
        SetAnimationWeight((ECBase::ECString *)treeName, (ECBase::ECString *)clipName, weight);
        SetAnimationTime(treeName, clipName, clipTime);
        return;
    }
    AddAnimation((ECBase::ECString *)treeName, (ECBase::ECString *)clipName, clipTime);
    SetAnimationWeight((ECBase::ECString *)treeName, (ECBase::ECString *)clipName, weight);
    *playing = true;
}

// FUNCTION: 0x007CE3A0
FacialAnimation::FacialAnimationPlayer *EC::Cutscene::Actor::GetFacialAnimationPlayer()
{
    Graphics::IBaseObject *piVar3;
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp == 0)
        {
            return 0;
        }
        CCCreature *pvVar1 = GetMappedCreature();
        if (pvVar1 == 0)
        {
            return 0;
        }
        AnimBase *iVar2 = pvVar1->GetAnimation();
        piVar3 = iVar2->modelLods->currentModel;
    }
    else
    {
        if (model != 0)
        {
            piVar3 = model;
        }
        else
        {
            if (assembledEntity == 0)
            {
                return 0;
            }
            piVar3 = assembledEntity->modelLods->currentModel;
        }
    }
    if (piVar3 != 0)
    {
        FacialAnimation::IFaceAnimatable *face = piVar3->AsFaceAnimatable();
        if (face != 0)
        {
            return face->GetFacialAnimationPlayer();
        }
    }
    return 0;
}

// FUNCTION: 0x007CE410
void EC::Cutscene::Actor::ResetModel()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                creature->GetAnimation()->SetModelVisibleFlag();
                return;
            }
        }
    }
    else
    {
        if (model != 0)
        {
            model->SetFlagBits(0x20);
            model->SetTransformsDirty(true);
        }
        else if (assembledEntity != 0)
        {
            assembledEntity->SetModelVisibleFlag();
            return;
        }
    }
}

// FUNCTION: 0x007CE490
void EC::Cutscene::Actor::UpdatePoseTransition()
{
    transitionClip.Assign(L"");
    Conversation::Participant *p = static_cast<Conversation::Participant *>(FindConversationParticipant());
    if (p != 0)
    {
        if (p->poseId != -1)
        {
            previousPose = p->poseId;
        }
        p->poseId = pose;
        poseTimeIn = p->poseTime;
        p->ambientAnimPattern = ambientAnimPattern;
    }
    if (!followerRuleApplied)
    {
        transitionLength = 0.0f;
        int iVar1 = previousPose;
        if (iVar1 == -1)
        {
            transitionDelay = 0.0f;
        }
        if (pose == iVar1 || iVar1 == -1)
        {
            transitionDelay = 0.0f;
        }
        else
        {
            ECBase::ECString::Format(&previousPoseClip, L"pose_%d", iVar1);
            ECBase::ECString::Format(&transitionClip, L"transition_%d_%d", previousPose, pose);
            if (p != 0)
            {
                p->poseTime = 0.0f;
                return;
            }
        }
    }
}

// FUNCTION: 0x007CE560
void EC::Cutscene::Actor::DispatchMappedCreatureAnimationSounds()
{
    if (mappedCreatureId != 0xffffffff && player->animSoundEvents && g_clientExoApp != 0)
    {
        CCCreature *obj = GetMappedCreature();
        if (obj != 0)
        {
            obj->DispatchAnimationEvents(true);
        }
    }
}

// FUNCTION: 0x007CE5A0
CAppearance *EC::Cutscene::Actor::GetAppearanceRecord()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                return creature->appearance;
            }
        }
    }
    else if (assembledEntity != 0)
    {
        return &appearance;
    }
    return 0;
}

// FUNCTION: 0x007CE5E0
float EC::Cutscene::Actor::GetHeight()
{
    CAppearance *rec = GetAppearanceRecord();
    if (rec != 0)
    {
        return rec->height;
    }
    return 1.75f;
}

// FUNCTION: 0x007CE600
void EC::Cutscene::Actor::ResetModelAnimation()
{
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *c = GetMappedCreature();
            if (c != 0)
            {
                c->GetAnimation()->ForwardAnimatable9C();
            }
        }
        return;
    }
    if (model != 0)
    {
        model->AsAnimatable()->ResetHeadBaseNodeToRest();
        return;
    }
    if (assembledEntity != 0)
    {
        assembledEntity->ForwardAnimatable9C();
    }
}

// FUNCTION: 0x007CF410
AnimBase *EC::Cutscene::Actor::GetEntity()
{
    AnimBase *result = 0;
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *m = GetMappedCreature();
            if (m != 0)
                result = m->GetAnimation();
        }
    }
    else if (assembledEntity != 0)
    {
        result = assembledEntity;
    }
    return result;
}

// FUNCTION: 0x007CF450
void EC::Cutscene::Actor::SetModelPlace(Math::Vector4f *arg, unsigned char storeBase)
{
    SetModelPlaceImpl(arg, this, storeBase);
}

// FUNCTION: 0x007CF640
float *EC::Cutscene::Actor::GetStageLocalPosition(float *out)
{
    typedef Quaternion *(Quaternion::*ConjugateWithResult)(Quaternion *);
    ConjugateWithResult conjugate = reinterpret_cast<ConjugateWithResult>(&Quaternion::Conjugate);
    const Math::Vector4f *st = &player->stagePosition;
    Quaternion inv;
    Math::Vector4f buf;
    Math::Vector4f *pos = CallGetPosition(this, &buf);
    Math::Vector4f diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(*(const __m128 *)pos, _mm_load_ps(&st->x)));
    Quaternion::RotateVector((Vector3 *)out, (player->stageOrientation.*conjugate)(&inv), (const Vector3 *)&diff);
    return out;
}

// FUNCTION: 0x007CF6B0
void EC::Cutscene::Actor::SetStageLocalOrientation(const Quaternion &orientation, bool storeBase)
{
    Quaternion product;
    SetOrientation(*Quaternion::Multiply(&product, player->stageOrientation, orientation), storeBase);
}

// FUNCTION: 0x007CF6F0
float *EC::Cutscene::Actor::GetStageLocalOrientation(float *out)
{
    Quaternion local_20;
    typedef Quaternion (Quaternion::*ConjugateValue)();
    ConjugateValue conjugate = reinterpret_cast<ConjugateValue>(&Quaternion::Conjugate);
    Quaternion::Multiply((Quaternion *)out, (player->stageOrientation.*conjugate)(),
                         *(Quaternion *)GetOrientation(&local_20));
    return out;
}

// FUNCTION: 0x007CF730
LookAt *EC::Cutscene::Actor::GetLookAt()
{
    if (mappedCreatureId == 0xffffffff && assembledEntity == 0)
    {
        return 0;
    }
    CCCreature *c = GetMappedCreature();
    if (c != 0)
    {
        return c->GetLookAt();
    }
    if (lookAt == 0)
    {
        LookAt *p = (LookAt *)::operator new(0x170);
        LookAtHolder h(p);
        if (p != 0)
        {
            void *m = GetEntity();
            h.ptr = p->LookAt_FromModel(m);
        }
        else
        {
            h.ptr = 0;
        }
        lookAt = h.ptr;
    }
    return lookAt;
}

// FUNCTION: 0x007CF800
void EC::Cutscene::Actor::SetClothPhysics(bool enable)
{
    AnimBase *entity = GetEntity();
    if (entity)
    {
        typedef void(__thiscall * SetClothFn)(AnimBase *, bool);
        (*reinterpret_cast<SetClothFn **>(entity))[12](entity, enable);
        return;
    }
    if (model)
    {
        model->SetClothSimulationEnabled(enable);
    }
}

// FUNCTION: 0x007D0470
EC::Cutscene::Actor *CutscenePlayer::FindActorById(int id)
{
    for (unsigned int i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *a = actors[i];
        if (a != 0 && a->actorId == id)
            return actors[i];
    }
    return 0;
}

// FUNCTION: 0x007D0640
Graphics::IBaseObject *EC::Cutscene::Actor::GetModelHandle()
{
    AnimBase *entity = GetEntity();
    if (entity != 0)
    {
        return entity->modelLods->currentModel;
    }
    return model;
}

// FUNCTION: 0x007D0660
void EC::Cutscene::Actor::SetStagePlace(const Math::Vector4f *localPosition, int flag)
{
    CutscenePlayer *p = player;
    Math::Vector4f tmp;
    Math::Vector4f *r = (Math::Vector4f *)Quaternion::RotateVector((Vector3 *)&tmp, &p->stageOrientation,
                                                                   (const Vector3 *)localPosition);
    Math::Vector4f out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}

// FUNCTION: 0x007D06C0
void EC::Cutscene::Actor::UpdateRoom()
{
    if (player->area == 0)
    {
        return;
    }
    AnimBase *entity = GetEntity();
    Graphics::IBaseObject *mh = GetModelHandle();
    if (entity == 0 && mh == 0)
    {
        return;
    }
    CCArea *area = player->area;
    Math::Vector4f pos;
    void *p = CallGetPosition(this, &pos);
    int r = area->RoomAt(p);
    if (entity != 0)
    {
        entity->ForwardModel37(r);
    }
    else if (mh != 0)
    {
        mh->SetRoom((void *)r);
    }
    if (r != 0)
    {
        room = ((CRoom *)r)->roomId;
    }
}

// FUNCTION: 0x007D0750
void EC::Cutscene::Actor::ReleaseModelHandle()
{
    if (mappedCreatureId != 0xffffffff || assembledEntity != 0)
    {
        Graphics::IBaseObject *h = GetModelHandle();
        if (h != 0)
        {
            GraphicsStructures::Object *m = static_cast<GraphicsStructures::Object *>(h);
            if (m != 0)
            {
                ResetModel();
                m->UpdateAnimationNow();
                m->UpdateTransforms(0);
                movedThisStep = false;
            }
        }
    }
}

// FUNCTION: 0x007D07A0
void EC::Cutscene::Actor::GetModelPlacement(float *position, float *rotation, float *third, bool resetFirst)
{
    if (resetFirst)
    {
        ReleaseModelHandle();
    }
    LookAt *cfg = GetLookAt();
    char r = (char)LookAt::GetModelEyePlacement(cfg, GetModelHandle(), (Quaternion *)position, (Quaternion *)rotation,
                                                (Quaternion *)third, 0);
    if (r == 0)
    {
        if (position != 0)
        {
            Math::Vector4f tmp;
            Math::Vector4f *p = CallGetPosition(this, &tmp);
            *(__m128 *)position = *(__m128 *)p;
        }
        if (rotation != 0)
        {
            __declspec(align(16)) float tmp[4];
            float *p = (float *)GetOrientation(tmp);
            rotation[0] = p[0];
            rotation[1] = p[1];
            rotation[2] = p[2];
            rotation[3] = p[3];
        }
        if (third != 0)
        {
            const float *p = (const float *)Math::VectorUA4f::UnitW();
            third[0] = p[0];
            third[1] = p[1];
            third[2] = p[2];
            third[3] = p[3];
        }
    }
}

// FUNCTION: 0x007D0850
void EC::Cutscene::Actor::RealignOrientation(float time)
{
    static float s_toleranceDegrees = 10.0f;
    LookAt *lk = GetLookAt();
    if (lk == 0)
    {
        return;
    }
    bool bVar1 = false;
    bool local4c = false;
    if (realignForced || (time >= unk164 && player->periodicRealignment))
    {
        bVar1 = true;
        local4c = true;
        unk164 = (float)(unk164 + 1.0);
    }
    if (movedThisStep && !bVar1)
    {
        realignWanted = false;
    }
    RealignPose p;
    p.f8 = 0.0f;
    p.f9 = 0.0f;
    p.f10 = 0.0f;
    p.f0 = 0.0f;
    p.f1 = 0.0f;
    p.f2 = 0.0f;
    p.f3 = 1.0f;
    p.f7 = 1.0f;
    float *third = realignWanted ? &p.f4 : 0;
    p.f4 = 0.0f;
    p.f5 = 0.0f;
    p.f6 = 0.0f;
    GetModelPlacement(&p.f8, &p.f0, third, local4c);
    if (third != 0)
    {
        if (!realignSkipsToleranceTest && !realigned)
        {
            float d = Math::VectorUA4f::Dot4(third, &lk->eyeOffsetRotation.x);
            double absd = RoundFloat((float)fabs(d));
            float half = (float)(s_toleranceDegrees * 0.017453279346227646 * 0.5);
            float c = (float)cos((double)half);
            if ((double)c < absd)
            {
                third = 0;
            }
        }
    }
    realigned = third != 0;
    lk->SetEyePlacement(&p.f8, &p.f0, third);
}

// From src/Conversation/0x007D09C0_EC_Cutscene_Actor_HasHeadtrackingAction.cpp
// FUNCTION: 0x007D09C0
bool EC::Cutscene::Actor::HasHeadtrackingAction()
{
    if (!headtrackingCacheValid)
    {
        hasHeadtrackingAction = false;
        for (unsigned i = 0; i < actions.size(); ++i)
        {
            if (actions[i]->type == 0x1c)
                hasHeadtrackingAction = true;
        }
        if (player->state == 3)
            headtrackingCacheValid = true;
    }
    return hasHeadtrackingAction;
}

// From src/Conversation/0x007D0A50_EC_Cutscene_Actor_HasRealignContAt.cpp
// FUNCTION: 0x007D0A50
bool EC::Cutscene::Actor::HasRealignContAt(float time)
{
    unsigned int i = 0;
    for (;;)
    {
        if (i >= actions.size())
            return false;
        if (actions[i]->type == 0x1c)
        {
            ActionHeadtracking *action = static_cast<ActionHeadtracking *>(actions[i]);
            if (action->field_0x31 && action->start <= time + 0.0001 && action->stop >= time - 0.0001)
                return true;
        }
        ++i;
    }
    return false;
}

// From src/Conversation/0x007D0B20_EC_Cutscene_Actor_StopActions.cpp
// FUNCTION: 0x007D0B20
void EC::Cutscene::Actor::StopActions()
{
    unsigned int i = 0;
    while (i < actions.size())
    {
        actions[i]->Stop();
        ++i;
    }
}

// FUNCTION: 0x007D0B80
void EC::Cutscene::Actor::SetLightRadius(float radius)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = *c->GetOrDefault(i);
            typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
            if ((*reinterpret_cast<LightKind **>(p))[4](p) == 1)
                ((GraphicsStructures::ObjectNodePointLight *)((char *)p - 0x180))->SetRadius(radius);
        }
    }
}

// FUNCTION: 0x007D0C00
void EC::Cutscene::Actor::SetLightColor(const float *rgba)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = *c->GetOrDefault(i);
            typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
            if ((*reinterpret_cast<LightKind **>(p))[4](p) == 1)
                ((GraphicsStructures::ObjectNodePointLight *)((char *)p - 0x180))->SetColor(rgba);
        }
    }
}

// FUNCTION: 0x007D0C80
void EC::Cutscene::Actor::SetLightIntensity(float intensity)
{
    ECBase::ECDynArray<GraphicsStructures::ILight *> *c =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (c != 0)
    {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i)
        {
            GraphicsStructures::ILight *p = *c->GetOrDefault(i);
            if (reinterpret_cast<int(__thiscall *)(GraphicsStructures::ILight *)>((*reinterpret_cast<void ***>(p))[4])(
                    p) == 1)
                ((GraphicsStructures::ObjectNodePointLight *)((char *)p - 0x180))->SetIntensity(intensity);
        }
    }
}

// FUNCTION: 0x007D3600
void *EC::Cutscene::Actor::GetStagePlacePosition(void *out, void *placeTag)
{
    float *position = (float *)out;
    __declspec(align(16)) float orientation[3];
    CutscenePlayer *p = player;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    reinterpret_cast<Stage *>(&p->stageData)->GetPlacePose(placeTag, position, orientation);
    return out;
}

// FUNCTION: 0x007D3A90
void *EC::Cutscene::Actor::GetExtendedGadOrientation(void *outQuat)
{
    Quaternion *out = (Quaternion *)outQuat;
    *out = *(Quaternion *)Math::VectorUA4f::UnitW();
    for (BlendGadRecord *it = extendedList.Begin(); it != extendedList.End(); ++it)
    {
        if (it->flag && it->weight < 0.0f)
        {
            Quaternion product;
            *out = *Quaternion::Multiply(&product, it->orientation, *out);
        }
    }
    return out;
}

// FUNCTION: 0x007D3BC0
void EC::Cutscene::Actor::ResetClipGads()
{
    for (ClipRecord *it = clipRecords.Begin(); it != clipRecords.End(); ++it)
    {
        ((ActionPlayAnimation *)it->i40)->ResetAppliedGad();
    }
}

// FUNCTION: 0x007D4220
void EC::Cutscene::Actor::SetVisible(bool visible)
{
    Graphics::IBaseObject *m = GetModelHandle();
    if (m == 0)
        return;
    {
        unsigned i = 0;
        for (; i < player->actors.size(); ++i)
        {
            if (player->actors[i] == 0)
                continue;
            Actor *other = player->actors[i];
            int target = other->crustTarget;
            if (target != -1 && target == actorId)
            {
                unsigned char on = m->GetFlags() & 1;
                bool isOn = (on == 1);
                if (isOn == visible)
                    return;
                if (visible)
                    m->SetFlagBits(1);
                else
                    m->ClearFlagBits(1);
                typedef void(__thiscall * VisibilitySlot)(Graphics::IBaseObject *, bool);
                (*reinterpret_cast<VisibilitySlot **>(m))[0x130 / sizeof(void *)](m, true);
                return;
            }
        }
        Graphics::ISceneInstance *scene = player->scene;
        if (scene != 0)
        {
            m = GetModelHandle();
            if (m != 0)
            {
                int local = (int)m - 8;
                typedef ECBase::ECList<GraphicsStructures::Object *> ObjectList;
                typedef int (ObjectList::*ContainsByte)(void *);
                int contained = (scene->GetObjects()->*reinterpret_cast<ContainsByte>(&ObjectList::Contains))(&local);
                if ((unsigned char)contained == 1 && visible == true)
                    return;
                if ((unsigned char)contained == 0 && visible == false)
                    return;
                {
                    CCCreature *c = GetMappedCreature();
                    AnimBase *e;
                    if (c != 0)
                        e = c->GetAnimation();
                    else
                        e = GetEntity();
                    if (e != 0)
                    {
                        if (visible == true)
                        {
                            e->AddToScene(scene);
                            if (c != 0)
                            {
                                c->SetEffectsActive(true);
                                return;
                            }
                        }
                        else
                        {
                            e->RemoveFromScene();
                            if (c != 0)
                            {
                                c->SetEffectsActive(false);
                                return;
                            }
                        }
                    }
                    else
                    {
                        if (visible == true)
                        {
                            scene->AddObject(m, 1);
                            return;
                        }
                        scene->RemoveObject(m, false);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007D4410
void EC::Cutscene::Actor::DetachCrust(int hostActorId, int crustActorId)
{
    Actor *host = player->FindActorById(hostActorId);
    Actor *crust = player->FindActorById(crustActorId);
    if (host != 0 && crust != 0)
    {
        Graphics::IBaseObject *a = host->GetModelHandle();
        Graphics::IBaseObject *b = crust->GetModelHandle();
        if (a != 0 && b != 0)
        {
            a->DetachEffectObject(b);
            a->UnbindEmittersFromPhysics(b);
            b->ClearFlagBits(1);
            crust->crustApplied = 0;
            crust->crustTarget = -1;
            reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&host->crustActorIds)
                ->RemoveValue((unsigned int)crustActorId);
        }
    }
}

// FUNCTION: 0x007D6080
void EC::Cutscene::Actor::RemoveAnimationsNotCovering(volatile float time)
{
    unsigned int i = 0;
    while (i < clipRecords.InlineSize())
    {
        ClipRecord *r = ClipAt(clipRecords, i);
        double start = r->f38;
        double t = time;
        if (!(t < start || t >= r->f3c))
        {
            ++i;
        }
        else
        {
            RemoveAnimation(&r->name, &r->desc);
            reinterpret_cast<ActionPlayAnimation *>(r->i40)->UndoAppliedGad();
            clipRecords.RemoveAt(i);
        }
    }
}

// FUNCTION: 0x007D6140
void EC::Cutscene::Actor::UpdatePose(float t)
{
    float clipTime;
    if (!usesPose)
        return;
    if (transitionLength == 0.0f && transitionClip.size() && treeName.size())
    {
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
            Animation::AnimationManager::Get()->GetTree(player->blendtree);
        if (tree.target)
        {
            int index = ((Animation::ModelAnimationTree *)tree.Get())->FindEntryIndex(transitionClip.c_str());
            if (index != -1)
            {
                transitionLength = GetClipLength(static_cast<const wchar_t *>(tree.Get()->GetNodeClipName(index)));
            }
        }
        if (transitionLength == 0.0f)
            transitionClip.Assign(L"");
    }
    RemoveAnimationsNotCovering(t);
    if (previousPoseClip.size() && t < transitionDelay)
    {
        clipTime = t + poseTimeIn;
        float weight = (1.0f - animationWeightSum < 0.0f) ? 0.0f : 1.0f - animationWeightSum;
        PlayOrUpdateAnimation(&previousPosePlaying, &treeName, &previousPoseClip, clipTime, weight);
    }
    else if (t < transitionDelay + transitionLength && transitionClip.size())
    {
        float blend;
        clipTime = t - transitionDelay;
        blend = 1.0f;
        if (clipTime <= 0.5f)
        {
            blend = clipTime * 2.0f;
            float weight = ((1.0f - animationWeightSum) * (1.0f - blend) < 0.0f)
                               ? 0.0f
                               : (1.0f - animationWeightSum) * (1.0f - blend);
            PlayOrUpdateAnimation(&previousPosePlaying, &treeName, &previousPoseClip, t + poseTimeIn, weight);
        }
        else
        {
            RemoveAnimation(&treeName, &previousPoseClip);
            previousPosePlaying = false;
        }
        float weight = ((1.0f - animationWeightSum) * blend < 0.0f) ? 0.0f : (1.0f - animationWeightSum) * blend;
        PlayOrUpdateAnimation(&transitionPlaying, &treeName, &transitionClip, clipTime, weight);
        realignWanted = true;
    }
    else
    {
        RemoveAnimation(&treeName, &previousPoseClip);
        RemoveAnimation(&treeName, &transitionClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        if (previousPoseClip.size())
            poseTimeIn = 0.0f;
        realignWanted = !posePlaying;
        realignForced = !posePlaying;
        if (!posePlaying && !transitionClip.size() && previousPose != pose && GetLookAt())
        {
            GetLookAt()->ResetToNeutral();
            GetLookAt()->ClearEyeOffsetRotation();
            realignSkipsToleranceTest = true;
        }
        clipTime = (t - transitionLength - transitionDelay) * poseSpeed + poseTimeIn;
        float weight = (1.0f - animationWeightSum < 0.0f) ? 0.0f : 1.0f - animationWeightSum;
        PlayOrUpdateAnimation(&posePlaying, &treeName, &poseClip, clipTime, weight);
        AnimBase *entity;
        if (followerEntryFound && (entity = GetEntity()) != 0)
        {
            float w = (1 < animationWeightSum ? 1 : animationWeightSum) < DAT_00ADE210
                          ? 0.0f
                          : (1 < animationWeightSum ? 1 : animationWeightSum);
            entity->SetRootWeightById(1, 1.0f - w, -1.0f);
            entity->SetWeight(&player->blendtreeName, w, -1.0f, &player->blendtreeName);
        }
        Conversation::Participant *participant =
            static_cast<Conversation::Participant *>(FindConversationParticipant());
        if (participant)
            participant->poseTime = clipTime;
    }
    ResetModel();
}

// From src/Conversation/0x007D7180_EC_Cutscene_Actor_CollectDependencies.cpp
// FUNCTION: 0x007D7180
void EC::Cutscene::Actor::CollectDependencies(void *list)
{
    if (cameraTarget != -1)
    {
        Actor *a = player->FindActorById(cameraTarget);
        if (a != 0)
        {
            ((std::list<Actor *> *)list)->push_back(a);
        }
    }
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        actions[i]->CollectDependencies(list);
    }
}

// From
// src/Conversation/0x007D7640_EC_Cutscene_Actor_FollowerAniHackEntry_FollowerAniHackEntry.cpp
// FUNCTION: 0x007D7640
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry(const FollowerAniHackEntry &src)
    : name(src.name), list0(src.list0), list1(src.list1)
{
}

// FUNCTION: 0x007D7CE0
EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry() : list0(0), list1(0)
{
}

// FUNCTION: 0x007D8180
void EC::Cutscene::Actor::AddBlendGad(float weight, float *position, float *orientation)
{
    BlendGadRecord rec;
    rec.weight = weight;
    rec.orientation.x = orientation[0];
    rec.orientation.y = orientation[1];
    rec.orientation.z = orientation[2];
    rec.orientation.w = orientation[3];
    rec.flag = 0;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    blendList.push_back(rec);
}

// FUNCTION: 0x007D81E0
void EC::Cutscene::Actor::AddExtendedGad(float time, float *position, float *orientation, unsigned char flag)
{
    BlendGadRecord rec;
    rec.weight = time;
    rec.orientation.x = orientation[0];
    rec.orientation.y = orientation[1];
    rec.orientation.z = orientation[2];
    rec.orientation.w = orientation[3];
    rec.flag = flag;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    extendedList.push_back(rec);
}

template <> void ECBase::ECDynArray<EC::Cutscene::Actor::BlendGadRecord>::Clear(bool);

// FUNCTION: 0x007D8240
void EC::Cutscene::Actor::ApplyBlendGads()
{
    typedef Math::Vector4f (Actor::*GetPosValue)();
    GetPosValue getPos = reinterpret_cast<GetPosValue>(&Actor::GetStageLocalPosition);
    float sum = 0.0f;
    BlendGadRecord *it = blendList.Begin();
    while (it != blendList.End())
    {
        sum = it->weight + sum;
        ++it;
    }
    if (1e-06 < sum)
    {
        it = blendList.Begin();
        while (it != blendList.End())
        {
            float t = it->weight / sum;
            __declspec(align(16)) Vector3 v(it->position[0], it->position[1], it->position[2]);
            Math::Vector4f offset;
            offset.x = v.x * t;
            offset.y = v.y * t;
            offset.z = v.z * t;
            Quaternion q;
            Quaternion::Slerp(&q, (const Quaternion *)Math::VectorUA4f::UnitW(), &it->orientation, t);
            Math::Vector4f place;
            place.v = _mm_add_ps(offset.v, (this->*getPos)().v);
            SetStagePlace(&place, 0);
            Math::Vector4f ori;
            Quaternion prod;
            SetStageLocalOrientation(
                *Quaternion::Multiply(&prod, q, *(Quaternion *)GetStageLocalOrientation((float *)&ori)), false);
            ++it;
        }
    }
    blendList.Clear(false);
}

// FUNCTION: 0x007D84A0
void EC::Cutscene::Actor::ApplyExtendedGads()
{
    BlendGadRecord *cur = extendedList.Begin();
    for (; cur != extendedList.End(); ++cur)
    {
        if (cur->weight < 0.0f)
        {
            Math::Vector4f offset;
            offset.x = cur->position[0];
            offset.y = cur->position[1];
            offset.z = cur->position[2];
            Math::Vector4f pos;
            Math::Vector4f sum;
            float *p = GetStageLocalPosition((float *)&pos);
            _mm_store_ps((float *)&sum, _mm_add_ps(_mm_load_ps(p), _mm_load_ps((float *)&offset)));
            SetStagePlace(&sum, 0);
            Math::Vector4f ori;
            Quaternion product;
            SetStageLocalOrientation(*Quaternion::Multiply(&product, cur->orientation,
                                                           *(Quaternion *)GetStageLocalOrientation((float *)&ori)),
                                     false);
        }
        else
        {
            Math::Vector4f pos;
            pos.x = cur->position[0];
            pos.y = cur->position[1];
            pos.z = cur->position[2];
            AddBlendGad(cur->weight, (float *)&pos, (float *)&cur->orientation);
        }
    }
}

// From src/Conversation/0x007D8920_EC_Cutscene_Actor_Reset.cpp
// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    unk164 = 0.0f;
    for (unsigned i = 0; i < clipRecords.size(); ++i)
    {
        RemoveAnimation(&clipRecords[i].name, &clipRecords[i].desc);
    }
    clipRecords.Clear(false);
    if (usesPose)
    {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList.Clear(false);
    extendedList.Clear(false);
    for (unsigned k = 0; k < actions.size(); ++k)
    {
        actions[k]->Reset();
        actions[k]->firstFrame = true;
    }
    LookAt *lk = GetLookAt();
    void *p = FindConversationParticipant();
    if (p == 0 && lk != 0)
    {
        lk->ResetToNeutralNoRestart();
        lk->StartPartClips();
    }
    ResetModelAnimation();
}

// From src/Conversation/0x007D8B00_EC_Cutscene_Actor_CollectStepTimes.cpp
// FUNCTION: 0x007D8B00
void EC::Cutscene::Actor::CollectStepTimes(float prev, float time, std::vector<float> &outTimes)
{
    // This specialization takes the vector in ECX and the value on the stack.
    typedef bool(__thiscall * ContainsFloat)(std::vector<float> *, const float *);
    const ContainsFloat contains = reinterpret_cast<ContainsFloat>(&VectorContains<float>);
    for (unsigned i = 0; i < actions.size(); ++i)
    {
        if (actions[i]->start >= prev && actions[i]->start <= time &&
            (_ReadWriteBarrier(), !contains(&outTimes, &actions[i]->start)))
            outTimes.push_back(actions[i]->start);

        if (actions[i]->stop >= prev && (_ReadWriteBarrier(), actions[i]->stop <= time) &&
            !contains(&outTimes, &actions[i]->stop))
            outTimes.push_back(actions[i]->stop);

        if (usesPose && transitionLength > 0.0f)
        {
            float t = transitionDelay + transitionLength;
            if (t >= prev && t <= time && !contains(&outTimes, &t))
                outTimes.push_back(t);
        }

        if (player->state == 5 && (unsigned char)actions[i]->WantsSubsteps())
        {
            float t = (int)(prev * 30.0 + 0.5) / 30.0f;
            while (t < prev)
                t += g_secondsPerAnimationFrame;
            while (t < time)
            {
                if (!contains(&outTimes, &t))
                    outTimes.push_back(t);
                t += g_secondsPerAnimationFrame;
            }
        }
    }
}

// FUNCTION: 0x007D8EB0
bool EC::Cutscene::Actor::TraceGroundHeight(float *position, float range)
{
    static float s_noGroundHeight = -100000.0f;
    Physics::IPhysicsScene *scene = (Physics::IPhysicsScene *)player->scene->GetPhysicsScene(0);
    if (scene == 0)
        return false;

    bool found = false;
    float height = s_noGroundHeight;
    Math::Vector4f from;
    from.x = position[0];
    from.y = position[1];
    from.z = range + position[2];

    ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
    RaycastDown(scene, &hits, &from, Math::Vector4f(0.0f, 0.0f, -1.0f), 0x24, 0);

    for (unsigned int i = 0; i < hits.size(); ++i)
    {
        Math::CollisionOutputParameter *e = ElemAt(hits, i);
        if (!(GetFlagByte(e) & 1))
        {
            found = true;
            e = ElemAt(hits, i);
            float h = e->pointZ;
            height = MaxHeight(height, h);
        }
    }
    if (found)
        position[2] = height;
    return found;
}

// From src/Conversation/0x007DA1E0_EC_Cutscene_Actor_Advance.cpp
// FUNCTION: 0x007DA1E0
void EC::Cutscene::Actor::Advance(float dt, float t, bool flag)
{
    animationWeightSum = 0.0f;
    unk120 = 0;
    __declspec(align(16)) Math::Vector4f zero;
    *(volatile float *)&zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    *(__m128 *)&clipTravelPosition = *(__m128 *)&zero;
    float *pf = (float *)Math::VectorUA4f::UnitW();
    clipTravelOrientation.x = pf[0];
    int curCat = -1;
    clipTravelOrientation.y = pf[1];
    clipTravelOrientation.z = pf[2];
    *(volatile float *)&clipTravelOrientation.w = pf[3];
    int tgt = *(volatile int *)&crustTarget;
    realignWanted = false;
    realignSkipsToleranceTest = false;
    realignForced = false;
    if (tgt != -1 && !crustApplied)
    {
        Actor *actor = (Actor *)player->FindActorById(tgt);
        if (actor != 0)
        {
            Graphics::IBaseObject *selfH = GetModelHandle();
            Graphics::IBaseObject *actH = actor->GetModelHandle();
            if (selfH != 0 && actH != 0)
            {
                bool r = actH->AttachEffectObject(selfH);
                crustApplied = r;
                if (r)
                {
                    actH->BindEmittersToPhysics(selfH);
                    actor->crustActorIds.push_back(actorId);
                }
            }
        }
    }
    if (crustApplied)
    {
        Graphics::IBaseObject *h = GetModelHandle();
        if (h != 0)
            h->SetFlagBits(1);
    }
    unsigned idx = 0;
    for (;;)
    {
        Action **p = actions.RawFirst();
        if (idx >= actions.size())
        {
            UpdateBetweenCategories(curCat, 0x7fffffff, t);
            return;
        }
        Action *cur = actions[idx];
        int toCat = cur->category;
        UpdateBetweenCategories(curCat, toCat, t);
        curCat = toCat;
        if (actions[idx]->start <= t + 0.0001)
        {
            if (actions[idx]->stop >= t - 0.0001)
            {
                if (!flag)
                {
                    // Advance tests the low return byte from virtual slot 0x18.
                    if (actions[idx]->vf18())
                        goto next;
                }
                Action *a = actions[idx];
                float tLocal = t - actions[idx]->start;
                a->Update(dt, tLocal);
                actions[idx]->firstFrame = false;
            }
        }
    next:
        ++idx;
    }
}

// FUNCTION: 0x007DA4F0
bool EC::Cutscene::Actor::SnapToWalkmesh(float *position)
{
    if (TraceGroundHeight(position, 2.0f))
        return true;
    return TraceGroundHeight(position, 100000.0f);
}

// FUNCTION: 0x007DD8D0
void EC::Cutscene::Actor::AddAnimationTree(void *animName)
{
    if (model != 0)
    {
        Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
        Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
            mgr->GetTree(*static_cast<const ECBase::ECString *>(animName));
        if (tree.target != 0)
        {
            model->AsAnimatable()->AddAnimationTree(tree);
        }
        return;
    }
    if (mappedCreatureId != 0xffffffff)
    {
        if (g_clientExoApp != 0)
        {
            CCCreature *creature = GetMappedCreature();
            if (creature != 0)
            {
                AnimBase *base = creature->GetAnimation();
                base->AddTree(*static_cast<const ECBase::ECString *>(animName), 5);
            }
        }
    }
    else if (assembledEntity != 0)
    {
        assembledEntity->AddTree(*static_cast<const ECBase::ECString *>(animName), 5);
    }
}

// FUNCTION: 0x007DDA00
void EC::Cutscene::Actor::AddOverlayTree()
{
    std::wstring name;
    if (g_rules->GetString(2, appearanceType, 0x4375dac6, &name))
        AddAnimationTree(&name);
}

// FUNCTION: 0x007DDAA0
EC::Cutscene::Actor::Action *EC::Cutscene::Actor::CreateAction(Gff4::StructReader *reader)
{
    int view[4];
    unsigned char def = 0;
    Action *action = 0;
    void *field = reader->GetTemplateView(view)->FindFieldById(0x14b4);
    unsigned char type = reader->ReadByte(field, &def);
    switch (type)
    {
    case 31:
        action = new ActionSound(reader, this);
        break;
    case 11:
        action = new ActionMakeActiveCamera(reader, this);
        break;
    case 17:
        action = new ActionMoveSpline(reader, this);
        break;
    case 18:
        action = new ActionRotate(reader, this);
        break;
    case 20:
        action = new ActionShake(reader, this);
        break;
    case 28:
        action = new ActionHeadtracking(reader, this);
        break;
    case 13:
        action = new ActionCameraFOV(reader, this);
        break;
    case 33:
        action = new ActionLightRadius(reader, this);
        break;
    case 34:
        action = new ActionLightIntensity(reader, this);
        break;
    case 35:
        action = new ActionLightColor(reader, this);
        break;
    case 4:
        action = new ActionPlayAnimation(reader, this);
        break;
    case 27:
        action = new ActionLinkToActor(reader, this);
        break;
    case 32:
        action = new ActionChangeVisibility(reader, this);
        break;
    case 19:
        action = new ActionFrameBufferEffect(reader, this);
        break;
    case 23:
        action = new ActionSpeakLine(reader, this);
        break;
    case 24:
        action = new ActionJumpToCamera(reader, this);
        break;
    case 25:
        action = new ActionJumpToPlace(reader, this);
        break;
    case 36:
        action = new ActionTogglePhysics(reader, this);
        break;
    case 38:
        action = new ActionSnapToWalkmesh(reader, this);
        break;
    case 39:
        action = new ActionOrientationFollowsCurve(reader, this);
        break;
    case 41:
        action = new ActionDrawWeapon(reader, this);
        break;
    case 42:
        action = new ActionPlayMovie(reader, this);
        break;
    case 43:
        action = new ActionAutoAdjustHeight(reader, this);
        break;
    case 44:
        action = new ActionAnimateFace(reader, this);
        break;
    case 45:
        action = new ActionSetGore(reader, this);
        break;
    case 46:
        action = new ActionSetFog(reader, this);
        break;
    case 47:
        action = new ActionSkipMarker(reader, this);
        break;
    }
    return action;
}

// From src/Conversation/0x007DE970_EC_Cutscene_Actor_SetModel.cpp
// FUNCTION: 0x007DE970
void EC::Cutscene::Actor::SetModel(Graphics::IBaseObject *newModel, bool borrowed)
{
    if (model != 0 && !modelNotOwned)
    {
        Graphics::ISceneInstance *s = player->scene;
        if (s != 0)
        {
            s->RemoveObject(model, false);
        }
        if (model != 0)
        {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && !modelNotOwned && g_clientExoApp != 0)
    {
        CCCreature *mc = GetMappedCreature();
        if (mc != 0)
        {
            mc->ResetVisualState();
            delete mc;
        }
    }
    if (assembledEntity != 0 && !modelNotOwned)
    {
        assembledEntity->RemoveFromScene();
        if (assembledEntity != 0)
        {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    model = newModel;
    modelNotOwned = borrowed;
    AddAnimationTree(&player->blendtree);
    ECBase::ECDynArray<GraphicsStructures::ILight *> *lv =
        (ECBase::ECDynArray<GraphicsStructures::ILight *> *)GetModelComponents();
    if (lv != 0)
    {
        unsigned i;
        unsigned count = lv->size();
        i = 0;
        if (i < count)
            do
            {
                (*lv)[i]->MarkPriority();
                ++i;
            } while (i < count);
    }
}

// FUNCTION: 0x007DEAC0
void *EC::Cutscene::Actor::AddAction(void *reader)
{
    Action *action = CreateAction(static_cast<Gff4::StructReader *>(reader));
    reader = action;
    if (action != 0)
    {
        reinterpret_cast<std::vector<void *> *>(&actions)->push_back(reader);
    }
    return action;
}

// FUNCTION: 0x007DFC60
EC::Cutscene::Actor::Actor(Gff4::StructReader *r, CutscenePlayer *p)
    : actorId(-1), room(-1), travelSlope(0.0f, 0.0f, 0.0f), cameraTarget(-1), cameraTargetActor(0),
      basePosition(0.0f, 0.0f, 0.0f), baseOrientation(0, 0, 0, 1), position(0.0f, 0.0f, 0.0f), orientation(0, 0, 0, 1),
      stepStartPosition(0.0f, 0.0f, 0.0f), originPos(0.0f, 0.0f, 0.0f), originOri(0, 0, 0, 1),
      finalPos(0.0f, 0.0f, 0.0f), finalOri(0, 0, 0, 1), clipTravelPosition(0.0f, 0.0f, 0.0f),
      clipTravelOrientation(0, 0, 0, 1), player(p), model(0), member168(Multithreading::SynchSafePointer<int>(0)),
      playAnimationCount(0), bound(false), modelNotOwned(false), boundPlaceableId(-1), mappedCreatureId(-1),
      assembledEntity(0), appearanceType(0xffff),
      treeName(*reinterpret_cast<ECBase::ECString *>(&player->blendtreeName)), poseTimeIn(0.0f), transitionLength(0.0f),
      posePlaying(false), transitionPlaying(false), previousPosePlaying(false), followerRuleApplied(false),
      followerEntryFound(false), bindRecord(0), crustActorIds(0), crustApplied(false), modelScale(1.0f),
      lightSubsetCell(-2), actions(0), clipRecords(0), blendList(0), extendedList(0)
{
    struct ReaderLocals
    {
        union {
            float qdef[4];
            int view2[4];
            int list[3];
        };
        union {
            float def[3];
            Gff4::GenericRef ref;
        };
        union {
            int view[4];
            __declspec(align(16)) float out[4];
        };
    } locals;
    Gff4::StructReader &action = *reinterpret_cast<Gff4::StructReader *>(locals.view);
    {
        union {
            const wchar_t *s;
            unsigned d;
            float f;
            unsigned i;
        };
        unsigned char b;
        s = L"";
        void *field;
        field = r->GetTemplateView(locals.view)->FindFieldById(2);
        name.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1451);
        actorId = r->ReadDword(field, &d);
        b = 0;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1467);
        master = r->ReadByte(field, &b) != 0;
        s = L"";
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1452);
        modelResRef.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        s = L"";
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1458);
        creatureResRef.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        s = L"";
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1460);
        mappingTag.Assign((const wchar_t *)r->ReadStringPtr(field, &s));
        b = 0;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1464);
        mappingRequired = r->ReadByte(field, &b) != 0;
        locals.def[0] = 0.0f;
        locals.def[1] = 0.0f;
        locals.def[2] = 0.0f;
        r->ReadFloatVector3(locals.out, r->GetTemplateView(locals.view2)->FindFieldById(0x145e), locals.def);
        *(__m128 *)&originPos = *(__m128 *)locals.out;
        locals.qdef[0] = 0.0f;
        locals.qdef[1] = 0.0f;
        locals.qdef[2] = 0.0f;
        locals.qdef[3] = 1.0f;
        float *__restrict q = (float *)r->ReadFloatVector4ById(locals.out, 0x145f, locals.qdef);
        originOri.x = q[0];
        originOri.y = q[1];
        originOri.z = q[2];
        originOri.w = q[3];
        locals.def[0] = 0.0f;
        locals.def[1] = 0.0f;
        locals.def[2] = 0.0f;
        r->ReadFloatVector3(locals.out, r->GetTemplateView(locals.view2)->FindFieldById(0x1465), locals.def);
        *(__m128 *)&finalPos = *(__m128 *)locals.out;
        locals.qdef[0] = 0.0f;
        locals.qdef[1] = 0.0f;
        locals.qdef[2] = 0.0f;
        locals.qdef[3] = 1.0f;
        q = (float *)r->ReadFloatVector4ById(locals.out, 0x1466, locals.qdef);
        finalOri.x = q[0];
        finalOri.y = q[1];
        finalOri.z = q[2];
        finalOri.w = q[3];
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1459);
        cameraTarget = r->ReadDword(field, &d);
        b = 255;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1461);
        inventoryMask = r->ReadByte(field, &b);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x145b);
        pose = r->ReadDword(field, &d);
        f = 1.0f;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x145c);
        poseSpeed = r->ReadFloat(field, &f);
        b = 1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x145d);
        poseHumanoid = r->ReadByte(field, &b) != 0;
        f = 0.0f;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1462);
        transitionDelay = r->ReadFloat(field, &f);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1463);
        previousPose = r->ReadDword(field, &d);
        usesPose = pose != -1;
        ECBase::ECString::Format(&poseClip, L"pose_%d", pose);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1469);
        ambientAnimPattern = r->ReadDword(field, &d);
        d = (unsigned)-1;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1608);
        crustTarget = r->ReadDword(field, &d);
        d = 0;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x1468);
        lod = r->ReadDword(field, &d);
        f = 1.0f;
        field = r->GetTemplateView(locals.view)->FindFieldById(0x146a);
        modelScale = r->ReadFloat(field, &f);

        r->GetListPtrById(locals.list, 0x1456);
        lookAt = 0;
        hasHeadtrackingAction = false;
        headtrackingCacheValid = false;
        realignWanted = false;
        realignSkipsToleranceTest = false;
        realigned = false;
        realignForced = false;
        movedThisStep = false;
        unk164 = 0.0f;
        i = 0;
        unsigned char *__restrict entry = (unsigned char *)(locals.list[0] + 4);
        for (; i < (locals.list[0] ? *(unsigned *)locals.list[0] : 0); ++i, entry += 8)
        {
            unsigned offset = *(volatile unsigned *)(entry + 4);
            locals.ref.block = (Gff4::Block *)locals.list[1];
            locals.ref.imageSize = locals.list[2];
            locals.ref.a = offset;
            locals.ref.unkC = *(unsigned short *)entry;
            locals.ref.GetStructReader((unsigned *)&action);
            if (action.dataPtr)
                AddAction(&action);
        }
    }
}

// FUNCTION: 0x007E04E0
EC::Cutscene::Actor::~Actor()
{
    std::vector<unsigned int> crust(crustActorIds);
    unsigned int i = 0;
    if (crust.size() > 0)
    {
        do
        {
            DetachCrust(GetActorIdOf(this), CrustAt(crust, i));
            i = i + 1;
        } while (i < crust.size());
    }
    if (crustApplied != 0 && crustTarget != -1)
    {
        DetachCrust(crustTarget, GetActorIdOf(this));
    }
    if (usesPose != false)
    {
        RemoveAnimation(&treeName, &poseClip);
    }
    actions.DeleteAllVirtual(0);
    LookAt *p = lookAt;
    if (p != 0)
    {
        delete p;
        lookAt = 0;
    }
    if (model != 0 && modelNotOwned == false)
    {
        Graphics::ISceneInstance *s = player->scene;
        if (s != 0)
        {
            s->RemoveObject(model, false);
        }
        if (model != 0)
        {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0)
    {
        CCCreature *piVar4 = GetMappedCreature();
        if (piVar4 != 0)
        {
            if (modelNotOwned == false)
            {
                piVar4->ResetVisualState();
                delete piVar4;
                piVar4 = 0;
            }
            else
            {
                AnimBase *piVar5 = piVar4->GetAnimation();
                CutscenePlayer *owner = player;
                typedef void(__thiscall * RemoveTreeFn)(AnimBase *, void *, int);
                RemoveTreeFn fn = (*reinterpret_cast<RemoveTreeFn **>(piVar5))[37];
                fn(piVar5, &owner->blendtree, 5);
            }
            if (appearanceType == 1000)
            {
                AnimBase *animation = piVar4->GetAnimation();
                animation->weightRequests.SetRequest(1, 1, 0.0f, -1.0f);
            }
        }
    }
    void *ent = GetEntity();
    if (ent != 0 && modelNotOwned == false && assembledEntity != 0)
    {
        assembledEntity->RemoveFromScene();
        assembledEntity->Unload();
        if (assembledEntity != 0)
        {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    if (player->cameraActor == this)
    {
        player->cameraActor = 0;
    }
    CutscenePlayer::BindRecord *br = bindRecord;
    if (br != 0)
    {
        delete br;
        bindRecord = 0;
    }
}

typedef EC::Cutscene::Actor::FollowerAniHackEntry FollowerEntry;
typedef WStringMap<FollowerEntry> FollowerMap;

// FUNCTION: 0x007E0DD0
template <> FollowerMap::WStringMap(FollowerEntry value)
{
    defaultValue = value;
}

// FUNCTION: 0x007E0E90
template <> FollowerMap::~WStringMap()
{
}

static FollowerMap s_followerAniHackEntries((FollowerEntry()));
template __declspec(noinline) FollowerEntry &FollowerMap::Map::operator[](const ECBase::ECString &);
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);

static __forceinline const wchar_t &FollowerCharAt(const ECBase::ECString &s, unsigned i)
{
    return i <= s.size() ? s.c_str()[i] : s.c_str()[s.size()];
}

static __forceinline void AppendFollowerAnimation(FollowerMap &entries, const ECBase::ECString &key,
                                                  const ECBase::ECString &name, bool wildcard)
{
    if (wildcard)
    {
        std::vector<ECBase::ECString> &list = entries.map[key].list1;
        list.push_back(name);
    }
    else
    {
        std::vector<ECBase::ECString> &list = entries.map[key].list0;
        list.push_back(name);
    }
}
static __forceinline void CopyFollowerLookup(FollowerMap::FindResult &dst, const FollowerMap::FindResult &src)
{
    dst.it = src.it;
    dst.found = src.found;
}

// FUNCTION: 0x007E2210
bool EC::Cutscene::Actor::FindFollowerAniHackEntry(void **outEntry)
{
    static unsigned char s_loaded;

    if (!s_loaded)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x121);
        if (table != 0)
        {
            int colTag = table->FindColumn(0x88578372);
            int colTable = table->FindColumn(0x30420c44);
            int colAni = table->FindColumn(0x60b54bc5);
            int row = 0;
            if (0 < table->vf14())
            {
                do
                {
                    ECBase::ECString keyA, tableName, value;
                    if (table->GetStringByIndices(row, colTag, &keyA) &&
                        table->GetStringByIndices(row, colTable, &tableName) &&
                        table->GetStringByIndices(row, colAni, &value))
                    {
                        s_followerAniHackEntries.map[keyA].name = value;
                        GdaStore *store = g_rules->gdaStore;
                        C2DASource *sub = store->FindTableByName(&tableName);
                        if (sub != 0)
                        {
                            int colName = sub->FindColumn(0x43c8d895);
                            int j = 0;
                            if (0 < sub->vf14())
                            {
                                do
                                {
                                    ECBase::ECString cell;
                                    if (sub->GetStringByIndices(j, colName, &cell) && cell.size() != 0)
                                    {
                                        if (FollowerCharAt(cell, cell.size() - 1) == L'*')
                                        {
                                            AppendFollowerAnimation(
                                                s_followerAniHackEntries, keyA,
                                                cell.ToLowerAscii().CheckedSubstring(0, cell.size() - 1), true);
                                        }
                                        else
                                        {
                                            AppendFollowerAnimation(s_followerAniHackEntries, keyA,
                                                                    cell.ToLowerAscii() + L".ani", false);
                                        }
                                    }
                                } while (++j < sub->vf14());
                            }
                        }
                    }
                } while (++row < table->vf14());
            }
        }
        s_loaded = 1;
    }

    CCCreature *creature = GetMappedCreature();
    if (creature)
    {
        FollowerMap::FindResult entry;
        CopyFollowerLookup(entry, s_followerAniHackEntries.Find(creature->tagText.ToLowerAscii()));
        if (entry.found)
        {
            *outEntry = &entry.it->second;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007E33C0
void EC::Cutscene::Actor::ApplyFollowerAniHack()
{
    void *result = 0;
    if (FindFollowerAniHackEntry(&result))
    {
        followerEntryFound = true;
    }
    else
    {
        if (!usesPose || !poseHumanoid || appearanceType == 0xffff)
            return;
        unsigned char rule;
        g_rules->GetBool(2, appearanceType, 0x469e64c4, &rule);
        if (rule)
            return;
    }

    followerRuleApplied = true;
    const int count = actions.InlineSize();
    FollowerAniHackEntry *entry = static_cast<FollowerAniHackEntry *>(result);
    for (int i = count - 1; i >= 0; --i)
    {
        if (actions[i]->type != 4)
            continue;
        ActionPlayAnimation *anim = static_cast<ActionPlayAnimation *>(actions[i]);
        if (entry)
        {
            if (entry->list0.Contains(anim->name44))
                continue;
            for (unsigned k = 0; k < entry->list1.size(); ++k)
            {
                const ECBase::ECString &prefix = entry->list1[k];
                if (anim->name44.size() >= prefix.size() &&
                    anim->name44.CheckedSubstring(0, prefix.size()).EqualsNoCase(prefix))
                {
                    goto keepAction;
                }
            }
        }
        actions.RemoveAt(i);
    keepAction:;
    }

    pose = -1;
    previousPose = -1;
    treeName.Assign(L"");
    poseClip = !entry ? ECBase::ECString(L"pause") : entry->name;
    previousPoseClip.Assign(L"");
    transitionClip.Assign(L"");
    transitionLength = 0.0f;
    poseSpeed = 1.0f;
    transitionDelay = 0.0f;
}

// FUNCTION: 0x007E36B0
bool EC::Cutscene::Actor::Bind()
{
    if (bound)
        return false;
    if (!model)
    {
        if (mappedCreatureId == ~0u && !assembledEntity && mappingTag.size())
        {
            unsigned id;
            unsigned resolvedId;
            ECBase::ECString *tag = &mappingTag;
            if (!tag->StartsWith(L"HENCHMAN", 8))
            {
                resolvedId = player->ResolveTag(tag, 0);
                id = resolvedId;
            }
            else
            {
                do
                {
                    ++player->henchmanCounter;
                    resolvedId = player->ResolveTag(tag, player->henchmanCounter);
                    id = resolvedId;
                    if (resolvedId == ~0u)
                        goto create_model;
                } while (player->usedObjectIds.VectorContains(id));
            }
            if (resolvedId != ~0u && g_clientExoApp && !player->usedObjectIds.VectorContains(id))
            {
                CCObject *object = g_clientExoApp->GetObjectById(resolvedId);
                if (object)
                {
                    bool putBack;
                    if (!player->conversation || (player->stageAtCurrentLocation && IsPartyLeader(object)))
                        putBack = true;
                    else
                        putBack = false;
                    player->BindObjectToActor(actorId, object, putBack);
                    std::vector<int> *used = reinterpret_cast<std::vector<int> *>(&player->usedObjectIds);
                    used->push_back(reinterpret_cast<const int &>(id));
                }
            }
        }
    create_model:
        if (!model && mappedCreatureId == ~0u && !assembledEntity)
        {
            if (modelResRef.size())
            {
                if (crustTarget == -1)
                {
                    model = g_graphics->CreateModelNode(modelResRef, modelResRef, -1, -1, 0);
                }
                else
                {
                    Actor *target = player->FindActorById(crustTarget);
                    if (target)
                    {
                        Graphics::IBaseObject *handle = target->GetModelHandle();
                        model = static_cast<Graphics::IBaseObject *>(
                            g_graphics->CreateModelNodeFromFile(&modelResRef, &modelResRef, handle, -1, -1, 0));
                    }
                }
            }
            else if (creatureResRef.size())
            {
                CAppearance *app = &appearance;
                CAppearance::LoadFromCreatureTemplate(app, &creatureResRef);
                ClearUnmaskedSlots(app);
                assembledEntity = AnimBase::Create(app->GetModelKind(0));
                if (assembledEntity)
                {
                    assembledEntity->LodLevelFromBand(0, 0);
                    unsigned objectId = mappedCreatureId;
                    BuildAppearanceModel(app, assembledEntity, false, objectId);
                    unsigned char slot = 3;
                    do
                    {
                        EquipWeaponModel(slot, app, (AnimBaseWield *)assembledEntity, ~0u);
                        ++slot;
                    } while (slot < 5);
                    unsigned type = appearance.appearanceType;
                    appearanceType = (unsigned short)type;
                    AddOverlayTree();
                }
            }
        }
    }
    AnimBase *entity = GetEntity();
    if (entity)
        ForceModelLevel(entity);
    if (g_clientExoApp && bindRecord)
    {
        CCObject *object;
        if (mappedCreatureId != ~0u)
            object = g_clientExoApp->GetObjectById(mappedCreatureId);
        else
            object = g_clientExoApp->GetObjectById(bindRecord->objectId);
        if (object)
            player->BindObject(object);
    }
    if (model || mappedCreatureId != ~0u || assembledEntity)
        AddAnimationTree(&player->blendtree);
    for (unsigned i = 0; i < actions.size(); ++i)
        actions[i]->OnBind();
    if (g_clientExoApp && player->scene && (!bindRecord || player->ownsScene == 1))
    {
        CCCreature *creature = GetMappedCreature();
        if (creature)
        {
            creature->ResetVisualState();
            Graphics::ISceneInstance *scene = player->scene;
            creature->AddToScene(scene);
        }
        else if (model)
        {
            Graphics::ISceneInstance *scene = player->scene;
            scene->AddObject(model, true);
        }
        else if (assembledEntity)
        {
            Graphics::ISceneInstance *scene = player->scene;
            assembledEntity->AddToScene(scene);
        }
    }
    if (GetModelHandle())
    {
        GetModelHandle()->PresimulateEmitters();
        if (modelScale != 1.0f)
            GetModelHandle()->SetUniformScale(modelScale);
    }
    ECBase::ECDynArray<GraphicsStructures::ILight *> *components =
        static_cast<ECBase::ECDynArray<GraphicsStructures::ILight *> *>(GetModelComponents());
    if (components)
    {
        unsigned count = components->size();
        for (unsigned i = 0; i < count; ++i)
        {
            (*components)[i]->MarkPriority();
        }
    }
    reinterpret_cast<Core::Vector *>(&clipRecords)->VectorReserveIfLarger<ClipRecord>(playAnimationCount);
    if (mappedCreatureId != ~0u && g_clientExoApp)
    {
        CCCreature *creature = GetMappedCreature();
        if (creature)
        {
            __declspec(align(16)) CAppearance app;
            CAppearance *snapshot = creature->appearanceSnapshot;
            app.CopyFrom(snapshot);
            ClearUnmaskedSlots(&app);
            CAppearance *current = creature->appearance;
            if (app.IsDifferentFrom(current))
            {
                creature->SetAppearance(&app, false, false, false);
            }
            CAppearance *applied = creature->appearance;
            unsigned activeType = applied->appearanceType;
            appearanceType = (unsigned short)activeType;
            creature->GetAnimation()->SetBlendTreePriority((ECBase::ECString *)&player->blendtreeName, 0);
            if (appearanceType == 1000)
            {
                AnimBase *animation = creature->GetAnimation();
                float weight = CRules::GetGlobalFloat(0x17, 0x3fc13de1, 0.30000001192092896f);
                animation->weightRequests.SetRequest(1, 1, weight, -1.0f);
            }
        }
    }
    ApplyFollowerAniHack();
    UpdatePoseTransition();
    bound = true;
    return true;
}

static __forceinline void ScaleConversationTurn(float factor, const Math::Vector4f &turn, Math::Vector4f &offset)
{
    offset.x = factor * turn.x;
    offset.y = factor * turn.y;
    offset.z = factor * turn.z;
}

// FUNCTION: 0x007D8610
void EC::Cutscene::Actor::UpdateBetweenCategories(int fromCategory, int toCategory, float time)
{
    if (fromCategory <= 20 && toCategory > 20)
    {
        UpdatePose(time);
        ApplyExtendedGads();
        ApplyBlendGads();
        ResetClipGads();
        if (GetLookAt())
        {
            if (pose == -1 && previousPose != -1 && time < 0.0001)
            {
                GetLookAt()->ResetToNeutral();
                GetLookAt()->ClearEyeOffsetRotation();
                realignWanted = true;
                realignSkipsToleranceTest = true;
                realignForced = true;
            }
            if (HasHeadtrackingAction())
            {
                if (time < 0.0001 && GetLookAt())
                {
                    realignWanted = true;
                    realignForced = true;
                    if (player->state == 5)
                        realignSkipsToleranceTest = true;
                }
                if (HasRealignContAt(time))
                    realignWanted = true;
                RealignOrientation(time);
            }
        }
    }

    if (fromCategory < 50 && toCategory >= 50)
    {
        if (cameraTarget != -1)
        {
            if (!cameraTargetActor)
                cameraTargetActor = player->FindActorById(cameraTarget);
            if (cameraTargetActor)
            {
                Math::Vector4f direction, normalized;
                {
                    Math::Vector4f target, position;
                    cameraTargetActor->GetStageLocalPosition(&target.x);
                    GetStageLocalPosition(&position.x);
                    _mm_store_ps(&direction.x, _mm_sub_ps(target.v, position.v));
                }

                _mm_store_ps(&direction.x, _mm_load_ps(&Vector3::Normalized(reinterpret_cast<Vector3 *>(&normalized),
                                                                            reinterpret_cast<Vector3 *>(&direction))
                                                            ->x));
                float yaw = Vector3::ToAngle(*reinterpret_cast<Vector3 *>(&direction));
                float pitch = Vector3::Elevation(reinterpret_cast<Vector3 *>(&direction));
                float roll = Quaternion::Roll(GetStageLocalOrientation());
                Quaternion result = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
                SetStageLocalOrientation(result, false);
            }
        }

        if (player->cameraActor == this && player->conversation)
        {
            Math::Vector4f offset(0.0f, 0.0f, 0.0f);
            _mm_store_ps(&player->conversation->cameraTurnOffset.x, offset.v);
            if (time <= 3.0f)
            {
                ScaleConversationTurn(static_cast<float>(1.0 - time / 3.0), player->conversationTurnOffset, offset);
                Quaternion rotation, current, result;
                SetStageLocalOrientation(
                    *Quaternion::Multiply(&result,
                                          *reinterpret_cast<Quaternion *>(GetStageLocalOrientation(&current.x)),
                                          *Quaternion::FromYawPitchRoll(&rotation, offset.x, offset.y, offset.z)),
                    false);
                *reinterpret_cast<__m128 *>(&player->conversation->cameraTurnOffset) =
                    _mm_add_ps(*reinterpret_cast<__m128 *>(&player->conversation->cameraTurnOffset), offset.v);
            }
        }
    }
}
