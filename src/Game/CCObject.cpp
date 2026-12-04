#include "CCObject.h"
#include "CResGFF.h"
#include "CResRef.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "AnimationEvent.h"
#include "CCPlaceable.h"
#include "ItemMove.h"
#include "CClientExoApp.h"
#include "CCAreaOfEffectObject.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "CGameObject.h"
#include "AnimBase.h"
#include "EffectsHolder.h"
#include "Math/Vector3.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "CRoom.h"
#include "CGameEffect.h"
#include "AIMaster.h"
#include "EffectList.h"
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "ECBase/ECDynArray.h"
#include "CScriptEvent.h"
#include "CRules.h"
#include <dao_x87.h>
#include "Math/Vector4f.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectMatcherVector.h"
#include "CurrentActionQueue.h"
#include "CSCommandHandler.h"
#include "CDataArrays.h"
#include "CSSubActionHandler.h"
#include "SubAction.h"
#include "EclipseGame.h"
#include "ClientAIMaster.h"
#include "VisualEffectParams.h"
#include "SEffectsHolder.h"
#include "ResRef.h"
#include "GameModeDialogData.h"
#include "ObjectTimer.h"
#include "LodManager.h"
#include "AnimationRequest.h"
#include "Command.h"
#include "CVirtualMachine.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
#include "VfxManager.h"
#include "GraphicsStructures/Object.h"
#include "GdaTables.h"
#include "CAmbientDialogManager.h"
#include "FloatyLayer.h"
#include "ObjectMap.h"
#include "CGameObjectArray.h"
#include "EventListener.h"
#include "CCCreatureStats.h"
#include "SubActionPool.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "AnimationPlacement.h"
#include "GameModeController.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CProjectile.h"
#include "ItemRepository.h"
#include "Journal.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include <math.h>
#include <stdlib.h>
#include "CameraControllerExplore.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include "Math/Vector3f.h"
#include <float.h>

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

extern CRules *g_rules;

#include "World.h"
#include "WideStringStream.h"
#include "GameModeLoadingState.h"
#include "Gff4/Field.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"
template __declspec(noinline)
WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long); // 0x00705A30

#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)

#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)

class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void *object);
}

extern LodManager g_lodManager;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

namespace std
{
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;
template __declspec(noinline) void list<unsigned int>::pop_front();
} // namespace std

class Commands
{
  public:
    int Start(void *a, void *b); // 0x0064A500
    void End(int a);             // 0x0064A510
};

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);
} // namespace std

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);
} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CClientExoApp *g_clientExoApp;

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

extern ECBase::ECString g_emptyString;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

// From src/Game/0x00640310_CCObject_GetNameText.cpp
// FUNCTION: 0x00640310
void *CCObject::GetNameText()
{
    return nameAttribute.GetValueAddress()->GetText();
}

template <class T> __forceinline void DeleteAndClear(T *&ptr)
{
    if (ptr)
    {
        delete ptr;
        ptr = 0;
    }
}

template <>
inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator where,
                                                                                const int &val)
{
    this->_Insert_n(where, 1, val);
    return where;
}
template <class T> __declspec(noinline) void ECBase::ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

__forceinline int MaxInt(int a, int b)
{
    return a < b ? b : a;
}

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

// From src/Game/0x00651A90_CCObject_SetEventScript.cpp
// FUNCTION: 0x00651A90
void CCObject::SetEventScript(void *name)
{
    eventScriptName = *(ECBase::ECString *)name;
    eventScriptSet = 1;
}

// From src/Game/0x00694CD0_CCObject_SetId.cpp
// FUNCTION: 0x00694CD0
void CCObject::SetId(int id)
{
    CGameObject_data.Set(id);
}

// From src/Game/0x00694CE0_CCObject_SetOrientation.cpp
// FUNCTION: 0x00694CE0
void CCObject::SetOrientation(const __m128 *v)
{
    _mm_store_ps((float *)&orientation, *(const __m128 *)v);
    OnOrientationChanged();
}

// From src/Game/0x00694D10_CCObject_GetDebugString.cpp
// FUNCTION: 0x00694D10
void CCObject::GetDebugString(void *outName)
{
    CGameObject::GetDebugString(outName);
    ECBase::ECString &out = *(ECBase::ECString *)outName;
    out = out + L" Tag:" + tagText;
}

// From src/Game/0x00694DB0_CCObject_CreateAnimBase.cpp
// FUNCTION: 0x00694DB0
bool CCObject::CreateAnimBase(int arg)
{
    bool wasCreated = animBaseCreated == 0;
    animBaseCreated = 1;
    if (animBase == 0)
    {
        animBase = AnimBase::Create(arg);
    }
    return wasCreated;
}

// From src/Game/0x00694DF0_CCObject_IsWithinCameraRange.cpp
// FUNCTION: 0x00694DF0
bool CCObject::IsWithinCameraRange()
{
    float d = World::DistanceToCamera(this);
    if (60.0 < d)
    {
        return false;
    }
    return true;
}

// From src/Game/0x00694E10_CCObject_SetHighlighted.cpp
// FUNCTION: 0x00694E10
void CCObject::SetHighlighted(bool value)
{
    highlighted = value;
}

// From src/Game/0x00694E20_CCObject_IsAnimationActive.cpp
// FUNCTION: 0x00694E20
int CCObject::IsAnimationActive(int row)
{
    float w = animBase->GetWeightById(row, 0);
    if (w > 0.0f)
        return true;
    return false;
}

// From src/Game/0x00694E50_CCObject_AnimationLength.cpp
// FUNCTION: 0x00694E50
int CCObject::AnimationLength(int id)
{
    if (animBase != 0)
    {
        return animBase->GetNodeLengthById(id);
    }
    return 0;
}

// From src/Game/0x00694E70_CCObject_HasAnimation.cpp
// FUNCTION: 0x00694E70
bool CCObject::HasAnimation(int id)
{
    bool result = false;
    if (animBase != 0)
    {
        result = animBase->GetNodeById(id) != 0;
    }
    return result;
}

// From src/Game/0x00694E90_CCObject_FadeOutFinishedAnimation.cpp
// FUNCTION: 0x00694E90
bool CCObject::FadeOutFinishedAnimation(void *event)
{
    AnimationEvent *ev = (AnimationEvent *)event;
    unsigned int animId = ev->GetAnimationId();
    animBase->SetWeightById(animId, 0.0f, -1.0f, 0);
    animBase->StopAnimationById(animId);
    return true;
}

// From src/Game/0x00694EE0_CCObject_OnAnimationEvent.cpp
// FUNCTION: 0x00694EE0
bool CCObject::OnAnimationEvent(void *event, bool skip)
{
    enum AnimationEventType
    {
        AnimEventBlendStart = 11,
        AnimEventAnimationDone = 13,
        AnimEventProjectileLoad = 9,
        AnimEventProjectileLaunch = 10,
        AnimEventDetonateEmitter = 16,
        AnimEventGameSpeed = 0x21,
        AnimEventVFXInstant = 0x26,
    };
    unsigned char result = 0;
    if (!skip)
    {
        switch (*(int *)event)
        {
        case AnimEventBlendStart:
            result = OnAnimEventBlendStart(event);
            break;
        case AnimEventAnimationDone:
            result = OnAnimEventAnimationDone(event);
            break;
        case AnimEventProjectileLoad:
            OnAnimEventProjectileLoad();
            result = 1;
            break;
        case AnimEventProjectileLaunch:
            result = RaiseProjectileLaunched(event);
            break;
        case AnimEventDetonateEmitter:
            result = OnAnimEventDetonateEmitter(event);
            break;
        case AnimEventGameSpeed:
            result = OnAnimEventGameSpeed(event);
            break;
        case AnimEventVFXInstant:
            result = OnAnimEventVFXInstant(event);
            break;
        }
    }
    return *reinterpret_cast<const bool *>(&result);
}

// From src/Game/0x00694FC0_CCObject_HasAnimationModel.cpp
// FUNCTION: 0x00694FC0
unsigned char CCObject::HasAnimationModel()
{
    if (animBase != 0)
    {
        return animBase->HasSceneInstance();
    }
    return 0;
}

// From src/Game/0x00695060_CCObject_SetFade.cpp
// FUNCTION: 0x00695060
void CCObject::SetFade(float alpha, bool flag)
{
    fadeValue = alpha;
    fadeFlag = flag;
}

// From src/Game/0x00695080_CCObject_ApplyFade.cpp
// FUNCTION: 0x00695080
bool CCObject::ApplyFade(bool force)
{
    bool result = false;
    AnimBase *ab = animBase;
    if (ab != 0)
    {
        float a = fadeScale * fadeValue;
        if (force || a != 1.0f || fadeScale != appliedFadeScale || (a == 1.0f && appliedFadeValue != 1.0f) ||
            fadeFlag != appliedFadeFlag)
        {
            result = ab->SetOpacity(a, fadeFlag);
            appliedFadeValue = fadeValue;
            appliedFadeFlag = fadeFlag;
            appliedFadeScale = fadeScale;
        }
    }
    return result;
}

// From src/Game/0x00695140_CCObject_GetAppliedFade.cpp
// FUNCTION: 0x00695140
float CCObject::GetAppliedFade()
{
    return appliedFadeValue;
}

// From src/Game/0x00695150_CCObject_IsInChunkedArea.cpp
// FUNCTION: 0x00695150
unsigned char CCObject::IsInChunkedArea()
{
    CCArea *area = GetArea();
    if (area != 0)
    {
        return area->IsChunkedLayout();
    }
    return 0;
}

// From src/Game/0x00695170_CCObject_RequestAILevelUpdate.cpp
// FUNCTION: 0x00695170
void CCObject::RequestAILevelUpdate(bool current)
{
    UpdateAILevel();
}

// From src/Game/0x00695180_CCObject_Area.cpp
// FUNCTION: 0x00695180
CCArea *CCObject::Area()
{
    CCArea *area = GetArea();
    if (area != 0)
    {
        // CGameObject slot 2: the object as an area (CCArea's is the folded
        // return-this 0x0079AF30)
        return (CCArea *)static_cast<CGameObject *>(area)->AsArea();
    }
    return 0;
}

// From src/Game/0x006951A0_CCObject_SetModelRoom.cpp
// FUNCTION: 0x006951A0
void CCObject::SetModelRoom()
{
    if (animBase != 0)
    {
        animBase->ForwardModel37((unsigned int)room);
    }
}

// From src/Game/0x006951C0_CCObject_GetShownInRoom.cpp
// FUNCTION: 0x006951C0
bool CCObject::GetShownInRoom()
{
    return *reinterpret_cast<const bool *>(&shownInRoom);
}

// From src/Game/0x006951D0_CCObject_ResetFade.cpp
// FUNCTION: 0x006951D0
void CCObject::ResetFade()
{
    visibilityState = 1;
    visibilityTarget = 1;
    SetFade(1.0f, false);
    ApplyFade(false);
}

// From src/Game/0x00695200_CCObject_SetModelLodMask.cpp
// FUNCTION: 0x00695200
void CCObject::SetModelLodMask(unsigned int mask)
{
    AnimBase *a = GetAnimation();
    if (a != 0)
    {
        a->SetRequestedLods(mask, 1);
    }
}

// From src/Game/0x00695220_CCObject_SetUnavailableLevels.cpp
// FUNCTION: 0x00695220
void CCObject::SetUnavailableLevels(unsigned int mask)
{
    AnimBase *a = GetAnimation();
    if (a != 0)
    {
        a->SetUnavailableLevels(mask);
    }
}

// From src/Game/0x00695240_CCObject_GetUnavailableLevels.cpp
// FUNCTION: 0x00695240
unsigned int CCObject::GetUnavailableLevels()
{
    unsigned int levels = 0;
    AnimBase *a = GetAnimation();
    if (a != 0)
        levels = a->UnavailableLevels();
    return levels;
}

// From src/Game/0x00695260_CCObject_UpdateModelLoads.cpp
// FUNCTION: 0x00695260
void CCObject::UpdateModelLoads()
{
    AnimBase *a = GetAnimation();
    if (a != 0)
    {
        a->UpdateModelLoads();
    }
}

// From src/Game/0x00695280_CCObject_SaveSchema_ScriptVarTable.cpp
// FUNCTION: 0x00695280
void __cdecl CCObject::SaveSchema_ScriptVarTable(void *builder, int unused)
{
    ScriptVariableTable::DefineSaveStruct(builder, (void *)unused);
}

// From src/Game/0x00695290_CCObject_SaveSchema_EffectList.cpp
// FUNCTION: 0x00695290
void __cdecl CCObject::SaveSchema_EffectList(void *schema, void *builder)
{
    EffectsHolder::AddEffectListField(schema, builder);
}

// From src/Game/0x006952A0_CCObject_SaveLodState.cpp
// FUNCTION: 0x006952A0
void CCObject::SaveLodState()
{
    savedUnavailableLodLevels = GetUnavailableLevels();
    savedModelLodLevel = GetModelLodLevel();
}

// From src/Game/0x006952C0_CCObject_RestoreLodState.cpp
// FUNCTION: 0x006952C0
void CCObject::RestoreLodState()
{
    SetUnavailableLevels(savedUnavailableLodLevels);
    SetModelLodLevel(savedModelLodLevel);
    savedUnavailableLodLevels = 0;
    savedModelLodLevel = 0xffffffff;
}

// From src/Game/0x00695300_CCObject_ForScript_IsDead.cpp
// FUNCTION: 0x00695300
int CCObject::ForScript_IsDead()
{
    int v = GetHealth();
    return v <= 0;
}

// From src/Game/0x00695320_CCObject_PersonalSpaces.cpp
// FUNCTION: 0x00695320
float CCObject::PersonalSpaces(int *param_1, int *param_2)
{
    float local = 0.0f;
    if (param_1 != 0)
    {
        local = (float)(((CCObject *)param_1)->PersonalSpace() + 0.0);
    }
    if (param_2 != 0)
    {
        local = ((CCObject *)param_2)->PersonalSpace() + local;
    }
    return local;
}

// From src/Game/0x00695360_CCObject_RemoveVfx.cpp
// FUNCTION: 0x00695360
void CCObject::RemoveVfx(int handle, int immediate)
{
    VfxManager::Get()->Remove(handle, *reinterpret_cast<const bool *>(&immediate));
}

// From src/Game/0x00695380_CCObject_SetAnimationPaused.cpp
// FUNCTION: 0x00695380
void CCObject::SetAnimationPaused(unsigned char paused)
{
    AnimBase *a = GetAnimation();
    a->SetAnimationPaused(paused);
}

// From src/Game/0x00695390_CCObject_IsAnimationLooping.cpp
// FUNCTION: 0x00695390
unsigned char CCObject::IsAnimationLooping(int animId)
{
    AnimBase *a = (AnimBase *)GetAnimation();
    if (a != 0)
        return a->IsAnimationLooping(animId);
    return GdaTables::AnimTypeHasFlag(animId, 1) == 1;
}

// From src/Game/0x006953C0_CCObject_IsNotDeathblowing.cpp
// FUNCTION: 0x006953C0
unsigned char CCObject::IsNotDeathblowing()
{
    return GetCurrentCommandType() != ScriptConst::COMMAND_TYPE_DEATHBLOW;
}

// From src/Game/0x006953D0_CCObject_GetInteractionRadius.cpp
// FUNCTION: 0x006953D0
float CCObject::GetInteractionRadius()
{
    return interactionRadius;
}

// From src/Game/0x006954C0_CCObject_RefreshGroundCache.cpp
// FUNCTION: 0x006954C0
void CCObject::RefreshGroundCache()
{
    if (!groundCacheValid)
    {
        Math::Vector4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        _mm_store_ps((float *)&groundVector, _mm_load_ps((float *)&v));
        groundHeight = position.z;
        CCArea *area = GetArea();
        if (area != 0)
        {
            float h = area->GroundHeight(&position, 0, &groundVector);
            groundHeight = h;
            groundCacheValid = 1;
        }
    }
}

// From src/Game/0x00695540_CCObject_SetPosition.cpp
// FUNCTION: 0x00695540
void CCObject::SetPosition(const Math::Vector4f *pos, bool force)
{
    if (!force)
    {
        if (!Vector3::NotEquals((const Vector3 *)pos, (const Vector3 *)&position))
            return;
    }
    Math::Vector4f old(position.x, position.y, position.z);
    __m128 v = pos->v;
    _mm_store_ps(&position.x, v);
    groundCacheValid = 0;
    OnPositionChanged(&old, 0);
}

