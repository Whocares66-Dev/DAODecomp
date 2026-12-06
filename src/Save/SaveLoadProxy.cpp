// The original translation unit of the object 0x006C9E40..0x006D2790 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define LOCSTRING_ASSIGN
#include "PCH/GamePCH.h"
#include "LookAt.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector3.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CProjectile.h"
#include "Graphics/IAnimatableNode.h"
#include "GraphicsStructures/Object.h"
#include "LookAt/AimInfo.h"
#include "Math/Vector4f.h"
#include <math.h>
#include "LookAt/PartConfig.h"
#include "CRules.h"
#include "PartLookAtController.h"

extern CRules *g_rules;

float g_lookDistanceLimitsSquared[4];

namespace Animation
{
void __cdecl InitializeLookAtThresholds(void);

}

static __forceinline void SetPartTurnSpeedMultiplier(PartLookAtController &part, float multiplier)
{
    const LookAt::PartConfig *settings = static_cast<const LookAt::PartConfig *>(part.settings);
    part.speedMultiplier = multiplier;
    part.minSpeed = settings->minSpeed * multiplier;
    part.maxSpeed = settings->maxSpeed * multiplier;
    part.speed = -1.0f;
}

static __forceinline float ClampLookAtAngle(float value, float maximum, float minimum)
{
    return (value > minimum ? value : minimum) < maximum ? (value > minimum ? value : minimum) : maximum;
}

static __forceinline SEffectsHolder *GetEffectsHolder(CCCreature *creature)
{
    __assume(creature != 0);
    return creature;
}

#include "SaveLoadProxy.h"
#include "SaveKeyFrameMessage.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECList.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/InternalStorage.h"
#include "SetSaveLoadModeMessage.h"
#include "MessageRegistry.h"
#include "GameModeController.h"
#include "GameMode.h"
#include "CClientOptions.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "CCParty.h"
#include "SaveGame.h"
#include "SaveFileInfo.h"
#include "HeroInfo.h"
#include "DateTimeLocalization.h"
#include "C2DASource.h"
#include "GdaStore.h"
#include "DefaultSet.h"
#include "LocString.h"
#include "GUI/GUIManager.h"
#include "GUI/GUICharGen.h"
#include "IGUISystem.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "LoadExternalSaveMessage.h"
#include "RefreshHeroesMessage.h"
#include "RefreshHeroesForImportMessage.h"
#include "DeleteHeroMessage.h"
#include "ResumeGameMessage.h"
#include "DeleteSaveGameMessage.h"
#include "SelectHeroMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/FileAccess.h"
#include <string.h>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "ECBase/ECDynArrayOps.h"

Messages::ClassInfo SaveLoadProxy::s_classInfo = {-1, 0};

Messages::ClassInfo RefreshHeroesMessage::s_classInfo = {-1, 0};

unsigned int RefreshHeroesMessage::GetType::s_guard;

Messages::ClassInfo RefreshHeroesForImportMessage::s_classInfo = {-1, 0};

unsigned int RefreshHeroesForImportMessage::GetType::s_guard;

Messages::ClassInfo SelectHeroMessage::s_classInfo = {-1, 0};

unsigned int SelectHeroMessage::GetType::s_guard;

namespace
{
enum SaveKind
{
    ManualSave = 0,
    AutoSave = 1,
    QuickSave = 2,
    PostCampaignSave = 3,
};

} // namespace

inline Messages::Private::MessageHandler::MessageHandler()
{
}

#undef GetClassInfo
#undef RegisterClass

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern CClientOptions *g_ClientOptions;

extern ECBase::ECString g_emptyString;

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(
    Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(
    Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);

bool __cdecl DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

} // namespace ECFileAccess

__forceinline const wchar_t *WideText(const ECBase::ECString &text)
{
    return text.c_str();
}

// SaveEntry vectors call the VC8 cleanup routine out of line.
template __declspec(noinline) std::vector<SaveLoadProxy::SaveEntry>::~vector();

template <> __forceinline ECBase::ECDynArray<SaveLoadProxy::SaveEntry>::~ECDynArray()
{
}

// 0x006CB5D0 (86 bytes): copies SaveEntry fields without the alignment padding at +0x24/+0x4C,
// keeping the random-access _Copy_opt wrapper (0x006CB980, 88 bytes) from inlining it.
template <>
inline __declspec(noinline) SaveLoadProxy::SaveEntry
    *__cdecl std::_Copy_opt<SaveLoadProxy::SaveEntry *, SaveLoadProxy::SaveEntry *, std::forward_iterator_tag>(
        SaveLoadProxy::SaveEntry *_First, SaveLoadProxy::SaveEntry *_Last, SaveLoadProxy::SaveEntry *_Dest,
        std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
    {
        _Dest->first = _First->first;
        _Dest->slot = _First->slot;
        _Dest->kind = _First->kind;
        _Dest->timestamp = _First->timestamp;
        _Dest->second = _First->second;
    }
    return _Dest;
}

// From src/Animation/0x006C9E40_LookAt_AimInfo_AimInfo.cpp
// FUNCTION: 0x006C9E40
inline LookAt::AimInfo::~AimInfo()
{
    if (buffer != 0)
    {
        ::operator delete(buffer);
        buffer = 0;
    }
}

// From src/Animation/0x006C9E60_LookAt_Disable.cpp
// FUNCTION: 0x006C9E60
void LookAt::Disable()
{
    if (state != 0)
    {
        state = 2;
        dirty = 1;
    }
}

// FUNCTION: 0x006C9E80
void __cdecl Animation::InitializeLookAtThresholds(void)
{
    g_lookDistanceLimitsSquared[0] = 65505.0f;
    g_lookDistanceLimitsSquared[1] = 65505.0f;
    g_lookDistanceLimitsSquared[2] = 65505.0f;
    g_lookDistanceLimitsSquared[3] = 65505.0f;
    float a = CRules::GetGlobalFloat(9, 0x3fc13de1, 0.0f);
    g_lookDistanceLimitsSquared[2] = a * a;
    float b = CRules::GetGlobalFloat(10, 0x3fc13de1, 0.0f);
    g_lookDistanceLimitsSquared[3] = b * b;
}

// From src/Animation/0x006C9EF0_LookAt_StartPartClips.cpp
// FUNCTION: 0x006C9EF0
void LookAt::StartPartClips()
{
    eyesController.StartClips();
    headController.StartClips();
    bodyController.StartClips();
}

// FUNCTION: 0x006C9F10
void LookAt::SetTurnSpeedMultiplier(float multiplier)
{
    SetPartTurnSpeedMultiplier(eyesController, multiplier);
    SetPartTurnSpeedMultiplier(headController, multiplier);
    SetPartTurnSpeedMultiplier(bodyController, multiplier);
}

// From src/Animation/0x006C9F80_LookAt_InitState.cpp
// FUNCTION: 0x006C9F80
void LookAt::InitState()
{
    unsigned char one = 1;
    followEyes = one;
    followHead = one;
    followBody = 0;
    shotFollowEyes = one;
    shotFollowHead = one;
    shotFollowBody = 0;
    shotLoaded = 0;
    state = 0;
    hasTarget = 0;
    keepEyeOffsetRotation = 0;
    glanceCountdownMs = 0;
    enabled = one;
    dirty = one;
    targetSlots[0] = -1;
    targetSlots[1] = -1;
    targetSlots[2] = -1;
    targetSlots[3] = -1;
}

// FUNCTION: 0x006C9FE0
void LookAt::SetNeutralOffset(float yaw, float pitch)
{
    neutralOffset = Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f);
    dirty = 1;
}

// From src/Animation/0x006CA040_LookAt_SetEyePlacement.cpp
// FUNCTION: 0x006CA040
void LookAt::SetEyePlacement(void *eyePosition, void *rotation, void *offset)
{
    if (eyePosition != 0)
    {
        *(__m128 *)&this->eyePosition = *(__m128 *)eyePosition;
    }
    if (rotation != 0)
    {
        eyeRotation.x = ((float *)rotation)[0];
        eyeRotation.y = ((float *)rotation)[1];
        eyeRotation.z = ((float *)rotation)[2];
        eyeRotation.w = ((float *)rotation)[3];
    }
    if (offset != 0)
    {
        eyeOffsetRotation.x = ((float *)offset)[0];
        eyeOffsetRotation.y = ((float *)offset)[1];
        eyeOffsetRotation.z = ((float *)offset)[2];
        eyeOffsetRotation.w = ((float *)offset)[3];
    }
    Quaternion product;
    Quaternion *p = Quaternion::Multiply(&product, eyeRotation, eyeOffsetRotation);
    float *src = (float *)p;
    float *dst = (float *)&eyeOrientation;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dirty = 1;
}

// FUNCTION: 0x006CA100
void LookAt::SetTargetPosition(unsigned char hasTarget, void *position)
{
    this->hasTarget = hasTarget;
    if (position != 0)
    {
        targetPosition.v = static_cast<const Math::Vector4f *>(position)->v;
    }
    dirty = 1;
}

// From src/Animation/0x006CA130_LookAt_ClearEyeOffsetRotation.cpp
// FUNCTION: 0x006CA130
void LookAt::ClearEyeOffsetRotation()
{
    SetEyePlacement(0, 0, (void *)Math::VectorUA4f::UnitW());
}

// FUNCTION: 0x006CA150
void LookAt::ApplyPart(PartLookAtController *p, unsigned char flag, float dt, float *q, bool force)
{
    // Pass the four rotation components together in the x86 argument slots.
    typedef void (PartLookAtController::*UpdatePart)(float, Quaternion, bool);
    const UpdatePart update = reinterpret_cast<UpdatePart>(&PartLookAtController::Update);
    if (flag != 0)
    {
        (p->*update)(dt, *(Quaternion *)q, force);
        Quaternion c;
        Quaternion product;
        *(Quaternion *)q = *Quaternion::Multiply(&product, *(Quaternion *)q, *p->rotation.Conjugate(&c));
    }
    else
    {
        float a = p->rotation.w;
        if (!((float)fabs(a) < 0.9999))
        {
            return;
        }
        (p->*update)(dt, *(const Quaternion *)Math::VectorUA4f::UnitW(), force);
        Quaternion c;
        Quaternion product;
        *(Quaternion *)q = *Quaternion::Multiply(&product, *(Quaternion *)q, *p->rotation.Conjugate(&c));
    }
}

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