// From src/Game/0x006955C0_CCObject_OnOrientationChanged.cpp
// FUNCTION: 0x006955C0
void CCObject::OnOrientationChanged()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->SetFacingFromDirection((Vector3 *)&orientation, objectType == DAT_00B59407);
    }
    worldOrientationY.Set(Vector3::ToAngle(*(const Vector3 *)&orientation));
}

// From src/Game/0x00695620_CCObject_DebugTraceByTag.cpp
// FUNCTION: 0x00695620
void CCObject::DebugTraceByTag(int a, const ECBase::ECString &tag, const ECBase::ECString &c)
{
    bool bVar1 = tagText.operator==(tag);
    if (bVar1)
    {
        IsLogSuppressed();
    }
}

// From src/Game/0x00695640_CCObject_CanGlow.cpp
// FUNCTION: 0x00695640
bool CCObject::CanGlow()
{
    if (shownInRoom != 0)
    {
        if ((unsigned char)IsActive() && interactive != 0)
        {
            return true;
        }
    }
    return false;
}

// From src/Game/0x00695670_CCObject_IsRootMotionClipHeld.cpp
// FUNCTION: 0x00695670
unsigned char CCObject::IsRootMotionClipHeld()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        return anim->rootMotion.clip != 0 ? 1 : 0;
    }
    return 0;
}

// From src/Game/0x00695690_CCObject_GetAnimBaseField_0xBC.cpp
// FUNCTION: 0x00695690
int CCObject::GetAnimBaseField_0xBC()
{
    if (animBase != 0)
    {
        return animBase->rootMotion.clipTimeMs;
    }
    return 0;
}

// From src/Game/0x006956B0_CCObject_GetPlayingAnimation.cpp
// FUNCTION: 0x006956B0
int CCObject::GetPlayingAnimation()
{
    if (animBase != 0)
    {
        return animBase->currentAnimId;
    }
    return 0;
}

// From src/Game/0x006956D0_CCObject_SetNextAnimation.cpp
// FUNCTION: 0x006956D0
void CCObject::SetNextAnimation(int animId)
{
    if (IsAnimationLooping(animId))
    {
        void *a = GetAnimation();
        if (a != 0)
            ((int *)a)[0x140 / 4] = animId;
    }
}

// From src/Game/0x00695700_CCObject_GetNextAnimation.cpp
// FUNCTION: 0x00695700
int CCObject::GetNextAnimation()
{
    if (animBase != 0)
        return animBase->nextAnimId;
    return 0;
}

// From src/Game/0x006958A0_CCObject_OnAnimEventDetonateEmitter.cpp
// FUNCTION: 0x006958A0
unsigned char CCObject::OnAnimEventDetonateEmitter(void *eventRecord)
{
    AnimBase *anim = GetAnimation();
    Graphics::IBaseObject *t = anim->modelLods->currentModel;
    // The detonation event's payload carries the emitter name at byte 0x1C.
    t->TriggerEmitterBurst(*reinterpret_cast<const wchar_t *const *>(static_cast<const char *>(eventRecord) + 0x1C));
    return 1;
}

// The virtual slot 67: a jmp to GetCurrentModel (CCObject's table and 15 subclasses' hold it).
// FUNCTION: 0x0069A100
void *CCObject::GetModelObject()
{
    return GetCurrentModel();
}

// From src/Game/0x006958D0_CCObject_GetModelObject.cpp
// FUNCTION: 0x006958D0
void *CCObject::GetCurrentModel()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        return anim->modelLods->currentModel;
    }
    return 0;
}

// From src/Game/0x006958F0_CCObject_PlayOnAnimBase.cpp
// FUNCTION: 0x006958F0
void CCObject::PlayOnAnimBase(unsigned int anim, float speed, float blend, float zero, void *name1, void *name2,
                              bool rootMotion)
{
    GetAnimation()->SetCurrentAnimation(anim, speed, blend, zero, name1, name2, rootMotion);
    if (rootMotion)
    {
        AnimBase *b = GetAnimation();
        b->rootMotion.Init(&position, (const Vector3 *)&orientation);
    }
}

// From src/Game/0x00695970_CCObject_OnAnimationPlayed.cpp
// FUNCTION: 0x00695970
void CCObject::OnAnimationPlayed()
{
    unusedFlag250 = 0;
}

// From src/Game/0x00695980_CCObject_ApplyRootMotion.cpp
// FUNCTION: 0x00695980
void CCObject::ApplyRootMotion(float dt)
{
    AnimBase *anim = GetAnimation();
    if (anim == 0)
    {
        return;
    }
    RootMotion *rm = &anim->rootMotion;
    Math::Vector4f pos;
    __m128 p = position.v;
    Math::Vector4f orient;
    orient.x = orientation.x;
    orient.y = orientation.y;
    pos.v = p;
    orient.z = orientation.z;
    if (!rm->Update(&pos, &orient, (int)(dt * 1000.0)))
    {
        return;
    }
    if (manualPlacement == 0)
    {
        MoveTo(dt, &pos, rm);
    }
    else
    {
        SetPosition(&pos, false);
    }
    orient.z = 0.0f;
    Math::Vector4f out;
    Math::Vector4f *r = (Math::Vector4f *)Vector3::Normalized((Vector3 *)&out, (const Vector3 *)&orient);
    orient.v = r->v;
    SetOrientation(&orient.v);
}

// From src/Game/0x00695A60_CCObject_GetFadeTargetAlpha.cpp
// FUNCTION: 0x00695A60
float CCObject::GetFadeTargetAlpha()
{
    if (GetCreature() != 0)
    {
        if (g_clientExoApp->GetControlledCreature() == 0)
        {
            return 1.0f;
        }
    }
    if (visibilityTarget == 1)
    {
        return 1.0f;
    }
    return 0.0f;
}

// From src/Game/0x00695A90_CCObject_UpdateFade.cpp
// FUNCTION: 0x00695A90
void CCObject::UpdateFade()
{
    if (visibilityState == visibilityTarget)
        return;
    float local = GetAppliedFade();
    EclipseGame *game = EclipseGame::Get();
    EC::ITimer *t = game->timerB8;
    unsigned int dt = t->GetDeltaMilliseconds();
    if (visibilityTarget == 1)
    {
        if (local >= GetFadeTargetAlpha())
        {
            local = GetFadeTargetAlpha();
            visibilityState = 1;
        }
        else
        {
            local = (float)dt / 500.0 + local;
            visibilityState = 2;
        }
    }
    else if (visibilityTarget == 0)
    {
        if (local <= GetFadeTargetAlpha())
        {
            local = GetFadeTargetAlpha();
            visibilityState = 0;
            if (registeredInWorld)
            {
                g_clientExoApp->clientAIMaster->UnregisterObject(this);
                registeredInWorld = 0;
            }
            ResetVisualState();
        }
        else
        {
            local = local - (float)dt / 500.0;
            visibilityState = 3;
        }
    }
    local = FADE_MIN(FADE_MAX(local));
    SetFade(local, fadeFlag);
}

// From src/Game/0x00695C00_CCObject_SetVisibilityTarget.cpp
// FUNCTION: 0x00695C00
void CCObject::SetVisibilityTarget(unsigned char visible)
{
    if (this == 0 || visibilityLock != 1)
    {
        visibilityTarget = visible;
    }
}

// From src/Game/0x00695C20_CCObject_SetVisibilityImmediate.cpp
// FUNCTION: 0x00695C20
void CCObject::SetVisibilityImmediate(unsigned char visible)
{
    if (this == 0 || visibilityLock != 1)
    {
        visibilityState = visible;
        float alpha;
        if (visible == 1)
        {
            visibilityTarget = 1;
            alpha = GetFadeTargetAlpha();
        }
        else
        {
            visibilityTarget = 0;
            alpha = GetFadeTargetAlpha();
        }
        SetFade(alpha, fadeFlag);
    }
}

// From src/Game/0x00695C80_CCObject_GetObjectById.cpp
// FUNCTION: 0x00695C80
void *CCObject::GetObjectById(unsigned int objectId)
{
    return g_clientExoApp->GetObjectById(objectId);
}

// From src/Game/0x00695C90_CCObject_SetModelFlag0x80.cpp
// FUNCTION: 0x00695C90
void CCObject::SetModelFlag0x80(unsigned char set)
{
    AnimBase *a = GetAnimation();
    if (a)
    {
        Graphics::IBaseObject *o = a->modelLods->currentModel;
        if (o)
        {
            if (set)
                o->SetFlagBits(0x80);
            else
                o->ClearFlagBits(0x80);
        }
    }
}

// From src/Game/0x00695CD0_CCObject_GetArea.cpp
// FUNCTION: 0x00695CD0
CCArea *CCObject::GetArea()
{
    CGameObject *obj = 0;
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    if (arr != 0)
    {
        arr->GetGameObject(areaId, reinterpret_cast<int *>(&obj));
        if (obj != 0)
        {
            return (CCArea *)obj->AsArea();
        }
    }
    return 0;
}

// From src/Game/0x00695D10_CCObject_SetRoom.cpp
// FUNCTION: 0x00695D10
void CCObject::SetRoom(CRoom *r)
{
    int id = -1;
    if (r != 0)
    {
        id = r->roomId;
    }
    if (room != r || id != roomId)
    {
        AnimBase *a = animBase;
        if (a != 0)
        {
            // AnimBase.h declares the slot's argument unsigned int; here it is the
            // room
            a->ForwardModel37((unsigned int)r);
        }
        room = r;
        roomId = id;
        UpdateControlledRoom();
    }
}

// From src/Game/0x00695D70_CCObject_UpdateRoom.cpp
// FUNCTION: 0x00695D70
void CCObject::UpdateRoom()
{
    CRoom *room = 0;
    CCArea *area = GetArea();
    if (area != 0)
    {
        Math::Vector4f off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = GetHeight(0);
        Math::Vector4f p;
        p.v = _mm_add_ps(position.v, off.v);
        room = (CRoom *)area->RoomAt(&p);
    }
    SetRoom(room);
}

// From src/Game/0x00695DE0_CCObject_GetModelLodLevel.cpp
// FUNCTION: 0x00695DE0
int CCObject::GetModelLodLevel()
{
    int r = -1;
    if (animBase != 0)
    {
        r = animBase->ownerLodLevel;
    }
    return r;
}

// From src/Game/0x00695E00_CCObject_SetModelLodLevel.cpp
// FUNCTION: 0x00695E00
unsigned char CCObject::SetModelLodLevel(int level)
{
    unsigned char result = 0;
    if (EclipseGame::Get()->f258)
        level = 0;
    AnimBase *anim = GetAnimation();
    if (anim)
    {
        bool notLoading = !g_clientExoApp->gameModeController->IsLoading();
        result = anim->LodLevelFromBand(level, notLoading);
    }
    return result;
}

// From src/Game/0x00695E70_CCObject_CreateVisualForEffect.cpp
// FUNCTION: 0x00695E70
int CCObject::CreateVisualForEffect(void *effect)
{
    ScopedVisualEffectParams p;
    CGameEffect *e = (CGameEffect *)effect;
    int out;
    // GetVisualParams does not use its this; the exe passes the SEffectsHolder
    // (+0x70) pointer it was called with, with no null test
    reinterpret_cast<CGameObject *>(reinterpret_cast<char *>(this) + 0x70)->GetVisualParams(e, &p, &out);
    int h = e->vfxHandle;
    return CreateVisual((int)&p, h, out, 0, 0);
}

// From src/Game/0x00695F20_CCObject_QueueExecuteEffect.cpp
// FUNCTION: 0x00695F20
void CCObject::QueueExecuteEffect(CGameEffect *param_1)
{
    CDataArrays *arr = new CDataArrays();
    if (param_1->durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
    {
        int v = param_1->GetAnimation();
        arr->SetInteger(1, v);
        v = param_1->GetAnimationPriority();
        arr->SetInteger(2, v);
        arr->SetObject(1, param_1->creatorId);
    }
    QueueNewCommand(0x20, (int)arr, 1, 1, 0, -1, 1);
}

// From src/Game/0x00695FE0_CCObject_ApplyCameraShake.cpp
// FUNCTION: 0x00695FE0
void CCObject::ApplyCameraShake(void *effect)
{
    CGameEffect *e = (CGameEffect *)effect;
    int durationMs = e->duration;
    float a = e->GetFloat(0);
    float b = e->GetFloat(1);
    float c = e->GetFloat(2);
    float d = e->GetFloat(3);
    VfxManager::Get()->StartCameraShake(durationMs, a, b, c, d);
}

namespace
{
__forceinline void SetFrustumPlane(Math::Plane &plane, const Vector3f &corner, const Vector3f &next,
                                   const Vector3f &last)
{
    Math::Vector4f first;
    Math::Vector4f normal;
    Math::Vector4f second;
    reinterpret_cast<Vector3f &>(second) = last - corner;
    reinterpret_cast<Vector3f &>(first) = next - corner;
    plane.SetFromPointNormal(reinterpret_cast<const Math::Vector3 *>(&corner),
                             reinterpret_cast<const Math::Vector3 *>(Vector3::Cross(
                                 reinterpret_cast<Vector3 *>(&normal), reinterpret_cast<const Vector3 *>(&first),
                                 reinterpret_cast<const Vector3 *>(&second))));
}

__forceinline bool HasActiveCamera()
{
    if (!g_clientExoApp)
        return false;
    GameModeController *initialController = g_clientExoApp->gameModeController;
    if (!initialController)
        return false;
    int mode = initialController->GetGameMode();
    GameModeController *controller = g_clientExoApp->gameModeController;
    return controller->modes[mode] != 0 && controller->cameraController != 0;
}
} // namespace

// FUNCTION: 0x006960C0
void CCObject::GetOffscreenIndicatorPosition(int *outX, int *outY)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *__restrict camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
    if (!camera)
        return;

    Math::Vector4f world;
    world.x = position.x;
    world.y = position.y;
    world.z = position.z;
    world.w = 1.0f;
    world.z += GetHeight(false);
    char inFront;
    float *worldCoords = &world.x;
    camera->ProjectToScreenInt(worldCoords, outX, outY, &inFront);

    if (!HasActiveCamera())
        return;

    GameModeController *controller = g_clientExoApp->gameModeController;
    CameraControllerExplore *explore = controller->cameraController;
    Math::Vector4f center(0.0f, 0.0f, 0.0f);
    if (explore)
    {
        Math::Vector4f pivot;
        const Vector3f *offset = reinterpret_cast<const Vector3f *>(explore->GetPivotOffset(&pivot.x));
        reinterpret_cast<Vector3f &>(center) = *offset + explore->GetFocus();
    }

    Math::Plane planes[4];
    Vector3f corners[8];
    Math::Vector4f *frustumCorners = reinterpret_cast<Math::Vector4f *>(corners);
    camera->GetFrustumCorners(frustumCorners);
    SetFrustumPlane(planes[0], corners[3], corners[1], corners[7]);
    SetFrustumPlane(planes[1], corners[0], corners[2], corners[4]);
    SetFrustumPlane(planes[2], corners[0], corners[1], corners[4]);
    SetFrustumPlane(planes[3], corners[3], corners[7], corners[2]);

    float nearestDistance = FLT_MAX;
    Vector3f nearestPoint;
    const Math::Vector3 *rayStart = reinterpret_cast<const Math::Vector3 *>(&center);
    for (int i = 0; i < 4; ++i)
    {
        Vector3f intersection;
        Math::Vector4f end;
        Math::Plane &plane = planes[i];
        if (plane.IntersectSegment(
                rayStart,
                static_cast<const Math::Vector3 *>(reinterpret_cast<Vector3 *>(&end)->FromHomogeneous(&world)),
                reinterpret_cast<Math::Vector3 *>(&intersection), true))
        {
            float distance =
                Math::Vector4f::DistanceSquared(&center, reinterpret_cast<const Math::Vector4f *>(&intersection));
            if (distance < nearestDistance)
            {
                nearestDistance = distance;
                reinterpret_cast<Math::Vector4f &>(nearestPoint).v = intersection.simd;
            }
        }
    }
    if (nearestDistance < static_cast<double>(FLT_MAX))
    {
        Math::Vector4f edge;
        edge.x = nearestPoint.x;
        edge.y = nearestPoint.y;
        edge.z = nearestPoint.z;
        edge.w = 1.0f;
        char edgeInFront;
        camera->ProjectToScreenInt(&edge.x, outX, outY, &edgeInFront);
    }
}

// From src/Game/0x006964D0_CCObject_ReplayEffectAnimation.cpp
// FUNCTION: 0x006964D0
void CCObject::ReplayEffectAnimation(unsigned char playPause)
{
    unsigned int animId = GetTopEffectAnimation();
    if (animId != 0)
    {
        unsigned char looping = IsAnimationLooping(animId);
        for (int i = 5; looping == 0 && i > 0; --i)
        {
            animId = GdaTables::GetAnimTransitionTo(animId);
            looping = IsAnimationLooping(animId);
        }
        if (animId != 0 && IsAnimationLooping(animId) != 0)
        {
            Play(animId, 1.0f, -1.0f, 1);
            SetNextAnimation(animId);
        }
        return;
    }
    if (playPause != 0)
    {
        Play(1, 1.0f, -1.0f, 1);
        SetNextAnimation(1);
    }
}

// From src/Game/0x00696590_CCObject_SetTag.cpp
// FUNCTION: 0x00696590
void CCObject::SetTag(void *tag)
{
    CCCreature *creature = GetCreature();
    bool isPlayer = ((ECBase::ECString *)tag)->operator==(L"player");
    if (!isPlayer || (creature != 0 && creature->charType == 1))
    {
        tagText = *(ECBase::ECString *)tag;
    }
}

// From src/Game/0x006965E0_CCObject_UpdateGlow.cpp
// FUNCTION: 0x006965E0
void CCObject::UpdateGlow()
{
    if (CanGlow())
    {
        if (IsRoomInView())
        {
            CCPlaceable *placeable = AsPlaceable();
            if (placeable != 0 && placeable->trapDetected != 0)
            {
                placeable->SetGlow(2);
                return;
            }
            if (g_objectGlowEnabled != 0)
            {
                SetGlow(1);
                return;
            }
            if (mouseOver != 0 || dragSelectHighlight != 0)
            {
                SetGlow(1);
                return;
            }
            if (areaTargetHighlight != 0)
            {
                SetGlow(1);
                return;
            }
            SetGlow(0);
            return;
        }
    }
    SetGlow(0);
}

// From src/Game/0x006969F0_CCObject_MoveLinkedObjects.cpp
// FUNCTION: 0x006969F0
void CCObject::MoveLinkedObjects()
{
    unsigned int i = 0;
    unsigned int *p;
    while (i < attachedIds.size())
    {
        unsigned int id = attachedIds[i];
        CCObject *obj = (CCObject *)GetObjectById(id);
        if (obj != 0)
        {
            obj->SetPosition(&position, false);
        }
        ++i;
    }
}

// From src/Game/0x00696A60_CCObject_ForScript_DestroyObject.cpp
// FUNCTION: 0x00696A60
void CCObject::ForScript_DestroyObject(int param_1)
{
    if (destroyRequested == 0)
    {
        destroyRequested = 1;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, param_1, CGameObject_data.Get(), CGameObject_data.Get(), 0xb, 0);
    }
}

// From src/Game/0x00696AB0_CCObject_ClearModelStateMasks.cpp
// FUNCTION: 0x00696AB0
void CCObject::ClearModelStateMasks()
{
    Graphics::IBaseObject *m =
        static_cast<Graphics::IBaseObject *>(CCObject::GetCurrentModel()); // a direct call to 0x006958D0
    if (m != 0)
    {
        Graphics::IAnimatable *p = m->AsAnimatable();
        if (p != 0)
        {
            p->UpdatePhase(0.0, 0x100);
            p->UpdatePhase(0.0, 1);
            p->UpdatePhase(0.0, 0x10000);
            p->UpdatePhase(0.0, 0x10);
            p->UpdatePhase(0.0, 0x1000);
            p->UpdatePhase(0.0, 0);
        }
    }
}

// From src/Game/0x00696B50_CCObject_PlayOverlayAnimation.cpp
// FUNCTION: 0x00696B50
void CCObject::PlayOverlayAnimation(int animId, unsigned char force, float blend)
{
    AnimBase *ab = animBase;
    if (ab->GetAnimationState(animId) != 1 && ab->GetAnimationState(animId) != 2)
        return;
    if (force == 0 && animBase->GetWeightById(animId, 0) != 0.0f)
        return;
    animBase->PlayAnimationById(animId, 1.0f, 0.0f, 1.0f, blend, 0, false);
}

// From src/Game/0x00696BD0_CCObject_OnAnimEventBlendStart.cpp
// FUNCTION: 0x00696BD0
unsigned char CCObject::OnAnimEventBlendStart(void *eventRecord)
{
    unsigned int animId = ((AnimationEvent *)eventRecord)->GetAnimationId();
    AnimBase *b = animBase;
    do
    {
        if (b->GetAnimationState(animId) == 1)
            break;
        if (b->GetAnimationState(animId) == 2)
            break;
        return OnAnimEventAnimationDone(eventRecord);
    } while (false);
    animBase->SetWeightById(animId, 1e-6f, 3.0f, 0);
    return 1;
}

// From src/Game/0x00696C50_CCObject_OnAnimEventAnimationDone.cpp
// FUNCTION: 0x00696C50
unsigned char CCObject::OnAnimEventAnimationDone(void *eventRecord)
{
    void *rec = eventRecord;
    int animId = ((AnimationEvent *)rec)->GetAnimationId();
    if (IsAnimationLooping(animId) == 1)
    {
        return 1;
    }
    AnimBase *ab = animBase;
    if (ab->GetAnimationState(animId) == 1)
    {
        goto fade;
    }
    if (ab->GetAnimationState(animId) == 2)
    {
        goto fade;
    }
    if (animId == GetPlayingAnimation())
    {
        if (deactivationPending != 0)
        {
            SetActive(0);
        }
        else
        {
            Play(GetNextAnimation(), 1.0f, 3.0f, 0);
        }
        animBase->rootMotion.endTimeMs = 0;
        RootMotion *rm = &animBase->rootMotion;
        rm->hasTargetPosition = 0;
        rm->hasTargetYaw = 0;
        rm->runWithoutClip = 0;
    }
    return 1;
fade:
    return FadeOutFinishedAnimation(rec);
}

// From src/Game/0x00696D20_CCObject_OnAnimEventGameSpeed.cpp
// FUNCTION: 0x00696D20
unsigned char CCObject::OnAnimEventGameSpeed(void *eventRecord)
{
    static float s_rampSeconds = 0.1f;
    ECBase::ECString name(((AnimEvent *)eventRecord)->value);
    float scale = ((ECBase::ECString *)&name)->WideToFloat();
    if (scale > 0.0f)
    {
        unsigned int id = CGameObject_data.Get();
        g_clientExoApp->SetTimeScale(scale, s_rampSeconds, id);
    }
    return 1;
}

// From src/Game/0x00696DE0_CCObject_OnAnimEventVFXInstant.cpp
// FUNCTION: 0x00696DE0
unsigned char CCObject::OnAnimEventVFXInstant(void *eventRecord)
{
    ECBase::ECString s(((AnimEvent *)eventRecord)->value);
    int value = ((ECBase::ECString *)&s)->WideToLongSigned();
    if (value != 0)
    {
        if (Lod::IsModelLevelAtMost2(this))
        {
            CGameEffect *effect = new CGameEffect(4);
            if (effect != 0)
            {
                effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_INSTANT;
                effect->SetInteger(0, value);
                effect->duration = 0;
                int creatorId = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification> *)((char *)this + 4))
                                    ->Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                ((SEffectsHolder *)((char *)this + 0x70))->AddEffect(effect);
                return 1;
            }
        }
    }
    return 0;
}

// From src/Game/0x00696F00_CCObject_AddToScene.cpp
// FUNCTION: 0x00696F00
void CCObject::AddToScene(void *scene)
{
    if (scene != 0)
    {
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            if (scene != anim->GetSceneInstance())
            {
                anim->AddToScene(scene);
                ClearModelStateMasks();
            }
        }
        UpdateRoom();
    }
}

// From src/Game/0x00696F50_CCObject_ResetVisualState.cpp
// FUNCTION: 0x00696F50
void CCObject::ResetVisualState()
{
    if (visualStateLocked == 0)
    {
        RemoveVisualEffects();
        if (animBase != 0)
        {
            animBase->RemoveFromScene();
        }
        UpdateRoom();
    }
}

// From src/Game/0x00696F90_CCObject_SetLocation.cpp
// FUNCTION: 0x00696F90
void CCObject::SetLocation(CCArea *area, void *position, int flag)
{
    CCArea *cur = Area();
    int removed = 0;
    if (cur == 0 || cur != area || flag == 1)
    {
        removed = 1;
        RemoveFromArea();
    }
    if (area != 0)
    {
        SetPosition((const Math::Vector4f *)position, true);
        if (removed == 1)
        {
            areaId = area->CGameObject_data.Get();
            if (flag == removed)
                area->AddObject(CGameObject_data.Get(), 0);
            else
                area->AddObject(CGameObject_data.Get(), 1);
            if ((unsigned char)IsActive() && visible != 0)
                AddToScene(area->scene);
        }
        area->AddObjectToTeam(this, teamId);
        UpdateAILevel();
        ApplyAllEffects(0);
    }
}

// From src/Game/0x00697060_CCObject_RemoveFromArea.cpp
// FUNCTION: 0x00697060
void CCObject::RemoveFromArea()
{
    CCArea *area = Area();
    if (area != 0)
    {
        areaId = -1;
        area->RemoveObjectFromTeam(this, teamId);
        unsigned int id = CGameObject_data.Get();
        area->RemoveObject(id);
        ResetVisualState();
        UpdateAILevel();
    }
}

// FUNCTION: 0x00697310
void CCObject::RunScriptWithEvent(void *scriptEvent, void *script)
{
    CScriptEvent *prev = currentScriptEvent;
    currentScriptEvent = (CScriptEvent *)scriptEvent;
    g_pVirtualMachine->RunScript((ECBase::ECString *)(script), CGameObject_data.Get(), 1,
                                 ((CScriptEvent *)scriptEvent)->type);
    currentScriptEvent = prev;
}

// From src/Game/0x00697350_CCObject_FindEventEntry.cpp
// FUNCTION: 0x00697350
EventListenerEntry *CCObject::FindEventEntry(int eventType)
{
    for (unsigned i = 0; i < eventListeners.size(); ++i)
    {
        EventListenerEntry *e = eventListeners[i];
        if (e && reinterpret_cast<EventListener *>(e)->eventType == eventType)
            return e;
    }
    return 0;
}

extern const bool DAT_00B59409;

static __forceinline bool TagEquals(ECBase::ECString &tag, const ECBase::ECString &other)
{
    return tag == other;
}

static __forceinline bool ObjectIsInArea(CCObject *object, CCArea *area)
{
    unsigned int objectArea = object->areaId;
    return objectArea == area->CGameObject_data.Get();
}

// FUNCTION: 0x006973B0
int CCObject::FindNearestByTag(ECBase::ECString *tag, unsigned char includeInactive, float maxDistance,
                               unsigned char *found)
{
    int bestIndex = -1;
    int haveBest = maxDistance != 0.0f;
    float bestDistance = maxDistance;
    CCArea *area = Area();
    if (!area || TagEquals(*tag, ""))
        return -1;

    __declspec(align(16)) Math::Vector4f origin;
    *(__m128 *)&origin = *(__m128 *)&position;
    if (found)
        *found = 0;

    unsigned int id;
    int result = area->GetFirstObjectId(&id);
    while (result == 1)
    {
        CCObject *pointer;
        CGameObjectArray *objects = g_clientExoApp->objectArray;
        if (objects->GetGameObject(id, reinterpret_cast<int *>(&pointer)) != DAT_00B59409)
        {
            result = area->GetNextObjectId(&id);
            continue;
        }

        CCObject *object = pointer;
        __declspec(align(16)) Math::Vector4f objectPosition;
        *(__m128 *)&objectPosition = *(__m128 *)&object->position;
        bool active = (unsigned char)static_cast<SEffectsHolder *>(object)->IsActive() || includeInactive;
        if (active == true && ObjectIsInArea(object, area) && object->tagText == tag->ToIdentifier())
        {
            if (haveBest)
            {
                if (found)
                    *found = 1;
                __declspec(align(16)) Math::Vector4f difference;
                *(__m128 *)&difference = _mm_sub_ps(*(__m128 *)&objectPosition, *(__m128 *)&origin);
                float squared = difference.x * difference.x + difference.y * difference.y + difference.z * difference.z;
                float distance = (float)sqrt(squared);
                if (!(distance <= bestDistance))
                    goto nextObject;
            }
            {
                __declspec(align(16)) Math::Vector4f difference;
                *(__m128 *)&difference = _mm_sub_ps(*(__m128 *)&objectPosition, *(__m128 *)&origin);
                float squared = difference.x * difference.x + difference.y * difference.y + difference.z * difference.z;
                bestDistance = (float)sqrt(squared);
            }
            bestIndex = object->CGameObject_data.Get();
            haveBest = 1;
        }
    nextObject:
        result = area->GetNextObjectId(&id);
    }
    return bestIndex;
}

// From src/Game/0x006976B0_CCObject_BeginConversation.cpp
// FUNCTION: 0x006976B0
unsigned char CCObject::BeginConversation(unsigned int targetId, const ECBase::ECString *dialogName)
{
    if (active != 0)
    {
        if (ForScript_IsDead() == 0)
        {
            ECBase::ECString local;
            if (dialogName->size() == 0)
            {
                resRef.ToString(&local);
            }
            else
            {
                local = *dialogName;
            }
            unsigned int owner = CGameObject_data.Get();
            void *dlg = GameModeDialogData::Create(owner, targetId, &local, 0);
            if (dlg != 0)
            {
                GameModeController *ctrl = g_clientExoApp->gameModeController;
                ctrl->SetGameMode(ScriptConst::GM_DIALOG, 1, static_cast<GameModeData *>(dlg));
                return 1;
            }
        }
    }
    return 0;
}

// From src/Game/0x006977C0_CCObject_QueueEffectAnimation.cpp
// FUNCTION: 0x006977C0
void CCObject::QueueEffectAnimation(CGameEffect *effect)
{
    if (effectList == 0)
    {
        return;
    }
    CGameEffect *e = effectList->GetDword_0x0();
    bool bl;
    if (e != 0 && (bl = true, effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT) &&
        effect->GetAnimationPriority() >= e->GetAnimationPriority())
    {
    }
    else
    {
        bl = false;
    }
    int p = effect->GetAnimationPriority();
    if (p > 0)
    {
        if (HasCommandOfType(0x20) == 0 || bl)
        {
            QueueExecuteEffect(effect);
        }
    }
}

// From src/Game/0x00697830_CCObject_CreateVisual.cpp
// FUNCTION: 0x00697830
int CCObject::CreateVisual(int a0, int a1, int a2, int a3, int a4)
{
    int result = a1;
    CCArea *area = GetArea();
    bool ok = HasAnimationModel() || AsItem() != 0;
    if (area != 0 && area->loadedFromSave == 0 && ok)
    {
        VisualEffectParams *params = (VisualEffectParams *)a0;
        params->owner = CGameObject_data.Get();
        result = VfxManager::Get()->Place(params, a1, a2, 0, 0, 0);
    }
    return result;
}

// From src/Game/0x006978C0_CCObject_RemoveVisualEffects.cpp
// FUNCTION: 0x006978C0
void CCObject::RemoveVisualEffects()
{
    StopAllEffectVisuals();
    unsigned int objectId = CGameObject_data.Get();
    bool stop = false;
    VfxManager::Get()->RemoveEffectsOfObject(objectId, stop);
}

// From src/Game/0x006978F0_CCObject_ResumeEffects.cpp
// FUNCTION: 0x006978F0
void CCObject::ResumeEffects()
{
    ApplyAllEffects(0);
    ReplayEffectAnimation(0);
    if (effectList != 0)
    {
        CGameEffect *effect = effectList->GetDword_0x0();
        if (effect != 0)
        {
            QueueExecuteEffect(effect);
        }
    }
}

// From src/Game/0x00697930_CCObject_UpdateControlledRoom.cpp
// FUNCTION: 0x00697930
void CCObject::UpdateControlledRoom()
{
    int a = CGameObject_data.Get();
    int id = g_clientExoApp->GetControlledCreatureId();
    if (a == id)
    {
        CCArea *area = Area();
        if (area != 0)
        {
            area->SetFocusObject(room);
        }
    }
}

// From src/Game/0x00697970_CCObject_SetMapNoteVisible.cpp
// FUNCTION: 0x00697970
void CCObject::SetMapNoteVisible(unsigned char visible)
{
    unsigned char *p = reinterpret_cast<unsigned char *>(mapNoteVisibleAttribute.GetValueAddress());
    *p = visible;
    mapNoteVisibleAttribute.NotifyObservers();
}