// FUNCTION: 0x006CA250
void LookAt::RecomputeTargetRotation()
{
    if (state == 1)
    {
        if (hasTarget != 0)
        {
            struct RotationInputs
            {
                __declspec(align(16)) Quaternion rotation;
                __declspec(align(16)) Vector3 direction;
            } inputs;
            Quaternion &rotation = inputs.rotation;
            Vector3 &dir = inputs.direction;
            _mm_store_ps(&rotation.x, _mm_sub_ps(targetPosition.v, eyePosition.v));
            Vector3::Normalized(&dir, reinterpret_cast<const Vector3 *>(&rotation));
            new (&rotation)
                Quaternion(Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f));
            {
                Quaternion product;
                Quaternion conjugate;
                targetRotation = *Quaternion::Multiply(&product, *eyeOrientation.Conjugate(&conjugate), rotation);
            }
            targetRotation.Normalize();
            float yaw2 = Quaternion::Yaw(&targetRotation);
            float pitch2 = Quaternion::Pitch(&targetRotation);
            targetRotation = Quaternion::FromYawPitchRoll(ClampLookAtAngle(yaw2, 90.0f, -90.0f),
                                                          ClampLookAtAngle(pitch2, 90.0f, -90.0f), 0.0f);
            dirty = 0;
            return;
        }
        targetRotation = neutralOffset;
        dirty = 0;
        return;
    }
    const Math::VectorUA4f *v = Math::VectorUA4f::UnitW();
    targetRotation.x = v->x;
    targetRotation.y = v->y;
    targetRotation.z = v->z;
    targetRotation.w = v->w;
    dirty = 0;
}

// FUNCTION: 0x006CA450
bool LookAt::GetModelEyePlacement(LookAt *cfg, void *model, Quaternion *outPos, Quaternion *outRot, Quaternion *outUp,
                                  AimInfo *aimInfo)
{
    if (aimInfo != 0)
    {
        const Math::Vector4f *position = static_cast<const Math::Vector4f *>(aimInfo->buffer);
        if (position != 0)
        {
            *reinterpret_cast<__m128 *>(outPos) = position->v;
            return true;
        }
    }

    GraphicsStructures::Object *object =
        static_cast<GraphicsStructures::Object *>(static_cast<Graphics::IBaseObject *>(model));
    if (object == 0)
    {
        return false;
    }

    Graphics::IAnimatableNode *hook = 0;
    bool eyeHook = false;
    if (aimInfo != 0)
    {
        hook = static_cast<Graphics::IAnimatableNode *>(
            static_cast<Graphics::IBaseObject *>(object)->FindCrustHookNode(aimInfo->targetHook));
    }
    if (hook == 0)
    {
        Graphics::IBaseObject *baseObject = object;
        hook = static_cast<Graphics::IAnimatableNode *>(baseObject->FindCrustHookNode(5));
        if (hook != 0)
        {
            eyeHook = true;
        }
        else
        {
            hook = static_cast<Graphics::IAnimatableNode *>(baseObject->FindCrustHookNode(6));
            if (hook == 0)
            {
                hook = static_cast<Graphics::IAnimatableNode *>(baseObject->FindCrustHookNode(1));
            }
        }
    }
    if (hook == 0)
    {
        return false;
    }

    Quaternion orientation = static_cast<Graphics::IRenderable *>(object)->GetOrientation();
    if (outRot != 0)
    {
        *outRot = orientation;
    }
    if (outPos != 0)
    {
        Quaternion position(0.0f, 0.0f, 0.0f, 1.0f);
        hook->GetWorldTranslation(&position.x);
        outPos->x = position.x;
        outPos->y = position.y;
        outPos->z = position.z;
    }
    if (outUp != 0)
    {
        if (eyeHook && cfg != 0)
        {
            const unsigned char *follow = cfg->shotLoaded ? &cfg->shotFollowEyes : &cfg->followEyes;
            if (follow[2] == 0 || !cfg->bodyController.hasClips)
            {
                Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
                hook->GetWorldRotation(&rotation.x);
                {
                    Quaternion product;
                    rotation = *Quaternion::Multiply(&product, rotation, s_modelEyeRotation);
                }
                {
                    Quaternion conjugate;
                    Quaternion product;
                    rotation =
                        *Quaternion::Multiply(&product, rotation, *cfg->headController.rotation.Conjugate(&conjugate));
                }
                {
                    Quaternion product;
                    Quaternion conjugate;
                    const Quaternion *up = Quaternion::Multiply(&product, *orientation.Conjugate(&conjugate), rotation);
                    reinterpret_cast<Math::VectorUA4f *>(outUp)->Math::VectorUA4f::VectorUA4f(
                        *reinterpret_cast<const Math::Vector4f *>(up));
                }
                return true;
            }
        }
        const Math::VectorUA4f *unit = Math::VectorUA4f::UnitW();
        outUp->x = unit->x;
        outUp->y = unit->y;
        outUp->z = unit->z;
        outUp->w = unit->w;
    }
    return true;
}

// FUNCTION: 0x006CA690
LookAt::LookAt(CCCreature *creature)
    : owner(creature), model(0), eyesController(GetPartConfig(0), GetEffectsHolder(creature)->GetAnimation()),
      headController(GetPartConfig(1), GetEffectsHolder(creature)->GetAnimation()),
      bodyController(GetPartConfig(2), GetEffectsHolder(creature)->GetAnimation())
{
    eyePosition.x = 0.0;
    eyePosition.y = 0.0;
    eyePosition.z = 0.0;
    eyeOrientation.x = 0.0;
    eyeOrientation.y = 0.0;
    eyeOrientation.z = 0.0;
    static_cast<volatile float &>(eyeOrientation.w) = 1.0;
    static_cast<volatile float &>(eyeRotation.w) = 1.0;
    eyeRotation.x = 0.0;
    eyeRotation.y = 0.0;
    eyeRotation.z = 0.0;
    eyeOffsetRotation.x = 0.0;
    eyeOffsetRotation.y = 0.0;
    eyeOffsetRotation.z = 0.0;
    static_cast<volatile float &>(eyeOffsetRotation.w) = 1.0;
    targetPosition.x = 0.0;
    targetPosition.y = 0.0;
    targetPosition.z = 0.0;
    neutralOffset.x = 0.0;
    neutralOffset.y = 0.0;
    neutralOffset.z = 0.0;
    static_cast<volatile float &>(neutralOffset.w) = 1.0;
    static_cast<volatile float &>(targetRotation.w) = 1.0;
    targetRotation.x = 0.0;
    targetRotation.y = 0.0;
    targetRotation.z = 0.0;
    InitState();
}

// FUNCTION: 0x006CA800
LookAt::LookAt(AnimBase *model)
    : owner(0), model(model), eyesController(GetPartConfig(0), model), headController(GetPartConfig(1), model),
      bodyController(GetPartConfig(2), model)
{
    float zero = 0.0f;
    float one = 1.0f;
    eyePosition.x = zero;
    eyePosition.y = zero;
    eyePosition.z = zero;
    eyeOrientation.x = zero;
    eyeOrientation.y = zero;
    eyeOrientation.z = zero;
    ((volatile float &)eyeOrientation.w) = one;
    ((volatile float &)eyeRotation.w) = one;
    eyeRotation.x = zero;
    eyeRotation.y = zero;
    eyeRotation.z = zero;
    eyeOffsetRotation.x = zero;
    eyeOffsetRotation.y = zero;
    eyeOffsetRotation.z = zero;
    ((volatile float &)eyeOffsetRotation.w) = one;
    targetPosition.x = zero;
    targetPosition.y = zero;
    targetPosition.z = zero;
    neutralOffset.x = zero;
    neutralOffset.y = zero;
    neutralOffset.z = zero;
    ((volatile float &)neutralOffset.w) = one;
    ((volatile float &)targetRotation.w) = one;
    targetRotation.x = zero;
    targetRotation.y = zero;
    targetRotation.z = zero;
    InitState();
}

// FUNCTION: 0x006CA950
void LookAt::SetTargetSlot(int objectId, int slot)
{
    int ownerId = owner->CGameObject_data.Get();
    if (objectId == ownerId)
    {
        targetSlots[slot] = -1;
        return;
    }
    targetSlots[slot] = objectId;
}

// FUNCTION: 0x006CA990
void LookAt::Apply(float dt, bool force)
{
    static unsigned char s_enabled = 1;
    if (state != 0 && s_enabled != 0)
    {
        if (dirty != 0)
        {
            RecomputeTargetRotation();
        }
        ApplyDegreeTuning();
        unsigned char *follow = &shotFollowEyes;
        if (shotLoaded == 0)
        {
            follow = &followEyes;
        }
        Quaternion q;
        q = targetRotation;
        ApplyPart(&bodyController, follow[2], dt, (float *)&q, force);
        ApplyPart(&headController, follow[1], dt, (float *)&q, force);
        ApplyPart(&eyesController, *follow, dt, (float *)&q, force);
        // The executable tests x three times while returning to neutral.
        if (state == 2 && 0.0001 > q.x && 0.0001 > q.x && 0.0001 > q.x && q.w < 1.0001 && 0.9999 < q.w)
        {
            state = 0;
            return;
        }
    }
}

// FUNCTION: 0x006CAAD0
unsigned char LookAt::GetModelEyePlacementThiscall(void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int r = GetModelEyePlacement(this, a1, (Quaternion *)(a2), (Quaternion *)(a3), (Quaternion *)(a4),
                                 (LookAt::AimInfo *)(a5));
    return (unsigned char)r;
}

// From src/Animation/0x006CAB00_LookAt_Enable.cpp
// FUNCTION: 0x006CAB00
void LookAt::Enable()
{
    if (state != 1)
    {
        state = 1;
        dirty = 1;
        Apply(0.0f, false);
        eyesController.speed = -1.0f;
        headController.speed = -1.0f;
        bodyController.speed = -1.0f;
    }
}

// FUNCTION: 0x006CAB40
void LookAt::ResetToNeutralNoRestart()
{
    if (state != 0)
    {
        state = 2;
        dirty = 1;
    }
    Apply(9999.0f, false);
    state = 0;
    eyesController.speed = -1.0f;
    headController.speed = -1.0f;
    bodyController.speed = -1.0f;
}

// FUNCTION: 0x006CAB90
void LookAt::ResetToNeutral()
{
    int prev = state;
    if (prev != 0)
    {
        state = 2;
        dirty = 1;
    }
    Apply(9999.0f, false);
    eyesController.speed = -1.0f;
    state = 0;
    headController.speed = -1.0f;
    bodyController.speed = -1.0f;
    if (prev == 1)
    {
        Enable();
    }
}

// From src/Animation/0x006CABF0_LookAt_GetObjectEyePlacement.cpp
// FUNCTION: 0x006CABF0
void LookAt::GetObjectEyePlacement(CCObject *object, float *outPos, float *outRot, float *outUp, void *aimInfo)
{
    __declspec(align(16)) Vector3 v;
    if (GetModelEyePlacementThiscall(object->CCObject::GetCurrentModel(), outPos, outRot, outUp, aimInfo))
        return;
    if (outPos != 0)
    {
        *(__m128 *)outPos = object->position.v;
    }
    if (outRot != 0)
    {
        v.x = object->orientation.x;
        v.y = object->orientation.y;
        v.z = object->orientation.z;
        *reinterpret_cast<Quaternion *>(outRot) =
            Quaternion::FromYawPitchRoll(Vector3::ToAngle(v), Vector3::Elevation(&v), 0.0f);
    }
    if (outUp != 0)
    {
        const float *p = (const float *)Math::VectorUA4f::UnitW();
        outUp[0] = p[0];
        outUp[1] = p[1];
        outUp[2] = p[2];
        outUp[3] = p[3];
    }
}