#pragma strict_gs_check(on)
// From src/Game/0x006979A0_CCObject_UpdatePlotMarker.cpp
// FUNCTION: 0x006979A0
void CCObject::UpdatePlotMarker()
{
    ECBase::ECString icon(L"");
    if (visible != 0 && g_ClientOptions != 0)
    {
        if (g_ClientOptions->attrA8.Get() != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (party != 0)
            {
                unsigned int id = CGameObject_data.Get();
                if (party->IsInParty(id) == 0)
                {
                    if (isPlotDestination != 0)
                    {
                        icon.Assign(L"PlotDestination");
                    }
                    else
                    {
                        if (isPlotGiver == 0)
                            goto done;
                        icon.Assign(L"PlotGiver");
                    }
                }
            }
        }
    }
done:
    FloatyLayer::Get()->ShowFloatyIcon(this, &icon);
}
#pragma strict_gs_check(off)

// From src/Game/0x00697AE0_CCObject_OnPositionChanged.cpp
// FUNCTION: 0x00697AE0
void CCObject::OnPositionChanged(void *newPosition, int flag)
{
    MoveLinkedObjects();
    if (animBase != 0)
    {
        animBase->SetPosition(&this->position);
    }
    CCArea *area = Area();
    if (area != 0)
    {
        area->ResortObjectByX(this);
    }
    worldPositionX.Set(this->position.x);
    worldPositionY.Set(this->position.y);
}

// From src/Game/0x00697B50_CCObject_LoadPlacementFromStruct.cpp
// FUNCTION: 0x00697B50
unsigned char CCObject::LoadPlacementFromStruct(void *gff4Struct, int b)
{
    Gff4::StructReader *reader = (Gff4::StructReader *)gff4Struct;
    __declspec(align(16)) float local30[3];
    __declspec(align(16)) float local20[4];
    reader->ReadFloatVector3(
        local30, ((Gff4::TemplateView *)reader->GetTemplateView(local20))->FindFieldById(Gff4::FieldId::Position),
        &position.x);
    SetPosition((const Math::Vector4f *)local30, false);
    Quaternion *rot = &placementRotation;
    float *pfVar1 = (float *)reader->ReadFloatVector4ById(local20, Gff4::FieldId::Orientation, rot);
    rot->x = pfVar1[0];
    rot->y = pfVar1[1];
    rot->z = pfVar1[2];
    rot->w = pfVar1[3];
    SetOrientation((const __m128 *)rot->GetYAxis((Vector3 *)local20));
    return 1;
}

// From src/Game/0x00697C90_CCObject_UpdateMovement.cpp
// FUNCTION: 0x00697C90
void CCObject::UpdateMovement(float dt)
{
    if (!active)
    {
        return;
    }
    ApplyRootMotion(dt);
    if (!GetPlayingAnimation())
    {
        return;
    }

    if (animationRequestsOnce.size() != 0)
    {
        for (int i = animationRequestsOnce.size() - 1; i >= 0; --i)
        {
            AnimationRequest *req = *animationRequestsOnce.GetOrDefault(i);
            if (req)
            {
                if (req->state == 0 && animBase)
                {
                    animBase->PlayAnimationById(req->animId, req->speed, 0.0f, 1.0f, 1.0f, 0, true);
                    req->state = 1;
                }
                else if (req->state == 1)
                {
                    req->counter += (int)(dt * -1000.0);
                    if (req->counter < 0)
                    {
                        req->state = 0;
                        animationRequestsOnce.RemoveAt(i);
                        delete req;
                    }
                }
            }
        }
    }

    if (animationRequestsLooping.size() != 0)
    {
        for (int i = animationRequestsLooping.size() - 1; i >= 0; --i)
        {
            AnimationRequest *req = *animationRequestsLooping.GetOrDefault(i);
            if (req)
            {
                if (req->state == 0 && animBase)
                {
                    animBase->PlayAnimationById(req->animId, req->speed, 0.0f, 1.0f, 1.0f, 0, true);
                    req->state = 1;
                    req->counter = req->durationMs;
                }
                else if (req->state == 1)
                {
                    if (req->counter != -1)
                    {
                        req->counter -= (int)(dt * 1000.0);
                    }
                    if (req->counter < 0 && animBase)
                    {
                        animBase->StopAnimationById(req->animId);
                        req->state = 0;
                        animationRequestsLooping.RemoveAt(i);
                        delete req;
                    }
                }
            }
        }
    }
}

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

// FUNCTION: 0x00697EE0
void CCObject::SaveToStruct(void *p)
{
    Gff4::BlockRef *out = static_cast<Gff4::BlockRef *>(p);
    // Optional fields share scratch storage once their previous values are saved.
    struct Scratch16
    {
        int a, b, c, d;
    } orientationScratch, valueScratch;
    CGameObject::SaveToStruct(p);
    out->SetVector3(Gff4::FieldId::Position, &position);
    if (out->HasField(Gff4::FieldId::Orientation))
    {
        Quaternion &temp = *reinterpret_cast<Quaternion *>(&orientationScratch);
        Quaternion *q;
        AnimBase *anim = GetAnimation();
        if (anim)
        {
            q = static_cast<Quaternion *>(anim->GetOrientation(&temp));
        }
        else
        {
            const Vector3 *orient = reinterpret_cast<const Vector3 *>(&orientation);
            q = new (&temp)
                Quaternion(Quaternion::FromYawPitchRoll(Vector3::ToAngle(*orient), Vector3::Elevation(orient), 0.0f));
        }
        Quaternion &value = *reinterpret_cast<Quaternion *>(&valueScratch);
        value.x = q->x;
        value.y = q->y;
        value.z = q->z;
        value.w = q->w;
        out->SetQuaternion(Gff4::FieldId::Orientation, &value);
    }
    if (out->HasField(Gff4::FieldId::SavegameObjectLoopingAnimation) && GetAnimation())
    {
        unsigned n = GetAnimation()->nextAnimId;
        out->SetUInt32(Gff4::FieldId::SavegameObjectLoopingAnimation, &n);
    }
    if (EffectsHolder::HasEffectListField(p))
    {
        SEffectsHolder::WriteToSave(p);
    }
    if (out->HasField(Gff4::FieldId::SavegameObjectActive))
    {
        unsigned char b = active && !deactivationPending;
        out->SetUInt8(Gff4::FieldId::SavegameObjectActive, &b);
    }
    if (out->HasField(Gff4::FieldId::SavegameObjectImmortal))
    {
        unsigned char b = static_cast<unsigned char>(immortal);
        out->SetUInt8(Gff4::FieldId::SavegameObjectImmortal, &b);
    }
    if (out->HasField(Gff4::FieldId::SavegameObjectPlot))
    {
        unsigned char b = plot;
        out->SetUInt8(Gff4::FieldId::SavegameObjectPlot, &b);
    }
    ECBase::ECString name(wsA);
    if (out->HasField(Gff4::FieldId::TemplateResRef))
    {
        out->SetStringById(Gff4::FieldId::TemplateResRef, &name);
    }
    if (ScriptVariableTable::SaveStructHasList(p))
    {
        scriptVariables.WriteToSave(out);
    }
    if (eventScriptSet && out->HasField(Gff4::FieldId::SavegameObjectEventScript))
    {
        out->SetStringById(Gff4::FieldId::SavegameObjectEventScript, &eventScriptName);
    }
    if (out->HasField(Gff4::FieldId::SavegameObjectName))
    {
        int *field = static_cast<int *>(out->GetField(Gff4::FieldId::SavegameObjectName));
        if (field)
        {
            if (field[1] == 14)
            {
                LocString *s = nameAttribute.GetValueAddress();
                if (s->isLiteral)
                {
                    out->SetStringById(Gff4::FieldId::SavegameObjectName, s->GetText());
                }
            }
            else
            {
                out->SetTlkString(Gff4::FieldId::SavegameObjectName, nameAttribute.GetValueAddress());
            }
        }
    }
    ECBase::ECString tag(tagText);
    if (name == tag)
    {
        tag = g_emptyString;
    }
    out->SetStringById(Gff4::FieldId::SavegameObjectTag, &tag);
    if (*reinterpret_cast<int *>(static_cast<char *>(g_clientExoApp->GetLoadingData()) + 0x70))
    {
        {
            Gff4::BlockRef &list = *reinterpret_cast<Gff4::BlockRef *>(&orientationScratch);
            if (out->HasField(Gff4::FieldId::SavegameCommandList) &&
                (out->GetStructListField(&list, Gff4::FieldId::SavegameCommandList), list.block))
            {
                list.ResizeList(commandQueue.size());
                if (commandQueue.size() > 0)
                {
                    ECBase::ECList<Command *>::Cursor it;
                    commandQueue.GetFirst(&it);
                    unsigned index = 0;
                    while (it.second)
                    {
                        Command *cmd = ReadCurrentCommand(commandQueue, &it);
                        Gff4::BlockRef &element = *reinterpret_cast<Gff4::BlockRef *>(&valueScratch);
                        list.GetStructListElement(&element, index);
                        if (cmd && element.block)
                        {
                            cmd->Write(0, 0, element);
                        }
                        commandQueue.GetNext_0xC(&it);
                        ++index;
                    }
                }
            }
        }
        if (out->HasField(Gff4::FieldId::SavegameCurrentActionQueue))
        {
            Gff4::BlockRef &list = *reinterpret_cast<Gff4::BlockRef *>(&orientationScratch);
            typedef Gff4::BlockRef *(Gff4::BlockRef::*GetStructOutFn)(Gff4::BlockRef *, unsigned int);
            (out->*reinterpret_cast<GetStructOutFn>(static_cast<Gff4::BlockRef (Gff4::BlockRef::*)(unsigned int)>(
                       &Gff4::BlockRef::GetStructField)))(&list, Gff4::FieldId::SavegameCurrentActionQueue);
            if (list.block)
            {
                CurrentActionQueue *queue = currentActionQueue;
                if (queue)
                {
                    queue->Write(&list);
                }
                else
                {
                    CurrentActionQueue::WriteBlank(&list);
                }
            }
        }
    }
    else
    {
        {
            Gff4::BlockRef &block = *reinterpret_cast<Gff4::BlockRef *>(&valueScratch);
            if (out->HasField(Gff4::FieldId::SavegameCommandList) &&
                (out->GetStructListField(&block, Gff4::FieldId::SavegameCommandList), block.block))
            {
                block.ResizeList(0);
            }
        }
        if (out->HasField(Gff4::FieldId::SavegameCurrentActionQueue))
        {
            Gff4::BlockRef &block = *reinterpret_cast<Gff4::BlockRef *>(&valueScratch);
            typedef Gff4::BlockRef *(Gff4::BlockRef::*GetStructOutFn)(Gff4::BlockRef *, unsigned int);
            (out->*reinterpret_cast<GetStructOutFn>(static_cast<Gff4::BlockRef (Gff4::BlockRef::*)(unsigned int)>(
                       &Gff4::BlockRef::GetStructField)))(&block, Gff4::FieldId::SavegameCurrentActionQueue);
            if (block.block)
            {
                CurrentActionQueue::WriteBlank(&block);
            }
        }
    }
}

// From src/Game/0x006983A0_CCObject_UnregisterEventListener.cpp
// FUNCTION: 0x006983A0
void CCObject::UnregisterEventListener(unsigned int listenerId, int eventType)
{
    void *entry = FindEventEntry(eventType);
    if (entry != 0)
    {
        void *id = (void *)listenerId;
        ((ECBase::ECDynArray<void *> *)((char *)entry + 4))->RemoveValue(id);
    }
}

// From src/Game/0x006983D0_CCObject_RemoveAttachedObject.cpp
// FUNCTION: 0x006983D0
void CCObject::RemoveAttachedObject(unsigned int objectId)
{
    ECBase::ECDynArray<unsigned int> *ids = &attachedIds;
    unsigned int *p = ids->RawFirst();
    unsigned int n = 0;
    if (p)
        n = ids->RawLast() - p;
    if (n)
        ids->RemoveValue(objectId);
}

// From src/Game/0x00698460_CCObject_ListPopFront.cpp
// FUNCTION: 0x00698460
unsigned int CCObject::ListPopFront()
{
    ECBase::ECList<unsigned int> *list = reinterpret_cast<ECBase::ECList<unsigned int> *>(this);
    unsigned int result = 0xffffffff;
    if (list->size() > 0)
    {
        result = list->front();
        list->pop_front();
    }
    return result;
}

// From src/Game/0x00698490_CCObject_IsEventEnabled.cpp
// FUNCTION: 0x00698490
int CCObject::IsEventEnabled(unsigned int key)
{
    return disabledEvents.count(*(int *)&key) == 0;
}

// From src/Game/0x006985A0_CCObject_RaiseProjectileLaunched.cpp
// FUNCTION: 0x006985A0
unsigned char CCObject::RaiseProjectileLaunched(void *eventRecord)
{
    CCObject *q = (CCObject *)GetProjectileQueue();
    unsigned int id = q->ListPopFront();
    CProjectile *p = g_clientExoApp->GetProjectileById(id);
    if (p != 0)
    {
        p->state = 2;
        if (p->usesAmmunition != 0)
        {
            ConsumeAmmunition();
        }
    }
    return 1;
}

// From src/Game/0x006985F0_CCObject_DeliverEventScript.cpp
// FUNCTION: 0x006985F0
void CCObject::DeliverEventScript(CScriptEvent *&ev, ECBase::ECString *name)
{
    if (!ev)
        return;
    {
        CScriptEvent *tmp = 0;

        int eventType = ev->type;
        int enabled = IsEventEnabled(eventType);
        CScriptEvent *checked = ev;
        if (!enabled)
        {
            if (checked)
            {
                delete checked;
                ev = 0;
            }
            return;
        }
        if (name->size() == 0)
        {
            if (ev)
            {
                delete ev;
                ev = 0;
            }
            return;
        }
        {
            CScriptEvent *oldCur = currentScriptEvent;
            currentScriptEvent = ev;
            CScriptEvent *current = ev;
            int target = current->target;
            if (target == -1)
                current->target = CGameObject_data.Get();
            SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification> &objectId = CGameObject_data;
            int type = ev->type;
            int id = objectId.Get();
            g_pVirtualMachine->RunScript(name, id, 1, type);
            SpellRimSlots::OnScriptEvent(ev);
            int listenerType = ev->type;
            void *entry = FindEventEntry(listenerType);
            if (entry != 0)
            {
                ECBase::ECDynArray<unsigned int> *vec = (ECBase::ECDynArray<unsigned int> *)((char *)entry + 4);
                if (vec != 0)
                {
                    unsigned int i = 0;
                    if (i < (unsigned int)vec->size())
                    {
                        do
                        {
                            CClientExoApp *app = g_clientExoApp;
                            CGameObject *obj = app->GetGameObjectById(*(int *)vec->At(i));
                            if (obj != 0 && IsEventEnabled(ScriptConst::EVENT_TYPE_LISTENER) == 1)
                            {
                                tmp = new CScriptEvent();
                                tmp->type = ScriptConst::EVENT_TYPE_LISTENER;
                                tmp->creator = CGameObject_data.Get();
                                if (obj->AsObject() != 0)
                                {
                                    CCObject *o = obj->AsObject();
                                    o->redirectedEvent = ev;
                                    o->RunEventScript(tmp);
                                    o->redirectedEvent = 0;
                                }
                                else if (obj->typeId == 4)
                                {
                                    CCArea *a = (CCArea *)obj->AsArea();
                                    a->redirectedEvent = ev;
                                    a->RunAreaEventScript(tmp);
                                    a->redirectedEvent = 0;
                                }
                                else if (obj->typeId == 3)
                                {
                                    CCModule *m = (CCModule *)obj->AsModule();
                                    m->redirectedEvent = ev;
                                    m->RunEventScripts(tmp);
                                    m->redirectedEvent = 0;
                                }
                            }
                            ++i;
                        } while (i < (unsigned int)vec->size());
                    }
                }
            }
            if (ev)
            {
                delete ev;
                ev = 0;
            }
            currentScriptEvent = oldCur;
        }
    }
}

// From src/Game/0x00698850_CCObject_RaiseEnterOrExitEvent.cpp
// FUNCTION: 0x00698850
void CCObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject, unsigned char runNow)
{
    CCArea *area = GetArea();
    if (area == 0 || area->loadedFromSave == 0)
    {
        unsigned int obj = CGameObject_data.Get();
        int key = enter ? ScriptConst::EVENT_TYPE_ENTER : ScriptConst::EVENT_TYPE_EXIT;
        if (IsEventEnabled(key) == 1)
        {
            CScriptEvent *ev = new CScriptEvent();
            ev->type = key;
            ev->creator = a;
            ev->target = b;
            ev->SetInteger(0, (int)otherObject);
            ev->SetObject(0, obj);
            if (!runNow)
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, b, obj, 10, ev);
            else
                EventHandler(10, b, ev, 0, 0);
        }
    }
}

// From src/Game/0x00698960_CCObject_RunEventScript.cpp
// FUNCTION: 0x00698960
void CCObject::RunEventScript(CScriptEvent *&ev)
{
    if (ev != 0)
    {
        ECBase::ECString local;
        if (g_rules != 0)
        {
            C2DASource *table = g_rules->gdaStore->FindTable(0x72);
            if (table != 0)
            {
                int id = ev->type;
                table->GetStringByRowId(id, 0xf333fe09, &local);
            }
        }
        if (local.size() == 0)
        {
            if (ev->ownScript.size() == 0)
            {
                local = eventScriptName;
            }
            else
            {
                local = ev->ownScript;
            }
        }
        DeliverEventScript(ev, &local);
    }
}

// From src/Game/0x00698A50_CCObject_EventHandler.cpp
// FUNCTION: 0x00698A50
void CCObject::EventHandler(int event, int a, void *data, int b, int c)
{
    if (event == 1)
    {
        void *d = data;
        if (d != 0)
        {
            g_pVirtualMachine->RunScriptSituation((void **)d, CGameObject_data.Get(), event);
            return;
        }
    }
    else if (event == 0x1c)
    {
        void *d = data;
        if (d != 0)
        {
            g_VirtualMachine->RunScriptSituation((void **)d, CGameObject_data.Get(), 1);
            return;
        }
    }
    else
    {
        if (event == 3)
        {
            Play((int)data, 1.0f, -2.0f, 1);
            return;
        }
        if (event == 4)
        {
            OnAnimationEvent(data, false);
            return;
        }
        if (event == 10)
        {
            CScriptEvent *p = (CScriptEvent *)data;
            RunEventScript(p);
            return;
        }
        if (event == 8 || event == 0x13)
        {
            CDataArrays *d = (CDataArrays *)data;
            if (d == 0)
            {
                return;
            }
            int o = d->GetObject(0);
            if (o != a)
            {
                return;
            }
        }
        else if (event == 0x1d)
        {
            currentScriptEvent = (CScriptEvent *)data;
        }
        else
        {
            if (event == 0xb)
            {
                if (destroyable == 0)
                {
                    return;
                }
                RemoveFromArea();
                delete this;
                return;
            }
            if (event == 5)
            {
                AddEffect(data);
                return;
            }
            if (event == 0xe)
            {
                if (data == 0)
                {
                    return;
                }
                RemoveEffectById(((CGameEffect *)data)->id);
                return;
            }
            if (event == 2)
            {
                RemoveFromArea();
            }
            return;
        }
        int g = CGameObject_data.Get();
        g_pVirtualMachine->RunScript((ECBase::ECString *)((CDataArrays *)data)->GetString(0), g, 1, -1);
    }
}

// From src/Game/0x00698C00_CCObject_SetEventEnabled.cpp
// FUNCTION: 0x00698C00
void CCObject::SetEventEnabled(int event, int enable)
{
    if (enable == 0)
    {
        disabledEvents.insert(event);
        return;
    }
    disabledEvents.erase(event);
}

// From src/Game/0x00698CD0_CCObject_SetActive.cpp
// FUNCTION: 0x00698CD0
void CCObject::SetActive(unsigned char active)
{
    if (active != 0 && this->active != 0 && this->deactivationPending != 0)
    {
        this->deactivationPending = 0;
        return;
    }
    bool changed = this->active != active;
    this->active = active;
    this->deactivationPending = 0;
    if (changed)
    {
        if (this->isPlotDestination != 0)
        {
            Journal *j = g_clientExoApp->GetJournal();
            j->RebuildPlotDestinations();
        }
        if (this->isPlotGiver != 0)
        {
            Journal *j = g_clientExoApp->GetJournal();
            j->RebuildPlotGivers();
        }
    }
    this->UpdateAILevel();
    if (active != 0)
    {
        if (this->sceneControlled != 0)
        {
            unsigned int id = CGameObject_data.Get();
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(id))
                goto lab;
        }
        this->SetVisible(1);
    }
    else
    {
        this->SetVisible(0);
    }
lab:
    if (this->sceneControlled != 0)
    {
        if (active != 0)
        {
            unsigned int id = CGameObject_data.Get();
            int idx = g_lodManager.tail.IndexOf(id);
            if (idx == -1)
            {
                reinterpret_cast<std::vector<void *> *>(&g_lodManager.tail)->push_back(reinterpret_cast<void *&>(id));
            }
            g_lodManager.bandPassTimer = -1.0f;
        }
        else
        {
            this->SetModelLodLevel(3);
            unsigned int id = CGameObject_data.Get();
            g_lodManager.tail.RemoveValue(id);
        }
    }
    if (changed)
    {
        if (this->objectTimer != 0)
        {
            this->objectTimer->Update();
        }
        if (active != 0)
        {
            this->ResumeEffects();
            return;
        }
        this->RemoveVisualEffects();
        RemoveSyncEffects();
        this->ForScript_ClearAllCommands(1, 1);
    }
}

// From src/Game/0x00698E50_CCObject_SetSceneControlled.cpp
// FUNCTION: 0x00698E50
void CCObject::SetSceneControlled(unsigned int scene)
{
    sceneControlled = (unsigned char)scene;
    if ((unsigned char)scene != 0 && (unsigned char)IsActive())
    {
        scene = CGameObject_data.Get();
        int idx = g_lodManager.tail.IndexOf(scene);
        if (idx != -1)
        {
            return;
        }
        reinterpret_cast<std::vector<void *> *>(&g_lodManager.tail)->push_back(reinterpret_cast<void *&>(scene));
        return;
    }
    scene = CGameObject_data.Get();
    g_lodManager.tail.RemoveValue(scene);
}

// FUNCTION: 0x00698ED0
int CCObject::LoadFromStruct(void *saveStruct)
{
    Gff4::BlockRef *s = static_cast<Gff4::BlockRef *>(saveStruct);
    if (s->block)
    {
        SetPosition(
            static_cast<const Math::Vector4f *>(s->ReadVector3ById(&Quaternion(), Gff4::FieldId::Position, &position)),
            false);
        if (s->HasField(Gff4::FieldId::Orientation))
        {
            placementRotation = s->GetQuaternion(Gff4::FieldId::Orientation, placementRotation);
            SetOrientation(reinterpret_cast<const __m128 *>(
                placementRotation.GetYAxis(reinterpret_cast<Vector3 *>(&Math::Vector4f()))));
        }
        if (s->HasField(Gff4::FieldId::SavegameObjectLoopingAnimation) && GetAnimation())
        {
            unsigned int def = 0;
            unsigned int id = s->GetRawDword(Gff4::FieldId::SavegameObjectLoopingAnimation, &def);
            GetAnimation()->nextAnimId = id;
            ECBase::ECString tree(L"");
            ECBase::ECString name(L"");
            GetAnimation()->SetCurrentAnimation(id, 1.0f, 2.5f, 0.0f, &name, &tree, true);
        }
        if (EffectsHolder::HasEffectListField(s))
            SEffectsHolder::ReadFromSave(0, 0, s);
        if (s->HasField(Gff4::FieldId::SavegameObjectActive))
        {
            unsigned char d = active;
            active = s->GetUInt8(Gff4::FieldId::SavegameObjectActive, &d) != 0;
        }
        if (s->HasField(Gff4::FieldId::SavegameObjectImmortal))
        {
            unsigned char d = (unsigned char)immortal;
            immortal = s->GetUInt8(Gff4::FieldId::SavegameObjectImmortal, &d) != 0;
        }
        if (s->HasField(Gff4::FieldId::SavegameObjectPlot))
        {
            unsigned char d = plot;
            plot = s->GetUInt8(Gff4::FieldId::SavegameObjectPlot, &d) != 0;
        }
        if (ScriptVariableTable::SaveStructHasList(s))
            scriptVariables.ReadFromSave(s, 0, true);
        if (s->HasField(Gff4::FieldId::SavegameObjectEventScript))
        {
            void *const d = 0;
            ECBase::ECString v = s->GetStringById(Gff4::FieldId::SavegameObjectEventScript,
                                                  *reinterpret_cast<const ECBase::ECString *>(&d));
            if (!v.empty() && v != &eventScriptName)
            {
                eventScriptName = v;
                eventScriptSet = 1;
            }
        }
        if (s->HasField(Gff4::FieldId::SavegameObjectName))
        {
            Gff4::Field *field = static_cast<Gff4::Field *>(s->GetField(Gff4::FieldId::SavegameObjectName));
            if (field)
            {
                if (field->typeWord == 14)
                {
                    ECBase::ECString v = s->GetStringById(Gff4::FieldId::SavegameObjectName, L"");
                    if (!v.empty())
                        SetNameText(&v);
                }
                else
                {
                    LocString v;
                    v = s->GetTlkString(Gff4::FieldId::SavegameObjectName, v);
                    ForScript_SetLocName(v);
                }
            }
        }
        ECBase::ECString res;
        if (s->HasField(Gff4::FieldId::TemplateResRef))
        {
            void *const d = 0;
            res = s->GetStringById(Gff4::FieldId::TemplateResRef, *reinterpret_cast<const ECBase::ECString *>(&d));
        }
        wsA = res;
        void *const d = 0;
        ECBase::ECString tag =
            s->GetStringById(Gff4::FieldId::SavegameObjectTag, *reinterpret_cast<const ECBase::ECString *>(&d));
        if (!!tag.empty())
            tag = res;
        if (tag != &tagText)
            SetTag(&tag);
        teamId = s->GetRawDword(Gff4::FieldId::SavegameTeamID, (unsigned int *)&teamId);
        if (s->HasField(Gff4::FieldId::SavegameObjectInteractionRadius))
            interactionRadius = s->GetFloat(Gff4::FieldId::SavegameObjectInteractionRadius, interactionRadius);
        if (static_cast<GameModeLoadingState *>(g_clientExoApp->GetLoadingData())->loadedFromSave)
        {
            if (s->HasField(Gff4::FieldId::SavegameCommandList))
            {
                Gff4::BlockRef list;
                s->GetStructListField(&list, Gff4::FieldId::SavegameCommandList);
                if (list.block && list.GetListCount() > 0)
                {
                    AIMaster *ai = g_clientExoApp->aiMaster;
                    CSCommandHandler *h = ai->commandHandler;
                    for (unsigned int i = 0; i < list.GetListCount(); ++i)
                    {
                        Gff4::BlockRef item;
                        list.GetStructListElement(&item, i);
                        if (item.block)
                        {
                            Command *c = h->NewCommand();
                            if (c->Read(0, 0, item))
                                commandQueue.push_back(c);
                            else
                                h->pool.Release(&c);
                        }
                    }
                }
            }
            if (s->HasField(Gff4::FieldId::SavegameCurrentActionQueue) && currentActionQueue)
            {
                Gff4::BlockRef item = s->GetStructField(Gff4::FieldId::SavegameCurrentActionQueue);
                if (item.block)
                    currentActionQueue->Read(&item);
            }
        }
        return 1;
    }
    return 0;
}

// From src/Game/0x00699EB0_CCObject_SetFacingAngle.cpp
// FUNCTION: 0x00699EB0
void CCObject::SetFacingAngle(float angle)
{
    __declspec(align(16)) float v[3];
    float s;
    float c;
    float rad = (float)(-angle * 0.017453279346227646);
    DAO_SinCos(rad, &c, &s);
    v[0] = c;
    v[1] = s;
    v[2] = 0.0f;
    SetOrientation((const __m128 *)v);
}

// From src/Game/0x00699F20_CCObject_CallAttributeVfunction15.cpp
// FUNCTION: 0x00699F20
unsigned char CCObject::GetObjectType()
{
    return (unsigned char)(int)GetTypeTag();
}

// From src/Game/0x00699F30_CCObject_PlayAnimation.cpp
// FUNCTION: 0x00699F30
void CCObject::PlayAnimation(unsigned int animId)
{
    Play(animId, 1.0f, -2.0f, 1);
}

// From src/Game/0x00699F60_CCObject_SetFadeScale.cpp
// FUNCTION: 0x00699F60
void CCObject::SetFadeScale(float value)
{
    fadeScale = value;
}

// FUNCTION: 0x00616BF0
void CCObject::SetNameText(ECBase::ECString *text)
{
    nameAttribute.GetValueAddress()->SetText(*text);
    nameAttribute.NotifyObservers();
}

// From src/Game/0x00699F80_CCObject_ForScript_SetLocName.cpp
// FUNCTION: 0x00699F80
void CCObject::ForScript_SetLocName(const LocString &locName)
{
    nameAttribute.Set(locName);
}

// From src/Game/0x00699FA0_CCObject_IsActive.cpp
// FUNCTION: 0x00699FA0
unsigned char CCObject::IsActive()
{
    return (active != 0 && deactivationPending == 0) ? 1 : 0;
}

// From src/Game/0x00699FC0_CCObject_SetAILevel.cpp
// FUNCTION: 0x00699FC0
void CCObject::SetAILevel(int level)
{
    aiLevel = level;
}

// From src/Game/0x00699FD0_CCObject_ForScript_SetPlot.cpp
// FUNCTION: 0x00699FD0
void CCObject::ForScript_SetPlot(unsigned char p)
{
    plot = p;
}

// From src/Game/0x00699FE0_CCObject_ForScript_Engine_SetImmortal.cpp
// FUNCTION: 0x00699FE0
void CCObject::ForScript_Engine_SetImmortal(int param_1)
{
    immortal = param_1;
}

// From src/Game/0x00699FF0_CCObject_ForScript_SetGroupId.cpp
// FUNCTION: 0x00699FF0
void CCObject::ForScript_SetGroupId(int param_1)
{
    groupId = param_1;
}

// From src/Game/0x0069A000_CCObject_GetAnimation.cpp
// FUNCTION: 0x0069A000
AnimBase *CCObject::GetAnimation()
{
    return animBase;
}

// From src/Game/0x0069A010_CCObject_EndManualPlacement.cpp
// FUNCTION: 0x0069A010
void CCObject::EndManualPlacement()
{
    this->manualPlacement = 0;
}

// From src/Game/0x0069A020_CCObject_GetObjectInteractive.cpp
// FUNCTION: 0x0069A020
unsigned char CCObject::GetObjectInteractive()
{
    return interactive;
}

// From src/Game/0x0069A030_CCObject_GetHeight.cpp
// FUNCTION: 0x0069A030
float CCObject::GetHeight(bool a0)
{
    return 0.0f;
}

// From src/Game/0x0069A090_CCObject_GetStrikePoint.cpp
// FUNCTION: 0x0069A090
Math::Vector4f *CCObject::GetStrikePoint(Math::Vector4f *__restrict out, int unused)
{
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    return out;
}

// From src/Game/0x0069A0C0_CCObject_GetObjectTimer.cpp
// FUNCTION: 0x0069A0C0
void *CCObject::GetObjectTimer()
{
    return objectTimer;
}

// From src/Game/0x0069A0E0_CCObject_MeleeRingSpot.cpp
// FUNCTION: 0x0069A0E0
unsigned char CCObject::MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float space, bool claim, int flag)
{
    __m128 v = *(__m128 *)&position;
    out->v = v;
    return 1;
}

// From src/Game/0x0069A110_CCObject_SetMouseOver.cpp
// FUNCTION: 0x0069A110
void CCObject::SetMouseOver(int value)
{
    mouseOver = (unsigned char)value;
    UpdateGlow();
}

// From src/Game/0x0069A6E0_CCObject_QueueLoopingAnimationRequest.cpp
// FUNCTION: 0x0069A6E0
void CCObject::QueueLoopingAnimationRequest(unsigned int animId, int durationMs, float speed, int flag)
{
    IsAnimationLooping(animId);
    AnimationRequest *req = (AnimationRequest *)::operator new(sizeof(AnimationRequest));
    if (req)
        req = &req->AnimationRequest::AnimationRequest();
    else
        req = 0;
    float *sp = &req->speed;
    req->animId = animId;
    int *dp = &req->durationMs;
    *dp = durationMs;
    *sp = speed;
    req->flag = flag;
    AnimationRequest *item = req;
    req->state = 0;
    animationRequestsLooping.push_back(item);
}