// FUNCTION: 0x006CACD0
unsigned int LookAt::FillAttackTargetSlot(AimInfo *aimInfo)
{
    Math::Vector4f *position;
    const CProjectile *projectile;
    targetSlots[0] = owner->combatData->attackTargetId;
    projectile = g_clientExoApp->GetProjectileById(owner->GetProjectileQueue()->front());
    if (projectile != 0)
    {
        if (projectile->targetId != 0xffffffffu)
        {
            unsigned int hook = projectile->targetHook;
            aimInfo->targetHook = hook;
            targetSlots[0] = projectile->targetId;
            return hook;
        }
        position = new Math::Vector4f;
        if (position != 0)
        {
            position->x = projectile->destination.x;
            position->y = projectile->destination.y;
            position->z = projectile->destination.z;
        }
        else
        {
            position = 0;
        }
        aimInfo->buffer = position;
        return targetSlots[0] = owner->CGameObject_data.Get();
    }
    // The original falls through without a return value when no projectile is
    // found.
}

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2OrNull(CCObject *object);

}

unsigned int RandomBelow(unsigned int limit);

float RandomUnitFloat();

extern float g_lookDistanceLimitsSquared[4];

// SAMEUNIT 0x0045B080: Math::Vector4f::DistanceSquared's body, visible here as a COMDAT.
inline __declspec(noinline) float Math::Vector4f::DistanceSquared(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float s = (r[1] * r[1] + r[0] * r[0]) + r[2] * r[2];
    return s;
}