// From src/Game/0x0069A740_CCObject_QueueOnceAnimationRequest.cpp
// FUNCTION: 0x0069A740
void CCObject::QueueOnceAnimationRequest(unsigned int animId, int durationMs, float speed, int flag)
{
    IsAnimationLooping(animId);
    AnimationRequest *req = (AnimationRequest *)::operator new(sizeof(AnimationRequest));
    if (req)
        req = &req->AnimationRequest::AnimationRequest();
    else
        req = 0;
    float *sp = &req->speed;
    req->animId = animId;
    int *dp = &req->durationMs;
    *dp = durationMs;
    *sp = speed;
    req->flag = flag;
    AnimationRequest *item = req;
    req->state = 0;
    animationRequestsOnce.push_back(item);
}

// From src/Game/0x0069A7A0_CCObject_ApplyShownInRoomFlag.cpp
template <> inline __declspec(noinline) void std::vector<GraphicsStructures::Object *>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}
template <> inline __declspec(noinline) void std::vector<CCVisualEffect *>::_Tidy()
{
    if (_Myfirst != 0)
    {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}
template <> inline ECBase::ECDynArray<GraphicsStructures::Object *>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<CCVisualEffect *>::~ECDynArray()
{
}

// FUNCTION: 0x0069A7A0
void CCObject::ApplyShownInRoomFlag()
{
    bool shown = GetShownInRoom();
    ECBase::ECDynArray<GraphicsStructures::Object *> models(0);
    AppendModelObjects(reinterpret_cast<std::vector<unsigned int> *>(&models));
    ECBase::ECDynArray<CCVisualEffect *> effects(0);
    unsigned int objectId = CGameObject_data.Get();
    VfxManager::Get()->CollectEffectsOfObject(objectId, &effects);
    for (unsigned int i = 0; i < effects.size(); ++i)
    {
        CCVisualEffect *effect = effects[i];
        if (effect != 0)
        {
            SEffectsHolder *holder = reinterpret_cast<SEffectsHolder *>(reinterpret_cast<char *>(effect) + 0x70);
            AnimBase *anim = holder->GetAnimation();
            if (anim != 0)
            {
                models.Add(reinterpret_cast<GraphicsStructures::Object *>(anim->modelLods->currentModel));
            }
        }
    }
    for (unsigned int i = 0; i < models.size(); ++i)
    {
        if (models[i] != 0)
        {
            if (shown)
            {
                reinterpret_cast<Graphics::IBaseObject *>(models[i])->SetFlagBits(1);
            }
            else
            {
                reinterpret_cast<Graphics::IBaseObject *>(models[i])->ClearFlagBits(1);
            }
        }
    }
}

// From src/Game/0x0069A920_CCObject_AppendModelObjects.cpp
// FUNCTION: 0x0069A920
void CCObject::AppendModelObjects(std::vector<unsigned int> *outVector)
{
    if (CCObject::GetCurrentModel())
    {
        unsigned int id = (unsigned int)CCObject::GetCurrentModel();
        outVector->push_back(id);
    }
}

// From src/Game/0x0069A950_CCObject_SetVisible.cpp
// FUNCTION: 0x0069A950
void CCObject::SetVisible(bool show)
{
    if (visible == (unsigned char)show)
    {
        return;
    }
    int mode = g_clientExoApp->GetGameMode();
    bool immediate;
    if (mode == ScriptConst::GM_EXPLORE || mode == ScriptConst::GM_COMBAT)
    {
        immediate = true;
    }
    else
    {
        immediate = false;
    }
    visible = (unsigned char)show;
    if (show)
    {
        if (registeredInWorld == 0)
        {
            g_clientExoApp->clientAIMaster->AddObject(this);
            registeredInWorld = 1;
        }
        CCArea *area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0)
        {
            AddToScene(area->scene);
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(CGameObject_data.Get()))
            {
                ApplyAllEffects(0);
            }
            if (immediate)
            {
                SetVisibilityTarget(1);
            }
            else
            {
                SetVisibilityImmediate(1);
            }
        }
    }
    else
    {
        if (immediate)
        {
            SetVisibilityTarget(0);
        }
        else
        {
            SetVisibilityImmediate(0);
            if (registeredInWorld != 0)
            {
                g_clientExoApp->clientAIMaster->UnregisterObject(this);
                registeredInWorld = 0;
            }
            ResetVisualState();
        }
    }
    UpdateFade();
    UpdatePlotMarker();
    typedef bool (Input::*IsDownConstFn)(const int &);
    const IsDownConstFn isDown = reinterpret_cast<IsDownConstFn>(static_cast<bool (Input::*)(int *)>(&Input::IsDown));
    bool first = (Input::Get()->*isDown)(0x2d);
    bool second = (Input::Get()->*isDown)(0x2d);
    UpdateInteractionMarker(first, second);
    ApplyShownInRoomFlag();
}

// From src/Game/0x0069B270_CCObject_RegisterEventListener.cpp
// FUNCTION: 0x0069B270
void CCObject::RegisterEventListener(unsigned int listenerId, int eventType)
{
    EventListenerEntry *entry = FindEventEntry(eventType);
    if (!entry)
    {
        entry = (EventListenerEntry *)new EventListener();
        reinterpret_cast<EventListener *>(entry)->eventType = eventType;
        bool inserted = false;
        for (unsigned int i = 0; i < eventListeners.size(); ++i)
        {
            EventListenerEntry *cur = *eventListeners.GetOrDefault(i);
            if (cur && eventType < reinterpret_cast<EventListener *>(cur)->eventType)
            {
                eventListeners.InsertAt(entry, i);
                inserted = true;
                break;
            }
        }
        if (!inserted)
        {
            eventListeners.push_back(entry);
        }
    }
    reinterpret_cast<EventListener *>(entry)->objects.push_back((int)listenerId);
}

// From src/Game/0x0069B3D0_CCObject_Play.cpp
static __forceinline void PlayNamed(CCObject *self, unsigned int anim, float speed, float blend,
                                    const ECBase::ECString &name1, const ECBase::ECString &name2)
{
    self->PlayOnAnimBase(anim, speed, blend, 0.0f, (ECBase::ECString *)&name1, (ECBase::ECString *)&name2, 1);
}

// FUNCTION: 0x0069B3D0
void CCObject::Play(int animId, float speed, float blend, unsigned char flag)
{
    if (blend <= -2.0f)
    {
        int iVar3 = ((CCCreature *)this)->AnimationStepLength(animId);
        iVar3 = BlendLength(iVar3, blend);
        blend = (float)(1000.0 / iVar3);
    }
    if (GdaTables::AnimTypeHasFlag(animId, 2) != 1)
    {
        if (HasAnimation(animId))
        {
            if (animBase != 0)
            {
                if (animId == 1)
                {
                    int r = rand();
                    float jitter = (float)(r % (90 * animId)) / 100.0 - 0.44999998807907104;
                    speed = jitter + speed;
                }
                PlayNamed(this, animId, speed, blend, L"", L"");
                animPlayFlag = 0;
            }
        }
        else
        {
            if (GetCreature() == 0)
                return;
            int anim = GdaTables::GetAnimReplacement((unsigned short)animId);
            if (!HasAnimation(anim))
                return;
            PlayNamed(this, anim, speed, blend, L"", L"");
            animPlayFlag = 0;
        }
        OnAnimationPlayed();
    }
    else
    {
        if (IsAnimationLooping(animId) == 1)
            QueueLoopingAnimationRequest(animId, -1, speed, 0);
        else
            QueueOnceAnimationRequest(animId, 0, speed, 0);
    }
}

// From src/Game/0x0069B640_CCObject_SetShownInRoom.cpp
// FUNCTION: 0x0069B640
void CCObject::SetShownInRoom(unsigned char on)
{
    if (shownInRoom != on)
    {
        shownInRoom = on;
        ApplyShownInRoomFlag();
    }
}

// From src/Game/0x0069B660_CCObject_SaveSchema_IdTagPosition.cpp
// FUNCTION: 0x0069B660
void __cdecl CCObject::SaveSchema_IdTagPosition(void *builder, int arg2)
{
    typedef void(__cdecl * DefineObjectIdField)(void *, int);
    reinterpret_cast<DefineObjectIdField>(&CGameObject::DefineObjectIdField)(builder, arg2);
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    AddField addField = &Gff4::Template::AddField;
    Gff4::Template *schema = static_cast<Gff4::Template *>(builder);
    (schema->*reinterpret_cast<AddTypeWord>(addField))(Gff4::FieldId::SavegameObjectTag, Gff4::TypeWord(0xe));
    (schema->*reinterpret_cast<AddTypeWord>(addField))(Gff4::FieldId::Position, Gff4::TypeWord(0xa));
}

// From src/Game/0x0069B6A0_CCObject_SaveSchema_TemplateResRef.cpp
// FUNCTION: 0x0069B6A0
void CCObject::SaveSchema_TemplateResRef(void *builder, int unused)
{
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddSaveField)(unsigned int, Gff4::FieldType);
    AddField addField = &Gff4::Template::AddField;
    Gff4::Template *schema = static_cast<Gff4::Template *>(builder);
    (schema->*reinterpret_cast<AddSaveField>(addField))(Gff4::FieldId::TemplateResRef, Gff4::FieldType(0xe));
}

// From src/Game/0x0069B6C0_CCObject_SaveSchema_Orientation.cpp
// FUNCTION: 0x0069B6C0
void CCObject::SaveSchema_Orientation(void *builder, int unused)
{
    static_cast<Gff4::Template *>(builder)->AddField(Gff4::FieldId::Orientation, Gff4::FieldType(0xd));
}

// From src/Game/0x0069B6E0_CCObject_SaveSchema_Active.cpp
// FUNCTION: 0x0069B6E0
void CCObject::SaveSchema_Active(void *builder, int unused)
{
    // TypeWord supplies the converting constructor for the packed field word.
    typedef void (Gff4::Template::*AddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddTypeWord)(unsigned int, Gff4::TypeWord);
    AddField addField = &Gff4::Template::AddField;
    (static_cast<Gff4::Template *>(builder)->*reinterpret_cast<AddTypeWord>(addField))(
        Gff4::FieldId::SavegameObjectActive, Gff4::TypeWord(0));
}
// (end)

// From src/Game/0x0069B700_CCObject_SaveSchema_InteractionRadius.cpp
// FUNCTION: 0x0069B700
void CCObject::SaveSchema_InteractionRadius(void *builder, int unused)
{
    static_cast<Gff4::Template *>(builder)->AddField(Gff4::FieldId::SavegameObjectInteractionRadius,
                                                     Gff4::FieldType(8));
}

// From src/Game/0x0069B720_CCObject_SaveSchema_Immortal.cpp
// FUNCTION: 0x0069B720
void CCObject::SaveSchema_Immortal(Gff4::Template *builder, int unused)
{
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    (builder->*reinterpret_cast<AddFieldWord>(static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
                   &Gff4::Template::AddField)))(Gff4::FieldId::SavegameObjectImmortal, Gff4::TypeWord(0));
}

// From src/Game/0x0069B740_CCObject_SaveSchema_Plot.cpp
// FUNCTION: 0x0069B740
void CCObject::SaveSchema_Plot(void *builder, int unused)
{
    static_cast<Gff4::Template *>(builder)->AddField(Gff4::FieldId::SavegameObjectPlot, Gff4::FieldType());
}

// From src/Game/0x0069B760_CCObject_SaveSchema_IsPlotGiver.cpp
// FUNCTION: 0x0069B760
void CCObject::SaveSchema_IsPlotGiver(Gff4::Template *builder, int unused)
{
    typedef void (Gff4::Template::*AddFieldWord)(unsigned int, Gff4::TypeWord);
    (builder->*reinterpret_cast<AddFieldWord>(static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(
                   &Gff4::Template::AddField)))(Gff4::FieldId::SavegameIsPlotGiver, Gff4::TypeWord(0));
}

// From src/Game/0x0069B830_CCObject_RemoveInteractiveEffect.cpp
// FUNCTION: 0x0069B830
void CCObject::RemoveInteractiveEffect()
{
    EffectMatcherVector v(0);
    EffectMatcher m;
    m.fn = (void *)&EffectMatcher::TypeIs;
    m.arg = 2;
    m.flag = 0;
    v.push_back(m);
    m.fn = (void *)&EffectMatcher::DurationTypeIs;
    m.arg = 5;
    m.flag = 0;
    v.push_back(m);
    m.fn = (void *)&EffectMatcher::InvalidWordIs;
    m.arg = 0;
    m.flag = 0;
    v.push_back(m);
    RemoveMatchingEffects(&v, true);
}

template __declspec(noinline) bool std::vector<void *>::empty() const;

class MatcherPattern : public EffectMatcherVector
{
  public:
    __forceinline MatcherPattern(EffectMatcher &matcher, void *predicate, int argument, bool flag)
        : EffectMatcherVector(0)
    {
        matcher.fn = predicate;
        matcher.arg = argument;
        matcher.flag = flag;
        push_back(matcher);
    }
};

// From src/Game/0x0069B900_CCObject_AddInteractiveEffect.cpp
// FUNCTION: 0x0069B900
void CCObject::AddInteractiveEffect()
{
    if (ShouldShowInteractiveEffect())
    {
        EffectMatcher m;
        MatcherPattern matchers(m, (void *)&EffectMatcher::TypeIs, 2, false);
        m.fn = (void *)&EffectMatcher::DurationTypeIs;
        m.arg = 5;
        m.flag = false;
        matchers.push_back(m);
        m.fn = (void *)&EffectMatcher::InvalidWordIs;
        m.arg = 0;
        m.flag = false;
        matchers.push_back(m);
        EffectList *list = static_cast<SEffectsHolder *>(this)->GetEffectList();
        ECBase::ECDynArray<void *> found(0);
        list->CollectEffectsMatchingPattern(&found, &matchers);
        if (found.empty())
        {
            CGameEffect *effect = new CGameEffect(2);
            if (effect != 0)
            {
                effect->durationType = 5;
                int creatorId = CGameObject_data.Get();
                CGameEffect::SetCreatorFromObjectId(effect, creatorId);
                AddEffect(effect);
            }
        }
    }
}

// From src/Game/0x0069BA70_CCObject_SetObjectInteractive.cpp
// FUNCTION: 0x0069BA70
void CCObject::SetObjectInteractive(unsigned char value)
{
    interactive = value;
    if (ShouldShowInteractiveEffect())
    {
        AddInteractiveEffect();
        return;
    }
    RemoveInteractiveEffect();
}

// The base slot is a no-op (Stub::NoOp_4's body); CCCreature and CCPlaceable override it.
void CCObject::SetPlotDestination(bool)
{
}

// From src/Game/0x0069F590_CCCreature_SetAnimationPaused.cpp
// FUNCTION: 0x0069F590
void CCCreature::SetAnimationPaused(unsigned char paused)
{
    CCObject::SetAnimationPaused(paused);
    if (paused)
        GetLookAt()->Disable();
    else
        GetLookAt()->Enable();
}

// FUNCTION: 0x006A0190
void CCCreature::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    MarkPlacementDirty(false);
}

// From src/Game/0x006A0EA0_CCCreature_SetShownInRoom.cpp
// FUNCTION: 0x006A0EA0
void CCCreature::SetShownInRoom(unsigned char on)
{
    if (on != shownInRoom)
    {
        CCObject::SetShownInRoom(on);
        if (on)
        {
            timeSinceFullUpdate = -1.0f;
        }
    }
}

// From src/Game/0x006A2170_CCCreature_SetTag.cpp
// FUNCTION: 0x006A2170
void CCCreature::SetTag(void *tagValue)
{
    CCObject::SetTag(tagValue);
    tag.Set(tagText);
}

// From src/Game/0x006A9460_CCCreature_RemoveVisualEffects.cpp
// FUNCTION: 0x006A9460
void CCCreature::RemoveVisualEffects()
{
    SetSelectionVfx(0, 0);
    CCObject::RemoveVisualEffects();
}

// From src/Game/0x006AA7E0_CCCreature_Play.cpp
// FUNCTION: 0x006AA7E0
void CCCreature::Play(int animId, float speed, float blend, unsigned char flag)
{
    int oldState = GdaTables::GetAnimState(CCObject::GetPlayingAnimation());
    int newState = GdaTables::GetAnimState(animId);
    CCObject::Play(animId, speed, blend, 1);
    if (flag != 0 || animId == 1)
    {
        syncAlign.SetRate(0.0f);
        syncAlign.StopPartnerRate();
    }
    if (!CCObject::HasAnimation(animId))
    {
        return;
    }
    if (animId == 100 || animId == 110)
    {
        SetCombatTrees(1);
    }
    else if (animId == 101 || animId == 111)
    {
        SetCombatTrees(0);
    }
    if (newState == 1 || newState != oldState)
    {
        MarkPlacementDirty(false);
    }
}

// From src/Game/0x006AA890_CCCreature_SetVisible.cpp
// FUNCTION: 0x006AA890
void CCCreature::SetVisible(bool visible)
{
    if (visible != this->visible)
    {
        CCObject::SetVisible(visible);
        if (!visible)
        {
            this->timeSinceFullUpdate = 0.0f;
            this->modelOnScreen = visible;
        }
        else
        {
            this->timeSinceFullUpdate = -1.0f;
        }
        this->UpdateAILevel();
        UpdateCoarseSelectionActor();
        SetEquippedItemsEffectsActive(visible);
        RefreshControllerInteraction();
        this->movementController.visible = visible;
    }
}

// From src/Game/0x006AA8F0_CCCreature_FadeOutFinishedAnimation.cpp
// FUNCTION: 0x006AA8F0
bool CCCreature::FadeOutFinishedAnimation(void *event)
{
    if (((AnimationEvent *)event)->GetAnimationId() == 0x6d)
    {
        if (!IsInCombat())
        {
            if (!combatData->WeaponsDrawn())
            {
                SetCombatTrees(0);
            }
        }
    }
    return CCObject::FadeOutFinishedAnimation(event);
}

// From src/Game/0x0073C5E0_CCObject_GetPreviousCommand.cpp
// FUNCTION: 0x0073C5E0
Command *CCObject::GetPreviousCommand()
{
    return previousCommand;
}

// From src/Game/0x0073C5F0_CCObject_GetCurrentCommand.cpp
// FUNCTION: 0x0073C5F0
Command *CCObject::GetCurrentCommand()
{
    return this->currentActionQueue->command;
}

// From src/Game/0x0073C600_CCObject_GetCurrentCommandType.cpp
// FUNCTION: 0x0073C600
int CCObject::GetCurrentCommandType()
{
    Command *cur = currentActionQueue->command;
    if (cur != 0)
    {
        return cur->type;
    }
    return ScriptConst::COMMAND_TYPE_INVALID;
}

// From src/Game/0x0073C650_CCObject_HasCommandOfType.cpp
// FUNCTION: 0x0073C650
unsigned char CCObject::HasCommandOfType(int type)
{
    bool found = true;
    if (GetCurrentCommandType() != type)
    {
        found = false;
        CommandCursor it;
        Command *node = *commandQueue.GetFirst(&it);
        while (node)
        {
            if (node->type == type)
            {
                found = true;
                break;
            }
            node = *commandQueue.GetNext_0xC(&it);
        }
    }
    return found;
}

// From src/Game/0x0073C6D0_CCObject_GetCommandByIndex.cpp
// FUNCTION: 0x0073C6D0
int CCObject::GetCommandByIndex(unsigned short param_1)
{
    CommandCursor it;
    Command *cmd = *commandQueue.GetFirst(&it);
    unsigned int idx = 0;
    if (cmd != 0)
    {
        do
        {
            if (idx == param_1)
            {
                return (int)cmd;
            }
            cmd = *commandQueue.GetNext_0xC(&it);
            ++idx;
        } while (cmd != 0);
    }
    return 0;
}

// From src/Game/0x0073C730_CCObject_ClearCurrentCommand.cpp
// FUNCTION: 0x0073C730
void CCObject::ClearCurrentCommand(int p1, int p2, unsigned char p3, unsigned char p4)
{
    Command *cmd = GetCurrentCommand();
    if (cmd != 0 && (cmd->isStatic == 0 || (cmd->isStatic == 1 && (p2 == 1 || p4 != 0))))
    {
        CurrentActionQueue *q = currentActionQueue;
        SubAction *head = q->subActions.front();
        if (head == 0 || p3 == 1 || (p3 == 0 && head->uninterruptible == 0))
        {
            currentActionQueue->ReleaseSubActions();
            typedef void (Commands::*CommandsEnd4Fn)(CCObject *, Command *, int, int);
            (((Commands *)g_clientExoApp->aiMaster)->*reinterpret_cast<CommandsEnd4Fn>(&Commands::End))(this, cmd, p1,
                                                                                                        p2);
        }
    }
}

// From src/Game/0x0073C7D0_CCObject_StartNextCommand.cpp
// FUNCTION: 0x0073C7D0
void CCObject::StartNextCommand()
{
    if (!commandQueue.empty())
    {
        Command *cmd = commandQueue.PopFront();
        if (cmd != 0)
        {
            Commands *m = (Commands *)g_clientExoApp->aiMaster;
            if (m != 0)
            {
                m->Start(this, cmd);
            }
        }
    }
}

// From src/Game/0x0073C930_CCObject_ForScript_ClearAllCommands.cpp
// FUNCTION: 0x0073C930
void CCObject::ForScript_ClearAllCommands(bool a, bool b)
{
    CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
    CommandCursor it;
    Command *item = *commandQueue.GetFirst(&it);
    while (it.second == 1)
    {
        Command *cur = item;
        Command *next = *commandQueue.GetNext_0xC(&it);
        if (cur != 0 && cur->isStatic == 0)
        {
            commandQueue.ListRemoveValue(&item);
            h->pool.Release(&item);
        }
        item = next;
    }
    ClearCurrentCommand(ScriptConst::COMMAND_FAILED_COMMAND_CLEARED, 0, a, b);
}

// From src/Game/0x0073C9E0_CCObject_ForScript_RemoveCommand.cpp
// FUNCTION: 0x0073C9E0
void CCObject::ForScript_RemoveCommand(short commandId)
{
    CommandCursor it;
    Command *cur = GetCurrentCommand();
    if (cur != 0 && cur->sequence == (unsigned short)commandId)
    {
        ClearCurrentCommand(ScriptConst::COMMAND_FAILED_COMMAND_CLEARED, 0, 1, 0);
        return;
    }
    for (Command *cmd = *commandQueue.GetFirst(&it); cmd != 0; cmd = *commandQueue.GetNext_0xC(&it))
    {
        if (cmd->sequence == (unsigned short)commandId)
        {
            int outIt[3];
            commandQueue.erase(outIt, &it);
            g_clientExoApp->aiMaster->commandHandler->pool.Release(&cmd);
            return;
        }
    }
}

// From src/Game/0x0073CA90_CCObject_ForScript_RemoveCommandByIndex.cpp
// FUNCTION: 0x0073CA90
void CCObject::ForScript_RemoveCommandByIndex(unsigned short param_1)
{
    CommandCursor it;
    Command *item = *commandQueue.GetFirst(&it);
    unsigned int idx = 0;
    if (item != 0)
    {
        do
        {
            if (idx == param_1)
            {
                int outIt[3];
                commandQueue.erase(outIt, &it);
                g_clientExoApp->aiMaster->commandHandler->pool.Release(&item);
                return;
            }
            item = *commandQueue.GetNext_0xC(&it);
            ++idx;
        } while (item != 0);
    }
}

// From src/Game/0x0073CB20_CCObject_SetPreviousCommand.cpp
// FUNCTION: 0x0073CB20
void CCObject::SetPreviousCommand(void *command)
{
    if (previousCommand != 0)
    {
        g_clientExoApp->aiMaster->commandHandler->pool.Release(&previousCommand);
        previousCommand = (Command *)command;
        return;
    }
    previousCommand = (Command *)command;
}

// From src/Game/0x0073CB60_CCObject_RunCurrentCommand.cpp
// FUNCTION: 0x0073CB60
int CCObject::RunCurrentCommand(int a, int b, unsigned int dt)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSSubActionHandler *handler = ai->subActionHandler;
    int ret = 1;
    unsigned int elapsed = 0;
    ECBase::ECList<SubAction *>::Cursor pr;
    ECBase::ECList<SubAction *> *list = &currentActionQueue->subActions;
    SubAction **p = list->GetFirst(&pr);
    SubAction *sa = *p;
    if (pr.second != (unsigned char)ret)
        return ret;
    do
    {
        if (sa)
        {
            unsigned int delay = sa->startDelayMs;
            if ((int)delay > 0 && sa->durationMs > 0)
            {
                unsigned int t = delay;
                if ((int)delay <= (int)elapsed)
                    t = elapsed;
                elapsed = t;
                int d = delay - dt;
                sa->SetStartDelayMs(MaxInt(d, 0));
            }
            if (elapsed < dt && sa->startDelayMs == 0)
            {
                int dur = sa->durationMs;
                if (dur > 0 && sa->elapsedMs < dur)
                {
                    unsigned int el = sa->elapsedMs;
                    unsigned int end = dur - el + elapsed;
                    if (end >= dt)
                        end = dt;
                    sa->elapsedMs -= elapsed;
                    sa->elapsedMs += end;
                    elapsed = end;
                }
                currentActionQueue->running = sa;
                ret = ai->subActionHandler->Execute(this, sa);
                currentActionQueue->running = 0;
                if (currentActionQueue->clearedWhileRunning)
                {
                    ret = ScriptConst::COMMAND_FAILED_COMMAND_CLEARED;
                    currentActionQueue->clearedWhileRunning = 0;
                }
                else if (ret == 0)
                {
                    elapsed = dt;
                    goto next;
                }
                currentActionQueue->RemoveSubAction(sa);
                SubAction *tmp = sa;
                handler->pool.Release(&tmp);
                if (ret != 1)
                    return ret;
                list = &currentActionQueue->subActions;
                p = list->GetFirst(&pr);
                sa = *p;
                continue;
            }
        }
    next:
        p = currentActionQueue->subActions.GetNext_0xC(&pr);
        sa = *p;
    } while (pr.second == 1);
    return ret;
}

// From src/Game/0x0073CF20_CCObject_LinkSubAction.cpp
// FUNCTION: 0x0073CF20
void CCObject::LinkSubAction(SubAction *subAction, int front)
{
    if (front != 0)
    {
        currentActionQueue->subActions.push_front(subAction);
        return;
    }
    currentActionQueue->subActions.push_back(subAction);
}

// From src/Game/0x0073D000_CCObject_QueueNewCommand.cpp
// FUNCTION: 0x0073D000
int CCObject::QueueNewCommand(int type, int a2, int a3, int a4, int a5, int a6, unsigned char a7)
{
    Command *cmd = g_clientExoApp->aiMaster->commandHandler->NewCommand();
    cmd->SetType(type);
    cmd->data = reinterpret_cast<CDataArrays *>(a2);
    cmd->isStatic = a4;
    cmd->signalComplete = a7;
    cmd->playerIssued = a5;
    AddCommand(cmd, a3, a6);
    return 1;
}

// From src/Game/0x0073D060_CCObject_QueuePlayerCommand.cpp
// FUNCTION: 0x0073D060
void CCObject::QueuePlayerCommand(int a, int b, int c)
{
    QueueNewCommand(a, b, c, 0, 1, -1, 1);
}

// From src/Game/0x0073D080_CCObject_QueueJumpToLocation.cpp
// FUNCTION: 0x0073D080
int CCObject::QueueJumpToLocation(void *position, int area, int flag, int a4, int a5)
{
    CDataArrays *p = new CDataArrays();
    p->SetVector(0, (Math::Vector4f *)position);
    p->SetVector(1, &orientation);
    p->SetFlag(0, flag);
    p->SetObject(0, area);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_JUMP_TO_LOCATION, (int)p, a4, a5, 0, -1, 1);
    return 1;
}

// From src/Game/0x0073D150_CCObject_QueuePlayAnimation.cpp
// FUNCTION: 0x0073D150
int CCObject::QueuePlayAnimation(void *block, int a2, int a3, int a4)
{
    CDataArrays *p = new CDataArrays();
    CommandParameterBlock *params = (CommandParameterBlock *)block;
    p->SetInteger(0, params->animationId);
    p->SetInteger(7, params->playFlag);
    p->SetInteger(1, params->animationType);
    p->SetFloat(3, params->speed);
    p->SetString(0, &params->name);
    QueueNewCommand(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION, (int)p, a2, a3, 0, a4, 1);
    return 1;
}

// From src/Game/0x0073D320_CCObject_StepCommands.cpp
// FUNCTION: 0x0073D320
void CCObject::StepCommands(int p1, int p2)
{
    if (!active)
        return;
    if (currentActionQueue->subActions.empty())
    {
        if (GetCurrentCommandType() != ScriptConst::COMMAND_TYPE_INVALID)
            ClearCurrentCommand(ScriptConst::COMMAND_SUCCESSFUL, 1, 1, 0);
        if (commandQueue.empty())
            return;
        StartNextCommand();
    }
    int dt = objectTimer->deltaMilliseconds;
    int r = RunCurrentCommand(p1, p2, dt);
    if (r != 1 && r != 0)
    {
        WideStringStream ss;
        int t = GetCurrentCommandType();
        ss << "Action Failed, Clearing Current Command: " << (unsigned long)t;
        DebugTraceByTag(0x20, tagText, ss.str());
        ClearCurrentCommand(r, 1, 1, 0);
    }
}

// From src/Game/0x0073D4D0_CCObject_AddSubAction.cpp
// FUNCTION: 0x0073D4D0
void CCObject::AddSubAction(int a, CDataArrays *b, int front, unsigned char c, int d)
{
    CSSubActionHandler *h = g_clientExoApp->aiMaster->subActionHandler;
    SubAction *subAction = static_cast<SubActionPool *>(&h->pool)->New();
    subAction->type = a;
    subAction->data = b;
    subAction->uninterruptible = c;
    subAction->durationMs = d;
    LinkSubAction(subAction, front);
}

// From src/Game/0x0074D030_CCPlaceable_EventHandler.cpp
// FUNCTION: 0x0074D030
void CCPlaceable::EventHandler(int type, int a, void *data, int b, int c)
{
    if (type == 0x19)
    {
        CCItem *item = g_clientExoApp->GetItemById(a);
        if (item != 0)
        {
            MoveItemIn(item);
            return;
        }
    }
    else
    {
        CCObject::EventHandler(type, a, data, b, c);
    }
}

// From src/Game/0x0074D600_CCPlaceable_SaveToStruct.cpp
// FUNCTION: 0x0074D600
void CCPlaceable::SaveToStruct(void *saveStruct)
{
    Gff4::BlockRef *blk = (Gff4::BlockRef *)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    saveStruct = (void *)GetMaxHealth();
    blk->SetInt32(Gff4::FieldId::SavegameObjectMaxHealth, &saveStruct);
    saveStruct = (void *)GetHealth();
    blk->SetInt32(Gff4::FieldId::SavegameObjectHealth, &saveStruct);
    saveStruct = (void *)(unsigned int)state;
    blk->SetUInt16(Gff4::FieldId::SavegameAreaPlaceableState, (unsigned short *)&saveStruct);
    *(unsigned char *)&saveStruct = interactive;
    blk->SetUInt8(Gff4::FieldId::SavegameAreaPlaceableUseable, &saveStruct);
    *(unsigned char *)&saveStruct = isBodyBag != 0;
    blk->SetUInt8(Gff4::FieldId::SavegameIsBodybag, &saveStruct);
    saveStruct = (void *)lootableObjectId;
    blk->SetUInt32(Gff4::FieldId::SavegameLootableObjectID, &saveStruct);
    if (blk->HasField(Gff4::FieldId::SavegameObjectRank))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectRank, &treasureRank);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectPickLock))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectPickLock, &pickLock);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectTreasureGroup))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectTreasureGroup, &treasureCategory);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType))
    {
        blk->SetUInt16(Gff4::FieldId::SavegameObjectLootableCreatureAppearanceType, &bodyBagAppearanceType);
    }
    if (blk->HasField(Gff4::FieldId::SavegameIsPlotGiver))
    {
        *(unsigned char *)&saveStruct = isPlotGiver;
        blk->SetUInt8(Gff4::FieldId::SavegameIsPlotGiver, &saveStruct);
    }
    inventory.Get()->SaveItemList(blk, Gff4::FieldId::SavegameItems);
    blk->SetInt32(Gff4::FieldId::SavegameTeamID, &teamId);
    if (blk->HasField(Gff4::FieldId::SavegameObjectInteractionRadius))
    {
        blk->SetFloat(Gff4::FieldId::SavegameObjectInteractionRadius, &interactionRadius);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectTrapDetected))
    {
        *(unsigned char *)&saveStruct = trapDetected;
        blk->SetUInt8(Gff4::FieldId::SavegameObjectTrapDetected, &saveStruct);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectDCDetectCheck))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectDCDetectCheck, &trapDetection);
    }
    if (blk->HasField(Gff4::FieldId::SavegameObjectDCDisarmCheck))
    {
        blk->SetInt32(Gff4::FieldId::SavegameObjectDCDisarmCheck, &trapDisarm);
    }
}