// FUNCTION: 0x006CAD80
void LookAt::Update(float dt)
{
    static unsigned s_randomSeed;
    if (!enabled || (owner && owner->IsDead()))
        return;
    if (!Lod::IsModelLevelAtMost2OrNull(owner))
    {
        if (state != 1 || !hasTarget)
            return;
        SetTargetPosition(0, 0);
        Apply(9999.0f, false);
        return;
    }

    Math::Vector4f pos;
    struct __declspec(align(16))
    {
        Quaternion rot;
        Math::Vector4f target;
        Quaternion offset;
    } eyes;
    Quaternion &rot = eyes.rot;
    Math::Vector4f &target = eyes.target;
    Quaternion &offset = eyes.offset;
    bool found;
    found = false;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    if (state == 1)
    {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        rot.w = 1.0f;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        offset.w = 1.0f;
        Quaternion *off = keepEyeOffsetRotation ? 0 : &offset;
        GetObjectEyePlacement(owner, &pos.x, &rot.x, off ? &off->x : 0, 0);
        SetEyePlacement(&pos, &rot, off);

        Math::Vector4f forward;
        __declspec(align(16)) Vector3 tmp;
        {
            AxisVector3 axis = {0, 1, 0};
            Vector3 *direction = Quaternion::RotateVector(
                &tmp, Quaternion::Multiply(reinterpret_cast<Quaternion *>(&forward), rot, offset), (Vector3 *)&axis);
            forward.v = _mm_load_ps(&direction->x);
        }

        unsigned controlled = (unsigned)-1;
        if (g_clientExoApp->GetParty())
        {
            if (!g_clientExoApp)
                controlled = (unsigned)-1;
            else
                controlled = g_clientExoApp->GetControlledCreatureId();
        }
        if (controlled != owner->CGameObject_data.Get())
        {
            if (targetSlots[3] == -1 || targetSlots[3] == controlled)
            {
                if (glanceCountdownMs > 0)
                {
                    glanceCountdownMs -= (int)(dt * 1000.0);
                }
                else
                {
                    int roll = RandomBelow(100);
                    if ((targetSlots[3] == -1 && roll < (int)CRules::GetGlobalFloat(2, 0x3fc13de1, 0)) ||
                        (targetSlots[3] == controlled && roll < ((int)CRules::GetGlobalFloat(2, 0x3fc13de1, 0) >> 1)))
                    {
                        targetSlots[3] = controlled;
                    }
                    else
                    {
                        targetSlots[3] = -1;
                    }
                    glanceCountdownMs = RandomBelow((unsigned)CRules::GetGlobalFloat(1, 0x3fc13de1, 0) -
                                                    (unsigned)CRules::GetGlobalFloat(0, 0x3fc13de1, 0)) +
                                        (unsigned)CRules::GetGlobalFloat(0, 0x3fc13de1, 0);
                }
            }
        }
        else
        {
            targetSlots[3] = -1;
        }

        AimInfo aim = {0, 0};
        FillAttackTargetSlot(&aim);
        for (int slot = 0; slot < 4; ++slot)
        {
            if (targetSlots[slot] != -1)
            {
                CCObject *object = g_clientExoApp->GetObjectById(targetSlots[slot]);
                if (object && (!object->GetCreature() || !object->GetCreature()->stealthMode))
                {
                    GetObjectEyePlacement(object, &target.x, 0, 0, &aim);
                    if (Math::Vector4f::DistanceSquared((Math::Vector4f *)&pos, (Math::Vector4f *)&target) <
                        g_lookDistanceLimitsSquared[slot])
                    {
                        Math::Vector4f diff;
                        diff.v = _mm_sub_ps(target.v, pos.v);
                        Vector3::Normalized(&tmp, (Vector3 *)&diff);
                        if (Vector3::Dot3(&forward.x, &tmp.x) > 0.0f)
                        {
                            found = true;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (!hasTarget && found)
    {
        unsigned seed = s_randomSeed * 0x343fd + 0x269ec3;
        s_randomSeed = seed;
        double hi = CRules::GetGlobalFloat(4, 0x3fc13de1, 0);
        double range = hi - CRules::GetGlobalFloat(3, 0x3fc13de1, 0);
        float random = (float)(int)((seed >> 16) & 0x7fff) * 3.0518509447574615e-05;
        double scaled = range * random;
        SetTurnSpeedMultiplier((float)(CRules::GetGlobalFloat(3, 0x3fc13de1, 0) + scaled));
    }
    else if (hasTarget && !found)
    {
        double hi = CRules::GetGlobalFloat(6, 0x3fc13de1, 0);
        double range = hi - CRules::GetGlobalFloat(5, 0x3fc13de1, 0);
        double scaled = RandomUnitFloat() * range;
        SetTurnSpeedMultiplier((float)(CRules::GetGlobalFloat(5, 0x3fc13de1, 0) + scaled));
    }
    SetTargetPosition(found, &target);
    Apply(dt, false);
}

Quaternion LookAt::s_modelEyeRotation = Quaternion::FromYawPitchRoll(-180.0f, 0.0f, -90.0f);

// FUNCTION: 0x006CB330
unsigned char SaveLoadProxy::KeyFrameTimer(float dt)
{
    unsigned char r = 0;
    keyFrameSeconds = keyFrameSeconds + dt;
    if (keyFrameSeconds > 0.5f)
    {
        keyFrameSeconds = 0;
        r = 1;
    }
    return r;
}

// From src/Save/0x006CB370_SaveLoadProxy_HandleMessage_SaveKeyFrameMessage.cpp
// FUNCTION: 0x006CB370
bool SaveLoadProxy::HandleMessage(const SaveKeyFrameMessage &)
{
    keyFrameSeconds = 0;
    return true;
}

// From src/Save/0x006CB380_SaveLoadProxy_SaveEntry_SaveEntry.cpp
// FUNCTION: 0x006CB380
inline SaveLoadProxy::SaveEntry::SaveEntry()
{
}

// From src/Save/0x006CB3D0_SaveLoadProxy_SaveEntry_SaveEntry.cpp
// FUNCTION: 0x006CB3D0
inline SaveLoadProxy::SaveEntry::~SaveEntry()
{
}

// From
// src/Save/0x006CB4F0_SaveLoadProxy_SaveEntry_SaveEntry_constSaveLoadProxy_SaveEntry.cpp
// FUNCTION: 0x006CB430
void *RefreshHeroesMessage::GetType()
{
    if ((RefreshHeroesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesMessage::GetType::s_guard = RefreshHeroesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006CB470
void *RefreshHeroesForImportMessage::GetType()
{
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesForImportMessage::GetType::s_guard = RefreshHeroesForImportMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006CB4B0
void *SelectHeroMessage::GetType()
{
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard = SelectHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006CB4F0
SaveLoadProxy::SaveEntry::SaveEntry(const SaveEntry &other)
    : first(other.first), slot(other.slot), kind(other.kind), timestamp(other.timestamp), second(other.second)
{
}

// From src/Save/0x006CB690_SaveLoadProxy_StaticClassInfo.cpp
// FUNCTION: 0x006CB690
inline __declspec(noinline) Messages::ClassInfo *SaveLoadProxy::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// From src/Save/0x006CB6F0_SaveLoadProxy_PublishSavingEnabled.cpp
// FUNCTION: 0x006CB6F0
void SaveLoadProxy::PublishSavingEnabled()
{
    savingEnabled.Set(savingAllowed);
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
    {
        m = g_clientExoApp->GetModule();
        if (m->field_0x498 != 0 && m->field_0x498->trainingMode != 0)
        {
            savingEnabled.Set(0);
        }
    }
}

// From src/Save/0x006CB740_SaveLoadProxy_CanSaveOrLoad.cpp
// FUNCTION: 0x006CB740
bool SaveLoadProxy::CanSaveOrLoad()
{
    bool result = false;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0)
    {
        if (!gmc->HasLoadingRequest())
        {
            if (!gmc->IsLoading())
            {
                result = true;
            }
            else
            {
                GameMode *m = gmc->modes[ScriptConst::GM_LOADING];
                if (m != 0)
                {
                    short k = m->GetLoadKind();
                    if (k != 2 && k != 3)
                    {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

// From src/Save/0x006CB7A0_SaveLoadProxy_ScreenshotPath.cpp
// FUNCTION: 0x006CB7A0
ECBase::ECString SaveLoadProxy::ScreenshotPath(const ECBase::ECString &character, int slot, int kind, bool checkExists)
{
    ECBase::ECString result = SaveGame::SlotFolder(character, slot, kind) + L"\\" + L"screen.dds";
    if (checkExists)
    {
        ECFileAccess::FileAccess fa(result, DAT_00AF0444, DAT_00AF0458, 2);
        if (fa.handle == INVALID_HANDLE_VALUE)
        {
            result.Assign(L"");
        }
    }
    return result;
}

#pragma inline_depth(255)

template <> void DefaultSet<int>::Insert(const int *value);

template <> bool DefaultSet<int>::Contains(const int *key);

// From src/Save/0x006D1530_SaveLoadProxy_RegisterHandler_DeleteHeroMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage, &SaveLoadProxy::HandleMessage>
    DeleteHeroHandler;

template <> inline DeleteHeroHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const DeleteHeroMessage &)>(&SaveLoadProxy::HandleMessage));
}

// FUNCTION: 0x006CB8D0
void SaveLoadProxy::SetLastPlayedGame(ECBase::ECString *path)
{
    CClientOptions *self = g_ClientOptions;
    if (self != 0)
    {
        self->attr1A0.Set(*path);
        self->SaveToDragonAgeIni();
        self->CopyToSaved(true);
    }
}

#pragma inline_depth()

// From src/Save/0x006CB910_SaveLoadProxy_CanOpenForRead.cpp
// FUNCTION: 0x006CB910
bool SaveLoadProxy::CanOpenForRead(void *path)
{
    ECFileAccess::FileAccess local(*static_cast<ECBase::ECString *>(path), DAT_00AF0444, DAT_00AF0458, 2);
    return local.handle != INVALID_HANDLE_VALUE;
}

// FUNCTION: 0x006CB950 ECBase::ECDynArray<?>::At

// From src/Save/0x006CBA90_SaveLoadProxy_SetFlag_0x170.cpp
// FUNCTION: 0x006CBA90
void SaveLoadProxy::SetFlag_0x170(bool value)
{
    *importItemIssues.GetValueAddress() = value;
    importItemIssues.NotifyObservers();
}

// From
// src/Save/0x006CBAC0_SaveLoadProxy_HandleMessage_LoadExternalSaveMessage.cpp
// FUNCTION: 0x006CBAC0
bool SaveLoadProxy::HandleMessage(const LoadExternalSaveMessage &message)
{
    if (CanSaveOrLoad())
    {
        if (mode.Get() != 1)
        {
            g_clientExoApp->LoadGameFromFile(const_cast<ECBase::ECString *>(&message.name));
        }
    }
    return true;
}

// FUNCTION: 0x006CBB00
SaveFileInfo::~SaveFileInfo()
{
}

// FUNCTION: 0x006CBC20
HeroInfo::~HeroInfo()
{
}

// From
// src/Save/0x006CBD70_SaveLoadProxy_RegisterHandler_LoadExternalSaveMessage.cpp
// FUNCTION: 0x006CBD70
void SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const LoadExternalSaveMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0)
    {
        LoadExternalSaveMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadExternalSaveMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &LoadExternalSaveMessage::s_classInfo, h);
}

template <class T> struct DynArrayBounds
{
    T *first;
    T *last;
};

template <class T> __forceinline const DynArrayBounds<T> &GetDynArrayBounds(const ECBase::ECDynArray<T> &arr)
{
    return reinterpret_cast<const DynArrayBounds<T> &>(const_cast<ECBase::ECDynArray<T> &>(arr).RawFirstRef());
}

template <class T> __forceinline unsigned DynArrayGetCount(const DynArrayBounds<T> &range)
{
    return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
}

template <class T> __forceinline unsigned DynArrayGetCount(const ECBase::ECDynArray<T> &arr, T *begin)
{
    return begin == 0 ? 0 : static_cast<unsigned>(arr.RawLast() - begin);
}

template <class T> __forceinline T &DynArrayElementAt(ECBase::ECDynArray<T> &arr, unsigned index, T *begin)
{
    if (!(index < DynArrayGetCount(arr, begin)))
        _invalid_parameter_noinfo();
    return arr.RawFirst()[index];
}

template <class T> __forceinline T &DynArrayAt(ECBase::ECDynArray<T> &arr, unsigned index, T *begin)
{
    if (begin && index < DynArrayGetCount(arr, begin))
        return DynArrayElementAt(arr, index, begin);
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> __forceinline T *AttrValuePtr(SmartData::Attribute<T> *attr)
{
    return attr ? &attr->value : 0;
}

template <class T> __forceinline const Messages::Observable *AttrObsPtr(const SmartData::Attribute<T> *attr)
{
    return attr ? static_cast<const Messages::Observable *>(attr) : 0;
}

// From
// src/Save/0x006CBDF0_SaveLoadProxy_RegisterHandler_SaveKeyFrameMessage.cpp
// FUNCTION: 0x006CBDF0
void SaveLoadProxy::RegisterHandler_SaveKeyFrameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveKeyFrameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006CBDF0;
    Handler_0x006CBDF0 *h = (Handler_0x006CBDF0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006CBDF0::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const SaveKeyFrameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0)
    {
        SaveKeyFrameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveKeyFrameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &SaveKeyFrameMessage::s_classInfo, h);
}

// From src/Save/0x006CBF10_SaveLoadProxy_ChooseHero.cpp
// FUNCTION: 0x006CBF10
void SaveLoadProxy::ChooseHero()
{
    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    if (DynArrayGetCount(GetDynArrayBounds(*heroes)) != 0)
    {
        SmartData::Attribute<ECBase::ECString> *source = &DynArrayAt(*heroes, 0, heroes->RawFirst())->m70;
        currentHero.value = *AttrValuePtr(source);
        currentHero.observers = AttrObsPtr(source)->observers;
        currentHeroDir.Set(DynArrayAt(*heroes, 0, heroes->RawFirst())->m98);
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        CClientExoApp *app = g_clientExoApp;
        CCObject *obj = app->GetObjectById(party->GetHero());
        if (obj != 0)
        {
            ECBase::ECString *name = obj->nameAttribute.GetValueAddress()->GetText();
            currentHero.Set(*name);
            currentHeroDir.Set(g_clientExoApp->saveGame->characterFolderName);
        }
    }
}

// From src/Save/0x006CC040_SaveLoadProxy_ReadMetaTimePlayed.cpp
// FUNCTION: 0x006CC040
void SaveLoadProxy::ReadMetaTimePlayed(Gff4::StructReader reader, void *dest)
{
    unsigned int local_14;
    unsigned int local_10[4];
    local_14 = 0;
    void *field = reader.GetTemplateView(&local_10[0])->FindFieldById(Gff4::FieldId::SavegameMetaTimePlayed);
    int seconds = reader.ReadDword((unsigned int *)field, &local_14);
    DateTimeLocalization::FormatElapsedTime(seconds, (ECBase::ECString *)dest);
}

// From src/Save/0x006CC130_SaveLoadProxy_ReadMetaAreaName.cpp
// FUNCTION: 0x006CC090
void HeroInfo::ReadMetaName(Gff4::StructReader reader, ECBase::ECString *dest)
{
    *dest = reader.ReadWStringById(0x41a7, L"");
}

// FUNCTION: 0x006CC130
void SaveLoadProxy::ReadMetaAreaName(Gff4::StructReader reader, void *dest)
{
    *static_cast<ECBase::ECString *>(dest) = reader.ReadWStringById(Gff4::FieldId::SavegameMetaAreaName, L"");
}

// From src/Save/0x006CC1D0_SaveLoadProxy_ReadMetaSaveName.cpp
// FUNCTION: 0x006CC1D0
void SaveLoadProxy::ReadMetaSaveName(Gff4::StructReader reader, void *dest)
{
    *static_cast<ECBase::ECString *>(dest) = reader.ReadWStringById(Gff4::FieldId::SavegameMetaSaveName, L"");
}

// From src/Save/0x006CC270_SaveLoadProxy_ReadMetaStoryText.cpp
// FUNCTION: 0x006CC270
void SaveLoadProxy::ReadMetaStoryText(Gff4::StructReader reader, void *dest)
{
    *static_cast<ECBase::ECString *>(dest) =
        reader.ReadWStringById(Gff4::FieldId::SavegameJournalStoryText, ECBase::ECString());
}

template <class T> struct SaveArrayView
{
    struct Bounds
    {
        T *first;
        T *last;
    };
    int unk0;
    Bounds storage;

    __forceinline unsigned GetCount(const Bounds &range) const
    {
        return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
    }

    __forceinline unsigned GetCount(T *begin) const
    {
        return begin == 0 ? 0 : static_cast<unsigned>(storage.last - begin);
    }

    __forceinline T &ElementAt(unsigned index, T *begin)
    {
        if (!(index < GetCount(begin)))
            _invalid_parameter_noinfo();
        return storage.first[index];
    }

    __forceinline T &At(unsigned index, T *begin)
    {
        if (begin && index < GetCount(begin))
            return ElementAt(index, begin);
        return ECBase::ECDynArray<T>::s_default;
    }
};

// From src/Save/0x006CC300_SaveLoadProxy_ReadMetaClass.cpp
// FUNCTION: 0x006CC300
void SaveLoadProxy::ReadMetaClass(Gff4::StructReader reader, void *destLocString, unsigned int *volatile outClassId)
{
    Gff4::TemplateView buf;
    LocString *d;
    d = LocString().CopyTo((LocString *)destLocString);
    destLocString = 0;
    void *field = reader.GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::SavegameMetaClass);
    unsigned int value = reader.ReadDword(field, (unsigned int *)&destLocString);
    unsigned int *id = outClassId;
    *id = value;
    C2DASource *table = g_rules->gdaStore->FindTable(3);
    if (table != 0)
    {
        if (table->GetIntByRowId(*id, 0x3273f70d, (int *)&outClassId))
        {
            *d = LocString((unsigned int)outClassId);
        }
    }
}

// From src/Save/0x006CC8C0_SaveLoadProxy_FindResumePath.cpp
// FUNCTION: 0x006CC440
void HeroInfo::ReadMetaRace(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    dest = 0;

    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0x41a5);
    int rowId = reader.ReadDword(field, reinterpret_cast<unsigned int *>(&dest));
    C2DASource *table = g_rules->gdaStore->FindTable(0x5);
    if (table != 0)
    {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value))
        {
            *out = LocString(value);
        }
    }
}

// FUNCTION: 0x006CC570
void HeroInfo::ReadMetaGender(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    dest = 0;

    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0x41a4);
    int rowId = reader.ReadDword(field, reinterpret_cast<unsigned int *>(&dest));
    C2DASource *table = g_rules->gdaStore->FindTable(0x5c);
    if (table != 0)
    {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value))
        {
            *out = LocString(value);
        }
    }
}

// FUNCTION: 0x006CC6A0
void HeroInfo::ReadMetaBackground(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    char buffer[4];
    *(unsigned int *)buffer = 0;
    void *field;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView *)reader.GetTemplateView(&view))->FindFieldById(0x41a5);
    }
    int id1 = reader.ReadDword((unsigned int *)field, (unsigned int *)buffer);
    *(unsigned int *)buffer = 0;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView *)reader.GetTemplateView(&view))->FindFieldById(0x41a6);
    }
    int rowId = reader.ReadDword((unsigned int *)field, (unsigned int *)buffer);
    C2DASource *t1 = (C2DASource *)g_rules->gdaStore->FindTable(5);
    C2DASource *t2 = (C2DASource *)g_rules->gdaStore->FindTable(0xd2);
    if (t1 != 0 && t2 != 0)
    {
        ECBase::ECString key;
        if (t1->GetStringByRowId(id1, 0xb49ca166, &key))
        {
            int value;
            bool ok = (unsigned char)t2->GetIntByRowId(rowId, key.ToLowerAscii().Crc32(), &value) != 0;
            if (ok)
            {
                *out = LocString(value);
            }
        }
    }
}