void CCObject::SetPlotGiver(bool)
{
}

// From src/Game/0x0074F200_CCPlaceable_SetActive.cpp
// FUNCTION: 0x0074F200
void CCPlaceable::SetActive(unsigned char active)
{
    CCObject::SetActive(active);
    if (active)
    {
        ApplyWalkPatch(state, false);
        return;
    }
    ApplyWalkPatch(state, true);
}

// From src/Game/0x0074FBD0_CCPlaceable_ForScript_SetTrapDetected.cpp
// FUNCTION: 0x0074FBD0
void CCPlaceable::ForScript_SetTrapDetected(int value, bool flag)
{
    if (flag || trapDetected != value)
    {
        trapDetected = value;
        CCObject::UpdateGlow();
        if (value != 0)
        {
            StampTrapPatch();
            return;
        }
        UnstampTrapPatch();
    }
}

// From src/Game/0x00750A60_CCPlaceable_RemoveFromArea.cpp
// FUNCTION: 0x00750A60
void CCPlaceable::RemoveFromArea()
{
    CCArea *area = Area();
    if (area != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (area->trapIds.VectorContains(id) == true)
        {
            id = CGameObject_data.Get();
            area->trapIds.RemoveValue(id);
        }
        ApplyWalkPatch(state, 1);
        area->RemoveFromStaticObjectList(CGameObject_data.Get());
    }
    CCObject::RemoveFromArea();
}

// FUNCTION: 0x0079AF30
CCObject *CCObject::AsObject()
{
    return this;
}

// FUNCTION: 0x00639D40
void *CCObject::AsEffectsHolder()
{
    return static_cast<SEffectsHolder *>(this);
}

// From src/Game/0x007A1B00_CCObject_AddMoveToLocationSubAction.cpp
// FUNCTION: 0x007A1B00
int __stdcall CCObject::AddMoveToLocationSubAction(void *object, void *position, unsigned char flag, float value, int a,
                                                   int b)
{
    if (object != 0)
    {
        CDataArrays *p = new CDataArrays();
        (p->*reinterpret_cast<void (CDataArrays::*)(int, unsigned char)>(&CDataArrays::SetFlag))(1, flag);
        p->SetFloat(0, value);
        p->SetVector(0, (Math::Vector4f *)position);
        ((CCObject *)object)->AddSubAction(0xe, p, b, 0, 0);
        return 1;
    }
    return 0;
}

// From src/Game/0x007A1BD0_CCObject_AddApproachRangedSubAction.cpp
// FUNCTION: 0x007A1BD0
int __stdcall CCObject::AddApproachRangedSubAction(void *owner, unsigned int targetId, int flag1, float f0, float f1,
                                                   int unused, int front)
{
    CCObject *self = static_cast<CGameObject *>(owner)->GetCreature();
    if (self != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetFlag(1, flag1);
        arr->SetFloat(0, f0);
        arr->SetFloat(1, f1);
        arr->SetObject(0, targetId);
        self->AddSubAction(0xf, arr, front, 0, 0);
        return 1;
    }
    return 0;
}

// From src/Game/0x007A1CC0_CCObject_AddWaitSubAction.cpp
// FUNCTION: 0x007A1CC0
int __stdcall CCObject::AddWaitSubAction(void *owner, int delayMs, int front)
{
    if (owner != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetInteger(0, delayMs);
        ((CCObject *)owner)->AddSubAction(0x24, arr, front, 0, 0);
        return 1;
    }
    return 0;
}

// From src/Game/0x007A1D70_CCObject_AddSubAction41.cpp
// FUNCTION: 0x007A1D70
int __stdcall CCObject::AddSubAction41(CCObject *owner, unsigned int targetId, float distance, int value, int front)
{
    if (owner != 0)
    {
        CDataArrays *p = new CDataArrays();
        p->SetObject(0, targetId);
        p->SetFloat(0, distance);
        p->SetInteger(0, value);
        owner->AddSubAction(0x29, p, front, 0, 0);
        return 1;
    }
    return 0;
}

// The animation subaction builder inlines the placement constructor.
__forceinline AnimationPlacement::AnimationPlacement() : pos(0.0f, 0.0f, 0.0f)
{
    targetYaw = 0.0f;
    hasTargetYaw = false;
    rootMotionDurationFraction = 1.0f;
    hasTargetPosition = false;
    unk28 = false;
}

// FUNCTION: 0x007A5FC0
int CCObject::AddPlayAnimationSubAction(CCObject *self, int animationId, int front, int flag3, int flag5, int value,
                                        int *clipRequest)
{
    if (animationId != 0)
    {
        CDataArrays *arr = new CDataArrays();
        if (clipRequest != 0)
        {
            __declspec(align(16)) AnimationPlacement blk;
            CSSubActionHandler::ComputeClipPlacement(self, clipRequest, &blk);
            arr->SetFloat(1, blk.rootMotionDurationFraction);
            arr->SetFlag(2, blk.hasTargetYaw);
            arr->SetFloat(2, blk.targetYaw);
            arr->SetFlag(1, blk.hasTargetPosition);
            arr->SetVector(1, reinterpret_cast<Math::Vector4f *>(&blk.pos));
            arr->SetObject(0, *clipRequest);
        }
        arr->SetFlag(3, flag3);
        arr->SetFlag(5, flag5);
        if (value >= 0)
        {
            arr->SetFlag(5, 1);
            arr->SetInteger(6, value);
        }
        arr->SetInteger(0, animationId);
        self->AddSubAction(0x25, arr, front, 0, 0);
        return 1;
    }
    return 0;
}

// From src/Game/0x007E4A30_CCAreaOfEffectObject_RaiseEnterOrExitEvent.cpp
// FUNCTION: 0x007E4A30
void CCAreaOfEffectObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject,
                                                 unsigned char runNow)
{
    a = this->creatorId;
    otherObject = (void *)this->abilityId;
    CCObject::RaiseEnterOrExitEvent(enter, a, b, otherObject, runNow);
}

// From src/Game/0x007E4C70_CCAreaOfEffectObject_SaveToStruct.cpp
// FUNCTION: 0x007E4C70
void CCAreaOfEffectObject::SaveToStruct(void *saveStruct)
{
    Gff4::BlockRef *this_00 = (Gff4::BlockRef *)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    this_00->SetInt32(Gff4::FieldId::SavegameAOEID, &this->areaEffectId);
    *(unsigned char *)&saveStruct = this->shape;
    this_00->SetUInt8(Gff4::FieldId::SavegameAOEShape, &saveStruct);
    this_00->SetFloat(Gff4::FieldId::SavegameAOERadius, &this->radius);
    this_00->SetFloat(Gff4::FieldId::SavegameAOEWidth, &this->width);
    this_00->SetFloat(Gff4::FieldId::SavegameAOELength, &this->length);
    saveStruct = (void *)this->creatorId;
    this_00->SetInt32(Gff4::FieldId::SavegameAOECreator, &saveStruct);
    saveStruct = (void *)this->durationMs;
    this_00->SetUInt32(Gff4::FieldId::SavegameAOEDuration, &saveStruct);
    this_00->SetUInt8(Gff4::FieldId::SavegameAOEDurationType, &this->durationType);
    *(unsigned char *)&saveStruct = (unsigned char)this->placeAtOwnerPending;
    this_00->SetUInt8(Gff4::FieldId::SavegameAOELinked, &saveStruct);
    this_00->SetInt32(Gff4::FieldId::SavegameAOEAbilityID, &this->abilityId);
    this_00->SetInt32(Gff4::FieldId::SavegameAOEFlags, &this->flags);
    if (this_00->HasField(Gff4::FieldId::SavegameAOEStationary))
    {
        *(unsigned char *)&saveStruct = (unsigned char)this->stationary;
        this_00->SetUInt8(Gff4::FieldId::SavegameAOEStationary, &saveStruct);
    }
}

// From src/Game/0x006984F0_CCObject_GetProjectileQueue.cpp
namespace
{
// the queue is built through an inline default constructor that passes the
// fallback 0 (the new result stays in its own register across the call)
struct ProjectileQueue : Core::ListQueue<unsigned int>
{
    ProjectileQueue() : Core::ListQueue<unsigned int>(0)
    {
    }
};
} // namespace

// FUNCTION: 0x006984F0
Core::ListQueue<unsigned int> *CCObject::GetProjectileQueue()
{
    if (!projectileQueue)
    {
        projectileQueue = new ProjectileQueue;
    }
    return projectileQueue;
}

static __forceinline void ReadEventListener(ECBase::ECDynArray<EventListenerEntry *> &listeners, EventListener *reader,
                                            EventListenerEntry *const &entry, CResGFF *gff, unsigned *item)
{
    reader->ReadFromGff3(gff, item);
    listeners.push_back(entry);
}

// FUNCTION: 0x0069AAD0
int CCObject::ReadFields(CResGFF *gff, unsigned *handle, unsigned flags)
{
    int success;
    int result;
    __declspec(align(16)) Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    float x = position.x;
    pos.x = gff->ReadFieldFLOAT(handle, "XPosition", &success, x);
    result = success & 1;
    float y = position.y;
    pos.y = gff->ReadFieldFLOAT(handle, "YPosition", &success, y);
    result &= success;
    float z = position.z;
    pos.z = gff->ReadFieldFLOAT(handle, "ZPosition", &success, z);
    result &= success;
    SetPosition(&pos, false);
    placementRotation.x = gff->ReadFieldFLOAT(handle, "XOrientation", &success, 0.0f);
    result &= success;
    placementRotation.y = gff->ReadFieldFLOAT(handle, "YOrientation", &success, 0.0f);
    result &= success;
    placementRotation.z = gff->ReadFieldFLOAT(handle, "ZOrientation", &success, 0.0f);
    result &= success;
    placementRotation.w = gff->ReadFieldFLOAT(handle, "WOrientation", &success, 1.0f);
    result &= success;
    {
        __declspec(align(16)) Math::Vector4f axis;
        SetOrientation(
            reinterpret_cast<const __m128 *>(placementRotation.GetYAxis(reinterpret_cast<Vector3 *>(&axis))));
    }
    ForScript_SetLocName(gff->ReadFieldCExoLocString(handle, "LocName", &success, *nameAttribute.GetValueAddress()));
    result &= success;
    ECBase::ECString tag = gff->ReadFieldCExoString(handle, "Tag", &success, tagText);
    if (tag.size())
        tagText = tag;
    int activeValue = gff->ReadFieldINT(handle, "Active", &success, 0);
    if (success)
        active = activeValue != 0;
    ResRef temp = gff->ReadFieldCResRef(handle, "TemplateResRef", &success, CResRef(""));
    if (success)
        temp.ToString(&wsA);
    ResRef event = gff->ReadFieldCResRef(handle, "EventScript", &success, CResRef(""));
    if (success && reinterpret_cast<CResRef &>(event).GetLength())
    {
        ECBase::ECString s;
        event.ToString(&s);
        eventScriptName = s;
        eventScriptSet = 0;
    }
    destroyable = gff->ReadFieldBYTE(handle, "IsDestroyable", &success, destroyable) != 0;
    plot = gff->ReadFieldBYTE(handle, "Plot", &success, plot) != 0;
    immortal = gff->ReadFieldBYTE(handle, "Immortal", &success, (unsigned char)immortal);
    unsigned eventScripts, item;
    // GetList fills this opaque 20-byte GFF3 list handle.
    struct
    {
        char bytes[20];
    } list;
    gff->GetStruct(reinterpret_cast<int *>(&eventScripts), handle, "EventScripts");
    gff->GetList(&list, &eventScripts, "EnabledEvents");
    int i = 0;
    while (i < static_cast<int>(gff->GetListCount(&list)))
    {
        gff->GetListElement(&item, &list, i);
        int id = gff->ReadFieldINT(&item, "EventId", &success, 0);
        std::set<int>::iterator it = disabledEvents.end();
        --it;
        disabledEvents.insert(it, id);
        ++i;
    }
    gff->GetList(&list, &eventScripts, "EventListeners");
    for (i = 0; i < static_cast<int>(gff->GetListCount(&list)); ++i)
    {
        gff->GetListElement(&item, &list, i);
        EventListener *listener = new EventListener;
        ReadEventListener(eventListeners, listener, reinterpret_cast<EventListenerEntry *>(listener), gff, &item);
    }
    lastHostileActor = gff->ReadFieldDWORD(handle, "LastHostileActor", &success, lastHostileActor);
    reactionOverrideSet = gff->ReadFieldBYTE(handle, "GroupOverridden", &success, (unsigned char)reactionOverrideSet);
    reactionOverrideValue =
        gff->ReadFieldBYTE(handle, "GroupForceHsti", &success, (unsigned char)reactionOverrideValue);
    groupId = gff->ReadFieldDWORD(handle, "GroupId", &success, groupId);
    teamId = gff->ReadFieldINT(handle, "TeamId", &success, teamId);
    originalTeamId = teamId;
    _ReadWriteBarrier();
    int level = aiLevel;
    level = gff->ReadFieldINT(handle, "AILevel", &success, level);
    if (success)
    {
        SetAILevel(level);
        aiLevelLock = 1;
    }
    interactionRadius = gff->ReadFieldFLOAT(handle, "InteractRadius", &success, interactionRadius);
    int effect[3] = {0, 0, 0};
    static_cast<SEffectsHolder *>(this)->ReadFromSave(gff, handle, effect);
    scriptVariables.ReadFromGff3(gff, reinterpret_cast<unsigned int>(handle), 1, (flags & 1) != 1);
    reinterpret_cast<CResRef &>(resRef).CopyLowered(reinterpret_cast<const CResRef &>(
        gff->ReadFieldCResRef(handle, "Conversation", &success, reinterpret_cast<const CResRef &>(resRef))));
    return result;
}

// FUNCTION: 0x00560070
int CCObject::IsImmortal()
{
    return immortal;
}

// Slots of CCObject's tables whose bodies the exe shares with other classes' trivial functions.
EffectList *CCObject::vf04()
{
    return effectList;
}

EffectList *CCObject::GetEffectList()
{
    return effectList;
}

unsigned int CCObject::Get()
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification> *)((char *)this + 4))
        ->Get();
}

bool CCObject::IsRoomInView()
{
    return true;
}

bool CCObject::IsPickable()
{
    return *reinterpret_cast<const bool *>(&interactive);
}

bool CCObject::IsUsableNow()
{
    return *reinterpret_cast<const bool *>(&interactive);
}

bool CCObject::ShouldShowInteractiveEffect()
{
    return false;
}

SubActionProgress *CCObject::GetOrCreateSubActionProgress()
{
    return 0;
}

float CCObject::PersonalSpace()
{
    return 0.0f;
}

int CCObject::ContainsPoint(const float *)
{
    return 0;
}

bool CCObject::InMeleeReach(CCCreature *, Math::Vector4f *)
{
    return true;
}

short CCObject::GetAction(unsigned int)
{
    return 0;
}

void CCObject::AIUpdate(float)
{
}

void CCObject::ConsumeAmmunition()
{
}

void CCObject::MoveTo(float, Math::Vector4f *, RootMotion *)
{
}

void CCObject::OnAnimEventProjectileLoad()
{
}

void CCObject::OnCommandStarted(int)
{
}

void CCObject::PlayImpactSound(int, int)
{
}

void CCObject::SetCurrentHealth(int, int)
{
}

void CCObject::SetGlow(int)
{
}

void CCObject::SetMaxHealth(int)
{
}

void CCObject::UpdateAILevel()
{
}

void CCObject::UpdateInteractionMarker(bool, bool)
{
}

void CCObject::vf90(int)
{
}

void CCObject::vfBC(int)
{
}

void CCObject::vfC0()
{
}

// ICF-folded with CCItem::ReleaseAnimation (0x00752B80)
void CCObject::ReleaseAnimation()
{
    AnimBase *anim = (AnimBase *)GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
    }
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
__declspec(noinline) void CCObject::OnCommandCleared()
{
}