#pragma inline_depth(255)

static __forceinline void RegisterSaveMember(SaveFileInfo &info, const ECBase::ECString &name,
                                             SmartData::IAttribute *member, int &id)
{
    id = Crc32Wide(name.c_str(), name.size());
    info.AddMember(id, member);
    info.SetMemberName((void *)&name, id);
}

#pragma inline_depth(0)

// FUNCTION: 0x006CC8C0
bool SaveLoadProxy::FindResumePath(ECBase::ECString *outPath)
{
    bool found = false;
    if (g_ClientOptions)
    {
        *outPath = *g_ClientOptions->attr1A0.GetValueAddress();
        found = CanOpenForRead(outPath);
    }
    if (!found)
    {
        __pragma(inline_depth(255)) SaveArrayView<SaveFileInfo *> &saves =
            reinterpret_cast<SaveArrayView<SaveFileInfo *> &>(*saveFileList.GetValueAddress());
        if (saves.GetCount(saves.storage))
        {
            int slot = saves.At(0, saves.storage.first)->slot.Get();
            int kind = saves.At(0, static_cast<SaveFileInfo **const volatile &>(saves.storage.first))->saveType.Get();
            __pragma(inline_depth(0)) *outPath = SaveGame::FindSave(*currentHeroDir.GetValueAddress(), slot, kind);
            return CanOpenForRead(outPath);
        }
    }
    return found;
}

#pragma inline_depth(255)

// FUNCTION: 0x006CCA00
SaveFileInfo::SaveFileInfo(int slotValue, int saveTypeValue, unsigned int low, unsigned int high,
                           const ECBase::ECString &screenshotValue)
    : keyLow(low), keyHigh(high), slot(slotValue), saveType((slotValue = saveTypeValue, slotValue)), name(),
      classID((slotValue = 0, slotValue)), area(), story(), screenshot(screenshotValue), timePlayed(), lastPlayed()
{
    RegisterSaveMember(*this, L"Slot", &slot, slotValue);
    AddNamedMember(L"SaveType", &saveType);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"ClassID", &classID);
    AddNamedMember(L"Area", &area);
    AddNamedMember(L"Story", &story);
    AddNamedMember(L"Screenshot", &screenshot);
    AddNamedMember(L"TimePlayed", &timePlayed);
    AddNamedMember(L"LastPlayed", &lastPlayed);
}

// FUNCTION: 0x006CCF30
HeroInfo::HeroInfo(ECBase::ECString name, unsigned __int64 time)
    : timestampLow(static_cast<unsigned int>(time)), timestampHigh(static_cast<int>(time >> 32)), m60(0),
      m70(ECBase::ECString()), m98(name), mB4(static_cast<const TlkString &>(LocString())), mE8(0),
      mF8(static_cast<const TlkString &>(LocString())), m12C(static_cast<const TlkString &>(LocString())),
      m160(static_cast<const TlkString &>(LocString())), m194(ECBase::ECString()), m1BC(ECBase::ECString()),
      m1E4(ECBase::ECString()), m20C(ECBase::ECString())
{
    AddNamedMember(L"Level", &m60);
    AddNamedMember(L"Name", &m70);
    AddNamedMember(L"Class", &mB4);
    AddNamedMember(L"ClassID", &mE8);
    AddNamedMember(L"Race", &mF8);
    AddNamedMember(L"Gender", &m12C);
    AddNamedMember(L"Background", &m160);
    AddNamedMember(L"LastPlayed", &m194);
    AddNamedMember(L"TimePlayed", &m1BC);
    AddNamedMember(L"LastLocation", &m20C);
    AddNamedMember(L"Screenshot", &m1E4);
}

// FUNCTION: 0x006CD760
template <> inline __declspec(noinline) bool DefaultSet<int>::Contains(const int *key)
{
    return set.find(*key) != set.end();
}

// An attribute's value reset in place; the pointer stays for the reads below.
template <class A, class T> static __forceinline T *ResetValue(A &attribute, T value)
{
    T *p = attribute.GetValueAddress();
    *p = value;
    return p;
}

template <class A> static __forceinline LocString *ResetText(A &attribute, const LocString &value)
{
    return value.CopyTo(attribute.GetValueAddress());
}

static __forceinline unsigned int ReadDwordOr(Gff4::StructReader &reader, Gff4::Field *field, unsigned int value)
{
    return reader.ReadDword(field, &value);
}

// FUNCTION: 0x006CD7A0 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006CD820 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute

// FUNCTION: 0x006CD870
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(
    ECBase::ECDynArray<SaveFileInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006CD8F0 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x006CD910 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006CD940
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> >::GetValue()
{
    SaveFileInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006CDA00 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006CDA80
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(
    ECBase::ECDynArray<HeroInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006CDB00
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >::GetValue()
{
    HeroInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006CDB40 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x006CDB60 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006CDE50
void SaveLoadProxy::FindNewestSaveOfKind(const ECBase::ECString &dir, int kind, long *outSlot, int *outKind,
                                         unsigned __int64 *bestTime, ECBase::ECString *outPath)
{
    ECBase::ECString prefix = SaveGame::SlotPrefix(kind);
    unsigned int prefixLen = prefix.length();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(dir, prefix + L"*", files, true);

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    files.front(&it);
    while (it.second)
    {
        ECBase::ECString folder;
        ECBase::ECList<ECFileAccess::DirectoryEntry> innerFiles((ECFileAccess::DirectoryEntry()));
        ECFileAccess::DirectoryEntry &dirEntry = it.second ? *it.first : files.defaultValue;
        if (dirEntry.isDirectory)
        {
            innerFiles.clear();
            ECBase::ECString::Format(&folder, L"%ls\\%ls", dir.c_str(), dirEntry.name.c_str());
            ECFileAccess::FindFiles(folder, L"*.das", innerFiles, true);
            ECFileAccess::DirectoryEntry &fileEntry = innerFiles.front();
            if (!fileEntry.isDirectory && fileEntry.fileSize > 0 && fileEntry.lastWriteTime > *bestTime)
            {
                ECBase::ECString slotStr = dirEntry.name.CheckedSubstring(prefixLen, (unsigned)-1);
                *outSlot = slotStr.WideToLongSigned();
                *outKind = kind;
                *bestTime = fileEntry.lastWriteTime;
                *outPath = folder + L"\\" + fileEntry.name;
            }
        }
        files.GetNext(&it);
    }
}

// FUNCTION: 0x006CE7A0
template <> inline __declspec(noinline) void DefaultSet<int>::Insert(const int *value)
{
    set.insert(*value);
}

// FUNCTION: 0x006CE8E0 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006CE9D0
void SaveLoadProxy::ClearHeroList()
{
    heroList.GetValueAddress()->DestroyAll(0);
    heroList.NotifyObservers();
}

// FUNCTION: 0x006CEA00
void SaveLoadProxy::AddHero(const ECBase::ECString &name, __int64 time, Gff4::StructReader reader, int slot, int kind)
{
    HeroInfo *hero = new HeroInfo(name, time);
    DateTimeLocalization::FormatDateAndTime(time, hero->m194.GetValueAddress());
    hero->m1E4.Set(ScreenshotPath(name, slot, kind, true));
    ECBase::ECString *__restrict timePlayed = ResetValue(hero->m1BC, ECBase::ECString(""));
    ECBase::ECString *__restrict heroName = ResetValue(hero->m70, ECBase::ECString(""));
    LocString *__restrict className = ResetText(hero->mB4, LocString());
    int *classId = hero->mE8.GetValueAddress();
    *classId = -1;
    LocString *__restrict gender = ResetText(hero->m12C, LocString());
    LocString *__restrict race = ResetText(hero->mF8, LocString());
    LocString *__restrict background = ResetText(hero->m160, LocString());
    ECBase::ECString *area = hero->m20C.GetValueAddress();
    area->Assign(L"");
    int *level = hero->m60.GetValueAddress();
    *level = -1;
    if (reader.dataPtr)
    {
        // The HeroInfo readers (0x006CC090..0x006CC6A0) get the proxy in ECX.
        ReadMetaTimePlayed(reader, timePlayed);
        reinterpret_cast<HeroInfo *>(this)->ReadMetaName(reader, heroName);
        ReadMetaClass(reader, className, reinterpret_cast<unsigned int *>(classId));
        reinterpret_cast<HeroInfo *>(this)->ReadMetaGender(reader, gender);
        reinterpret_cast<HeroInfo *>(this)->ReadMetaRace(reader, race);
        reinterpret_cast<HeroInfo *>(this)->ReadMetaBackground(reader, background);
        ReadMetaAreaName(reader, area);
        Gff4::TemplateView view;
        *level = ReadDwordOr(reader, reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::SavegameMetaLevel), 0);
    }
    if (hero->m70.GetValueAddress()->size() == 0)
        *heroName = name;
    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    unsigned int count = heroes->InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        HeroInfo *other = *heroes->GetOrDefault(i);
        if (time > *reinterpret_cast<const __int64 *>(&other->timestampLow))
        {
            heroes->InsertAt(hero, i);
            return;
        }
    }
    heroes->push_back(hero);
}

// FUNCTION: 0x006CEFF0
void SaveLoadProxy::GatherCharacterFolders(ECBase::ECDynArray<SaveEntry> &out)
{
    ECBase::ECString players = SaveGame::PlayersFolder();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(players, L"*", files, true);
    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor cursor;
    files.front(&cursor);
    while (cursor.second)
    {
        const ECBase::ECString &directory = (cursor.second ? *cursor.first : files.defaultValue).name;
        long slot = -1;
        int kind = ManualSave;
        unsigned __int64 time = 0;
        ECBase::ECString path;
        ECBase::ECString saves = players + directory + L"\\" + L"Saves";
        FindNewestSaveOfKind(saves, ManualSave, &slot, &kind, &time, &path);
        FindNewestSaveOfKind(saves, AutoSave, &slot, &kind, &time, &path);
        FindNewestSaveOfKind(saves, QuickSave, &slot, &kind, &time, &path);
        FindNewestSaveOfKind(saves, PostCampaignSave, &slot, &kind, &time, &path);
        const long newestSlot = slot;
        if (newestSlot != -1)
        {
            SaveEntry entry;
            entry.first = directory;
            entry.kind = kind;
            entry.slot = newestSlot;
            entry.timestamp = time;
            entry.second = path;
            out.push_back(entry);
        }
        files.GetNext(&cursor);
    }
}

// FUNCTION: 0x006CF390 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/Save/0x006CF4E0_SaveLoadProxy_ClearSaves.cpp
// FUNCTION: 0x006CF4E0
void SaveLoadProxy::ClearSaves()
{
    nextManualSlot.Set(-1);
    nextAutoSlot.Set(-1);
    nextQuickSlot.Set(-1);
    nextPostCampaignSlot.Set(-1);
    saveFileList.GetValueAddress()->DestroyAll(0);
    saveFileList.NotifyObservers();
}

// From src/Save/0x006CF550_SaveLoadProxy_AddSaveFileInfo.cpp
// FUNCTION: 0x006CF550
void SaveLoadProxy::AddSaveFileInfo(int number, int kind, const ECBase::ECString &fileName, unsigned __int64 timeVal,
                                    Gff4::StructReader meta, const ECBase::ECString &screenshotPath)
{
    SmartData::Attribute<int> &saveMode = mode;
    SaveFileInfo *info = new SaveFileInfo(number, kind, static_cast<unsigned int>(timeVal),
                                          static_cast<unsigned int>(timeVal >> 32), screenshotPath);
    SaveFileInfo *selected = info;

    ECBase::ECString prefix, separator;
    switch (kind)
    {
    case ManualSave:
        prefix.Assign(L"");
        break;
    case AutoSave:
        prefix = *LocString(0x618db).GetText();
        break;
    case QuickSave:
        prefix = *LocString(0x52173).GetText();
        break;
    case PostCampaignSave:
        prefix = *LocString(0x6074a).GetText();
        break;
    default:
        return;
    }

    ECBase::ECString::Format(&separator, L" (%d) - ", number);
    if (meta.dataPtr)
    {
        ECBase::ECString area(g_emptyString);
        ReadMetaAreaName(meta, &area);
        ECBase::ECString name(g_emptyString);
        ReadMetaSaveName(meta, &name);

        if (area.size())
            *selected->area.GetValueAddress() = area;

        const wchar_t *title = name != &g_emptyString   ? WideText(name)
                               : area != &g_emptyString ? WideText(area)
                                                        : WideText(fileName);
        ECBase::ECString::Format(selected->name.GetValueAddress(), L"%ls%ls%ls", WideText(prefix),
                                 prefix != &g_emptyString ? WideText(separator) : L"", title);
        ReadMetaTimePlayed(meta, selected->timePlayed.GetValueAddress());
        if (saveMode.Get() == 2)
            ReadMetaStoryText(meta, selected->story.GetValueAddress());

        LocString className;
        ReadMetaClass(meta, &className, (unsigned int *)selected->classID.GetValueAddress());
    }
    else
    {
        ECBase::ECString::Format(selected->name.GetValueAddress(), L"%ls%ls%ls", WideText(prefix),
                                 prefix != &g_emptyString ? WideText(separator) : L"", WideText(fileName));
    }

    DateTimeLocalization::FormatDateAndTime(timeVal, selected->lastPlayed.GetValueAddress());
    ECBase::ECDynArray<SaveFileInfo *> &saves = *saveFileList.GetValueAddress();
    unsigned int count = saves.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        SaveFileInfo *existing = saves[i];
        if (static_cast<__int64>(timeVal) > *reinterpret_cast<const __int64 *>(&existing->keyLow))
        {
            saves.InsertAt(info, i);
            return;
        }
    }
    saves.push_back(info);
}

static __forceinline C2DASource *FindNamedTable(const ECBase::ECString &name)
{
    GdaStore *store = g_rules->gdaStore;
    return store->FindTableByName(const_cast<ECBase::ECString *>(&name));
}

typedef ECBase::ECDynArray<SaveLoadProxy::SaveEntry> SaveFolderList;

// ECDynArray's checked element access with the element's byte offset carried
// by the caller's loop. The exe keeps that offset in its own stack slot beside
// the index and adds it to the start as `start + offset`; the compiler's own
// strength reduction of `start[index]` emits the two operands the other way
// round.
static __forceinline SaveLoadProxy::SaveEntry &FolderAt(SaveFolderList &folders, unsigned index, unsigned offset)
{
    if (index < folders.InlineSize())
    {
        if (!(index < folders.InlineSize()))
            _invalid_parameter_noinfo();
        return *reinterpret_cast<SaveLoadProxy::SaveEntry *>(reinterpret_cast<char *>(folders.RawFirst()) + offset);
    }
    return SaveFolderList::s_default;
}

// FUNCTION: 0x006CFB60
void SaveLoadProxy::RefreshHeroes(bool importing)
{
    ClearHeroList();
    ECBase::ECDynArray<SaveEntry> folders(0);
    GatherCharacterFolders(folders);

    for (unsigned i = 0, offset = 0; i < folders.size(); ++i, offset += sizeof(SaveEntry))
    {
        unsigned size = 0;
        unsigned char *data = 0;
        ECFileAccess::FileAccess file(FolderAt(folders, i, offset).second + L".met", DAT_00AF0444, DAT_00AF0458, 2);
        if (file.handle != INVALID_HANDLE_VALUE)
        {
            size = file.Size();
            data = new unsigned char[size];
            if (file.Read(data, 1, size) != size)
            {
                delete[] data;
                data = 0;
                size = 0;
            }
        }

        Gff4::ImageView image(data, size);
        Gff4::StructReader reader(0, 0, 0);
        if (image.IsValid())
        {
            unsigned int rootBuf[4];
            reader = *static_cast<Gff4::StructReader *>(image.GetRootStructReader(rootBuf));
        }

        bool skipHero = false;
        if (importing && reader.dataPtr && reader.HasField(0x41a9))
        {
            ECBase::ECString overrides = reader.ReadWStringById(0x41aa, L"");
            ECBase::ECDynArray<ECBase::ECString> required(0);
            overrides.Split(L";", &required);
            bool foundModule = false;
            C2DASource *table = FindNamedTable(L"ModuleOverrides");
            ECBase::ECString module = g_clientExoApp->GetModule()->ForScript_GetName();

            if (table)
            {
                ECBase::ECString value;
                int count = table->vf14();
                ECBase::ECDynArray<ECBase::ECString> allowed(0);
                for (int row = 0; row < count; ++row)
                {
                    table->GetStringByRowIndex(row, 0xc9112dda, &value);
                    if (value.Trim(L" \t") == module)
                    {
                        foundModule = true;
                        ECBase::ECString names;
                        table->GetStringByRowIndex(row, 0x4612c7f7, &names);
                        names.Split(L",", &allowed);
                    }
                }

                for (unsigned j = 0; j < allowed.size(); ++j)
                    allowed[j] = allowed[j].Trim(L" \t");
                if (foundModule)
                {
                    for (unsigned j = 0; j < required.size(); ++j)
                    {
                        if (!allowed.Contains(required[j].Trim(L" \t")))
                        {
                            skipHero = true;
                            break;
                        }
                    }
                }
            }

            if (!foundModule && g_clientExoApp && g_clientExoApp->GetModule())
            {
                ECBase::ECString name = reader.ReadWStringById(0x41a9, L"");
                if (name.find(module, 0) != ECBase::ECString::npos)
                    skipHero = true;
            }
        }

        if (!skipHero)
        {
            AddHero(FolderAt(folders, i, offset).first, FolderAt(folders, i, offset).timestamp, reader,
                    FolderAt(folders, i, offset).slot, FolderAt(folders, i, offset).kind);
        }
        delete[] data;
    }
}

// From src/Save/0x006D02C0_SaveLoadProxy_SaveLoadProxy.cpp
// FUNCTION: 0x006D02C0
SaveLoadProxy::~SaveLoadProxy()
{
    ClearSaves();
    ClearHeroList();
}

// From src/Save/0x006D0420_SaveLoadProxy_GetClassInfo.cpp
// FUNCTION: 0x006D0420
Messages::ClassInfo *SaveLoadProxy::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006D0430 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006D04B0 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/Save/0x006D0530_SaveLoadProxy_SaveLoadProxy_constSaveLoadProxy.cpp
// FUNCTION: 0x006D0530
SaveLoadProxy::SaveLoadProxy(const SaveLoadProxy &other)
    : SmartData::SmartObject(other), savingAllowed(other.savingAllowed), savingEnabled(other.savingEnabled),
      nextManualSlot(other.nextManualSlot), nextAutoSlot(other.nextAutoSlot), nextQuickSlot(other.nextQuickSlot),
      nextPostCampaignSlot(other.nextPostCampaignSlot), mode(other.mode), currentHero(other.currentHero),
      currentHeroDir(other.currentHeroDir), saveName(other.saveName), saveFileList(other.saveFileList),
      heroList(other.heroList), keyFrameSeconds(other.keyFrameSeconds), importItemIssues(other.importItemIssues),
      importingHero(other.importingHero), importingAppearanceOnly(other.importingAppearanceOnly)
{
}

// From src/Save/0x006D06B0_SaveLoadProxy_Clone.cpp
// FUNCTION: 0x006D06B0
SmartData::SmartObject *SaveLoadProxy::Clone()
{
    return new SaveLoadProxy(*this);
}

__forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

static __forceinline void SetStringAttribute(SmartData::Attribute<ECBase::ECString> *attr, const ECBase::ECString &val)
{
    attr->Set(val);
}

// From src/Save/0x006D0720_SaveLoadProxy_ResetForPregame.cpp
// FUNCTION: 0x006D0720
void SaveLoadProxy::ResetForPregame()
{
    SmartData::Attribute<ECBase::ECString> *selected;
    RefreshHeroes(false);
    SetStringAttribute(selected = &currentHero, L"");
    SetStringAttribute(&currentHeroDir, L"");

    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    if (DynArrayGetCount(GetDynArrayBounds(*heroes)))
    {
        SmartData::Attribute<ECBase::ECString> *source = &DynArrayAt(*heroes, 0, heroes->RawFirst())->m70;
        selected->value = *AttrValuePtr(source);
        selected->observers = AttrObsPtr(source)->observers;
        currentHeroDir.Set(DynArrayAt(*heroes, 0, heroes->RawFirst())->m98);
    }
}

class SaveNameString : public ECBase::ECString
{
  public:
    __forceinline SaveNameString(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

// From src/Save/0x006D0890_SaveLoadProxy_HandleMessage_RefreshHeroesMessage.cpp
// FUNCTION: 0x006D0890
bool SaveLoadProxy::HandleMessage(const RefreshHeroesMessage &)
{
    RefreshHeroes(false);
    return true;
}

static __forceinline SaveFileInfo *&AtIndex(ECBase::ECDynArray<SaveFileInfo *> &arr, unsigned int n)
{
    _ReadWriteBarrier();
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return ECBase::ECDynArray<SaveFileInfo *>::s_default;
}

// From
// src/Save/0x006D08A0_SaveLoadProxy_HandleMessage_RefreshHeroesForImportMessage.cpp
// FUNCTION: 0x006D08A0
bool SaveLoadProxy::HandleMessage(const RefreshHeroesForImportMessage &message)
{
    RefreshHeroes(true);
    ECBase::ECDynArray<HeroInfo *> *list = heroList.GetValueAddress();
    if (list->InlineSize() != 0)
    {
        return true;
    }
    GUI::GUICharGen *cg = (GUI::GUICharGen *)g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_CHAR_GEN);
    if (cg != 0)
    {
        cg->attrC8.Set(false);
    }
    return true;
}

// From src/Save/0x006D0900_SaveLoadProxy_HandleMessage_DeleteHeroMessage.cpp
// FUNCTION: 0x006D0900
bool SaveLoadProxy::HandleMessage(const DeleteHeroMessage &message)
{
    ECBase::ECDynArray<HeroInfo *> *list = heroList.GetValueAddress();
    if (message.field_0x4 < (int)list->InlineSize())
    {
        const ECBase::ECString &name = (*list->GetOrDefault(message.field_0x4))->m98;
        ECBase::ECString path;
        ECBase::ECString::Format(&path, L"%ls%ls", WideText(FindAlias(L"PLAYERS")), WideText(name));
        ECFileAccess::DeleteTree(path, true, true, true, true);
        RefreshHeroes(false);
    }
    return true;
}

// FUNCTION: 0x006D0A50
void SaveLoadProxy::GatherSaves(int kind, int *outSlot)
{
    int maxSlot;
    switch (kind)
    {
    case ManualSave:
        maxSlot = 501;
        break;
    case AutoSave:
        maxSlot = 5;
        break;
    case QuickSave:
    case PostCampaignSave:
        maxSlot = 2;
        break;
    default:
        return;
    }

    ECBase::ECString prefix = SaveGame::SlotPrefix(kind);
    unsigned int prefixLen = prefix.length();
    DefaultSet<int> usedSlots(0);
    int first = 0;
    usedSlots.Insert(&first);

    ECBase::ECString folder = SaveGame::CharacterSavesFolder(currentHeroDir.GetValueAddress()) + L"\\";
    ECBase::ECString subFolder;
    ECBase::ECList<ECFileAccess::DirectoryEntry> dirs((ECFileAccess::DirectoryEntry()));
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(folder, prefix + L"*", dirs, true);

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    dirs.front(&it);
    while (it.second)
    {
        ECFileAccess::DirectoryEntry &dirEntry = it.second ? *it.first : dirs.defaultValue;
        if (dirEntry.isDirectory)
        {
            files.clear();
            ECBase::ECString::Format(&subFolder, L"%ls%ls", folder.c_str(), dirEntry.name.c_str());
            ECFileAccess::FindFiles(subFolder, L"*.das", files, true);
            ECFileAccess::DirectoryEntry &fileEntry = files.front();
            if (!fileEntry.isDirectory && fileEntry.fileSize > 0)
            {
                ECBase::ECString slotStr = dirEntry.name.CheckedSubstring(prefixLen, (unsigned)-1);
                int slotNum = slotStr.WideToLongSigned();
                usedSlots.Insert(&slotNum);

                unsigned int metaSize = 0;
                void *metaData = 0;
                ECFileAccess::FileAccess metaFile(subFolder + L"\\" + fileEntry.name + L".met", DAT_00AF0444,
                                                  DAT_00AF0458, 2);
                if (metaFile.handle != INVALID_HANDLE_VALUE)
                {
                    metaSize = metaFile.Size();
                    metaData = ::operator new(metaSize);
                    if (metaFile.Read(metaData, 1, metaSize) != metaSize)
                    {
                        ::operator delete(metaData);
                        metaData = 0;
                        metaSize = 0;
                    }
                }
                Gff4::ImageView view(metaData, metaSize);
                Gff4::StructReader reader(0, 0, 0);
                if (view.IsValid())
                {
                    unsigned int rootBuf[4];
                    reader = *static_cast<Gff4::StructReader *>(view.GetRootStructReader(rootBuf));
                }
                ECBase::ECString screenshot = ScreenshotPath(*currentHeroDir.Get(), slotNum, kind, true);
                AddSaveFileInfo(slotNum, kind, fileEntry.name, fileEntry.lastWriteTime, reader, screenshot);
                ::operator delete(metaData);
            }
        }
        dirs.GetNext(&it);
    }

    bool foundSlot = false;
    for (int i = 1; i < maxSlot; ++i)
    {
        if (!usedSlots.Contains(&i))
        {
            *outSlot = i;
            foundSlot = true;
            break;
        }
    }

    if ((kind == AutoSave || kind == QuickSave || kind == PostCampaignSave) && !foundSlot)
    {
        ECBase::ECDynArray<SaveFileInfo *> &saves = *saveFileList.GetValueAddress();
        unsigned int count = saves.InlineSize();
        if (count != 0)
        {
            int idx = (int)count - 1;
            while (AtIndex(saves, idx)->saveType.Get() != kind || AtIndex(saves, idx)->slot.Get() <= 0)
            {
                --idx;
            }
            *outSlot = AtIndex(saves, idx)->slot.Get();
        }
    }
}

// From src/Save/0x006D1160_SaveLoadProxy_RefreshSaves.cpp
// FUNCTION: 0x006D1160
void SaveLoadProxy::RefreshSaves()
{
    ClearSaves();
    if (!currentHero.GetValueAddress()->empty())
    {
        nextManualSlot.Set(1);
        nextAutoSlot.Set(1);
        nextQuickSlot.Set(1);
        nextPostCampaignSlot.Set(1);
        if (!currentHeroDir.GetValueAddress()->empty())
        {
            int slot = 0;
            GatherSaves(ManualSave, &slot);
            nextManualSlot.Set(slot);
            if (mode.Get() != 1)
            {
                slot = 0;
                GatherSaves(AutoSave, &slot);
                nextAutoSlot.Set(slot);
                slot = 0;
                GatherSaves(QuickSave, &slot);
                nextQuickSlot.Set(slot);
                slot = 0;
                GatherSaves(PostCampaignSave, &slot);
                nextPostCampaignSlot.Set(slot);
            }
        }
        if (mode.Get() == 1)
        {
            SaveFileInfo *info = new SaveFileInfo(-1, ManualSave, 0, 0, SaveNameString(L""));
            ECBase::ECString::Format(info->name.GetValueAddress(), LocString(0x52172).GetText()->c_str());
            if (g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                unsigned int hero = g_clientExoApp->GetParty()->GetHero();
                CCCreature *creature = app->GetCreatureById(hero);
                if (creature != 0)
                {
                    CCCreatureStats *st = creature->stats.Get();
                    int cls = st->GetClass();
                    *info->classID.GetValueAddress() = cls;
                }
            }
            int secs = g_clientExoApp->player->ForScript_GetPlayTime();
            DateTimeLocalization::FormatElapsedTime(secs, info->timePlayed.GetValueAddress());
            saveFileList.GetValueAddress()->InsertAt(info, 0);
        }
        saveFileList.NotifyObservers();
    }
}

// From
// src/Save/0x006D14B0_SaveLoadProxy_RegisterHandler_RefreshHeroesForImportMessage.cpp

// FUNCTION: 0x006D1430
void SaveLoadProxy::RegisterHandler_RefreshHeroesMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1430;
    Handler_0x006D1430 *h = (Handler_0x006D1430 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1430::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const RefreshHeroesMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((RefreshHeroesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &RefreshHeroesMessage::s_classInfo, h);
}

// FUNCTION: 0x006D14B0
void SaveLoadProxy::RegisterHandler_RefreshHeroesForImportMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D14B0;
    Handler_0x006D14B0 *h = (Handler_0x006D14B0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D14B0::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const RefreshHeroesForImportMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesForImportMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesForImportMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register(SaveLoadProxy::StaticClassInfo(), &RefreshHeroesForImportMessage::s_classInfo, h);
}

// FUNCTION: 0x006D1530
void SaveLoadProxy::RegisterHandler_DeleteHeroMessage()
{
    DeleteHeroHandler *h = new DeleteHeroHandler();
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0)
    {
        DeleteHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteHeroMessage::s_classInfo, h);
}

// From src/Save/0x006D15D0_SaveLoadProxy_ChooseHeroAndRefreshSaves.cpp
// FUNCTION: 0x006D15D0
void SaveLoadProxy::ChooseHeroAndRefreshSaves()
{
    ChooseHero();
    RefreshSaves();
}

// From src/Save/0x006D15E0_SaveLoadProxy_HandleMessage_ResumeGameMessage.cpp
// FUNCTION: 0x006D15E0
bool SaveLoadProxy::HandleMessage(const ResumeGameMessage &message)
{
    if (CanSaveOrLoad())
    {
        if (mode.Get() != 1)
        {
            ChooseHeroAndRefreshSaves();
            ECBase::ECDynArray<SaveFileInfo *> *p = saveFileList.GetValueAddress();
            if (p->InlineSize() > 0)
            {
                ECBase::ECString path;
                if (FindResumePath(&path))
                {
                    g_clientExoApp->LoadGameFromFile(&path);
                }
            }
        }
    }
    return true;
}

// From
// src/Save/0x006D16B0_SaveLoadProxy_HandleMessage_DeleteSaveGameMessage.cpp
// FUNCTION: 0x006D16B0
bool SaveLoadProxy::HandleMessage(const DeleteSaveGameMessage &message)
{
    if (message.slot >= 0)
    {
        ECBase::ECString path = SaveGame::SlotFolder(*currentHeroDir.GetValueAddress(), message.slot, message.saveKind);
        ECFileAccess::DeleteTree(path, true, true, true, true);
        RefreshSaves();
        ECBase::ECDynArray<SaveFileInfo *> *p = saveFileList.GetValueAddress();
        if (p->InlineSize() == 0)
        {
            RefreshHeroes(false);
        }
    }
    return true;
}

// From src/Save/0x006D1790_SaveLoadProxy_HandleMessage_SelectHeroMessage.cpp
// FUNCTION: 0x006D1790
bool SaveLoadProxy::HandleMessage(const SelectHeroMessage &msg)
{
    int idx = msg.heroIndex;
    if (idx >= 0)
    {
        ECBase::ECDynArray<HeroInfo *> *list = heroList.GetValueAddress();
        HeroInfo **first = list->RawFirst();
        unsigned count = DynArrayGetCount(*list, first);
        _ReadWriteBarrier();
        if ((unsigned)idx < count)
        {
            HeroInfo *h = DynArrayAt(*list, idx, first);
            if (h != 0)
            {
                *currentHero.GetValueAddress() = *h->m70.GetValueAddress();
                currentHero.NotifyObservers();
                *currentHeroDir.GetValueAddress() = h->m98;
                currentHeroDir.NotifyObservers();
            }
        }
    }
    RefreshSaves();
    return true;
}

// FUNCTION: 0x006D1850
bool SaveLoadProxy::ImportHeroFromSave(unsigned int heroIndex, unsigned int saveIndex, bool appearanceOnly,
                                       bool refreshSaves)
{
    *importItemIssues.GetValueAddress() = false;
    importItemIssues.NotifyObservers();

    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    SmartData::Attribute<ECBase::ECString> *name = &(*heroes->GetOrDefault(heroIndex))->m70;
    currentHero.value = *(name ? &name->value : 0);
    currentHero.observers = static_cast<const Messages::Observable *>(name)->observers;
    currentHeroDir.Set((*heroes->GetOrDefault(heroIndex))->m98);

    if (refreshSaves)
    {
        RefreshSaves();
    }

    ECBase::ECDynArray<SaveFileInfo *> *saves = saveFileList.GetValueAddress();
    if (DynArrayGetCount(GetDynArrayBounds(*saves)) == 0)
        return false;
    if (saveIndex >= saves->InlineSize())
        return false;

    if (appearanceOnly)
    {
        importingAppearanceOnly = 1;
    }
    else
    {
        importingHero = 1;
    }

    SaveGame *saveGame = g_clientExoApp->saveGame;
    refreshSaves = false;
    if (saveGame != 0)
    {
        SaveFileInfo **kindEntry = static_cast<SaveFileInfo **>(saves->At(saveIndex));
        SaveFileInfo **slotEntry = static_cast<SaveFileInfo **>(saves->At(saveIndex));
        if (saveGame->LoadFromSlot(currentHeroDir.GetValueAddress(), (*slotEntry)->slot.Get(),
                                   (*kindEntry)->saveType.Get()))
        {
            if (saveGame->ParseData())
            {
                CCPlayer *player = g_clientExoApp->player;
                if (player->CreateHeroFromChargen(saveGame, appearanceOnly) != 0)
                {
                    g_clientExoApp->saveGame->characterFolderName = g_emptyString;
                    g_clientExoApp->saveGame->CreateCharacterFolder();
                    currentHeroDir.Set(g_clientExoApp->saveGame->characterFolderName);
                    refreshSaves = true;
                }
            }
        }
    }

    importingAppearanceOnly = 0;
    importingHero = 0;
    return refreshSaves;
}

// From src/Save/0x006D1A50_SaveLoadProxy_SetMode.cpp
// FUNCTION: 0x006D1A50
void SaveLoadProxy::SetMode(int value)
{
    *mode.GetValueAddress() = value;
    mode.NotifyObservers();
    if (mode.Get() == 2)
    {
        ChooseHero();
        RefreshSaves();
    }
    else if (mode.Get() == 1)
    {
        ChooseHero();
        RefreshSaves();
    }
    else if (!mode.Get())
    {
        ClearSaves();
    }
}

// FUNCTION: 0x006D1AC0
void SaveLoadProxy::RegisterHandler_ResumeGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, ResumeGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1AC0;
    Handler_0x006D1AC0 *h = (Handler_0x006D1AC0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1AC0::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const ResumeGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0)
    {
        ResumeGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ResumeGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &ResumeGameMessage::s_classInfo, h);
}

// From
// src/Save/0x006D1B40_SaveLoadProxy_RegisterHandler_DeleteSaveGameMessage.cpp
// FUNCTION: 0x006D1B40
void SaveLoadProxy::RegisterHandler_DeleteSaveGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteSaveGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1B40;
    Handler_0x006D1B40 *h = (Handler_0x006D1B40 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1B40::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const DeleteSaveGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteSaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteSaveGameMessage::s_classInfo, h);
}

// From src/Save/0x006D1BC0_SaveLoadProxy_RegisterHandler_SelectHeroMessage.cpp
// FUNCTION: 0x006D1BC0
void SaveLoadProxy::RegisterHandler_SelectHeroMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SelectHeroMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1BC0;
    Handler_0x006D1BC0 *h = (Handler_0x006D1BC0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1BC0::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const SelectHeroMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &SelectHeroMessage::s_classInfo, h);
}

// From
// src/Save/0x006D1C40_SaveLoadProxy_HandleMessage_SetSaveLoadModeMessage.cpp
// FUNCTION: 0x006D1C40
bool SaveLoadProxy::HandleMessage(const SetSaveLoadModeMessage &message)
{
    SetMode(message.saveLoadMode);
    return true;
}

// From src/Save/0x006D1C60_SaveLoadProxy_HandleMessage_SaveGameMessage.cpp
// FUNCTION: 0x006D1C60
bool SaveLoadProxy::HandleMessage(const SaveGameMessage &message)
{
    volatile bool done = false;
    int kind = message.kind;
    if (!CanSaveOrLoad() && kind != PostCampaignSave)
        return done;
    unsigned slot = message.slot;
    bool canSave = false;
    switch (kind)
    {
    case ManualSave:
        GUI::GUIManager::Get()->PlayGUISound(0x46, L"Click");
        if ((int)slot < 0)
            slot = nextManualSlot.Get();
        canSave = slot <= 500 && savingEnabled.Get();
        break;
    case AutoSave:
        ChooseHeroAndRefreshSaves();
        slot = nextAutoSlot.Get();
        if ((int)slot < 1)
            return done;
        if ((int)slot < 5)
            canSave = true;
        else
        {
            bool result = done;
            _ReadWriteBarrier();
            return result;
        }
        break;
    case QuickSave:
        GUI::GUIManager::Get()->PlayGUISound(0x47, L"Click");
        ChooseHeroAndRefreshSaves();
        slot = nextQuickSlot.Get();
        canSave = slot - 1 <= 0 && savingEnabled.Get();
        break;
    case PostCampaignSave:
        ChooseHeroAndRefreshSaves();
        slot = nextPostCampaignSlot.Get();
        if (slot - 1 <= 0)
            canSave = true;
        break;
    default:
        return false;
    }
    if (!canSave || g_clientExoApp == 0 || g_clientExoApp->saveGame == 0)
        return done;
    if (kind != ManualSave)
        saveName.Set(g_emptyString);
    ECBase::ECString *flag = saveName.GetValueAddress();
    g_clientExoApp->BeginSave(slot, kind, const_cast<ECBase::ECString *>(&message.name), (unsigned int)flag);
    saveName.Set(g_emptyString);
    SetMode(0);
    done = true;
    return done;
}

// From src/Save/0x006D1E60_SaveLoadProxy_HandleMessage_LoadGameMessage.cpp
// FUNCTION: 0x006D1E60
bool SaveLoadProxy::HandleMessage(const LoadGameMessage &message)
{
    if (CanSaveOrLoad())
    {
        GUI::GUIManager::Get()->PlayGUISound(0x45, L"Click");
        if (mode.Get() != 2)
        {
            ChooseHeroAndRefreshSaves();
        }
        int type = message.saveKind;
        int value = message.slot;
        // Faithful to the original binary: QuickSave with slot != -1 jumps into the second
        // `else if (type == QuickSave)` branch (whose condition is otherwise unreachable).
        if (type == QuickSave)
        {
            if (value == -1)
            {
                HandleMessage(ResumeGameMessage());
                return true;
            }
            goto type2;
        }
        else if (type == ManualSave)
        {
            if (value < 0)
            {
                return true;
            }
            if (value >= 501)
            {
                return true;
            }
        }
        else if (type == AutoSave)
        {
            if (value < 0)
            {
                return true;
            }
            if (value >= 5)
            {
                return true;
            }
        }
        else if (type == QuickSave)
        {
        type2:
            if (value < 0)
                return true;
            if (value >= 2)
                return true;
        }
        else if (type == PostCampaignSave)
        {
            if (value < 0 || value > 1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }
        if (g_clientExoApp->LoadGameFromSlot(currentHeroDir.GetValueAddress(), value, type))
        {
            SetMode(0);
            return true;
        }
        return true;
    }
    return true;
}

// FUNCTION: 0x006D2000
void SaveLoadProxy::RegisterHandler_SetSaveLoadModeMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SetSaveLoadModeMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D2000;
    Handler_0x006D2000 *h = (Handler_0x006D2000 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D2000::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const SetSaveLoadModeMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SetSaveLoadModeMessage::GetType::s_guard & 1) == 0)
    {
        SetSaveLoadModeMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSaveLoadModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &SetSaveLoadModeMessage::s_classInfo, h);
}

// From src/Save/0x006D2080_SaveLoadProxy_RegisterHandler_SaveGameMessage.cpp
// FUNCTION: 0x006D2080
void SaveLoadProxy::RegisterHandler_SaveGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(sizeof(Handler));
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const SaveGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SaveGameMessage::s_classInfo, h);
}

// From src/Save/0x006D2100_SaveLoadProxy_RegisterHandler_LoadGameMessage.cpp
// FUNCTION: 0x006D2100
void SaveLoadProxy::RegisterHandler_LoadGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(sizeof(Handler));
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const LoadGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &LoadGameMessage::s_classInfo, h);
}

// From src/Save/0x006D2180_SaveLoadProxy_RegisterMessageHandlers.cpp
// FUNCTION: 0x006D2180
void SaveLoadProxy::RegisterMessageHandlers()
{
    SaveLoadProxy *self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SetSaveLoadModeMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_ResumeGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_LoadExternalSaveMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_DeleteSaveGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SaveKeyFrameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesForImportMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SelectHeroMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_DeleteHeroMessage();
}

// FUNCTION: 0x006D2210
void SaveLoadProxy::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        SaveLoadProxy::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x006D2230
SaveLoadProxy::SaveLoadProxy()
    : savingEnabled(false), nextManualSlot(1), nextAutoSlot(1), nextQuickSlot(1), nextPostCampaignSlot(1), mode(0),
      currentHero(), currentHeroDir(), saveName(g_emptyString), saveFileList(ECBase::ECDynArray<SaveFileInfo *>()),
      heroList(ECBase::ECDynArray<HeroInfo *>()), keyFrameSeconds(0.0f), importItemIssues(false)
{
    importingHero = 0;
    importingAppearanceOnly = 0;
    saveFileList.GetValueAddress()->ReserveIfAboveSize(0x1fa);
    AddNamedMember(L"OpenSlot", &nextManualSlot);
    AddNamedMember(L"SavingEnabled", &savingEnabled);
    AddNamedMember(L"Mode", &mode);
    AddNamedMember(L"CurrentHero", &currentHero);
    AddNamedMember(L"CurrentHeroDir", &currentHeroDir);
    AddNamedMember(L"SaveFileList", &saveFileList);
    AddNamedMember(L"HeroList", &heroList);
    AddNamedMember(L"ImportItemIssues", &importItemIssues);
    AddNamedMember(L"SaveName", &saveName);
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        SaveLoadProxy::RegisterMessageHandlers();
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

#pragma inline_depth()
