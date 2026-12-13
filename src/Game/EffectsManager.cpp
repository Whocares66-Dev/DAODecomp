// The original translation unit of the object 0x0079F110..0x007A1AE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"

#include "EffectsManager.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "CameraControllerExplore.h"
#include "VfxManager.h"
#include "CCAreaOfEffectObject.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "GdaTables.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "AnimBase.h"
#include "Game/ScriptConstants.h"
#include "AIMaster.h"
#include "Math/Vector3f.h"

#pragma intrinsic(_ReadWriteBarrier)

namespace
{
const int EffectHandlerCount = 12;

// Effect types handled by EffectsManager.
enum EffectType
{
    EffectTypeInteractiveMarker = 2,
    EffectTypeVisual = 4,
    EffectTypeAreaOfEffect = 5,
    EffectTypeCameraShake = 6,
    EffectTypeDeath = 7,
    EffectTypeParalyze = 8,
    EffectTypeAlpha = 10,
    EffectTypeAbilityUpkeep = 0x3f8,
    EffectTypeSimulateDeath = 0x415,
};

} // namespace

// EffectsManager constants in .rdata (0x00B21150..0x00B21167; 0x00B21160 1e-6f is already in non-COMDAT .rdata).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const unsigned int kEffectsManagerSlotIndices[4] = {0, 1, 2, 3}; // 0x00B21150..0x00B2115F
extern const float kEffectsManagerMaxVisualParam = 80.0f;               // 0x00B21164

extern CClientOptions *g_ClientOptions;
extern CRules *g_rules;

// HasSimulateDeath calls the vector specialization out of line.
template __declspec(noinline) bool std::vector<CGameEffect *>::empty() const;

// FUNCTION: 0x0075A0A0 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// From src/Game/0x0079F110_EffectsManager_MarkStaticsInitialized.cpp
// FUNCTION: 0x0079F110
void EffectsManager::MarkStaticsInitialized()
{
    if (s_staticsInitialized != true)
    {
        s_staticsInitialized = true;
    }
}

// From src/Game/0x0079F120_EffectsManager_EffectsManager.cpp
// FUNCTION: 0x0079F120
EffectsManager::EffectsManager()
{
    MarkStaticsInitialized();
    applyHandlers = 0;
    removeHandlers = 0;
}

// FUNCTION: 0x0079F140
EffectsManager::~EffectsManager()
{
    if (applyHandlers != 0)
    {
        delete[] applyHandlers;
        applyHandlers = 0;
    }
    if (removeHandlers != 0)
    {
        delete[] removeHandlers;
        removeHandlers = 0;
    }
}

// From src/Game/0x0079F180_EffectsHolder_TryStartEffectAnimation.cpp
// FUNCTION: 0x0079F180
bool EffectsHolder::TryStartEffectAnimation(EffectsHolder *holder, CGameEffect *effect)
{
    bool result = false;
    EffectList *list = holder->vf04();
    if (list)
    {
        CGameEffect *top = list->GetTopAnimationEffect();
        if (!top || top->GetAnimationPriority() <= effect->GetAnimationPriority())
        {
            if (effect->IsSync())
                result = static_cast<SEffectsHolder *>(holder)->IsNotDeathblowing();
        }
    }
    return result;
}

// FUNCTION: 0x0079F1E0
void __cdecl EffectsHolder::AddEffectList(Gff4::Template *unused, Gff4::RootedFile *builder)
{
    AddEffectListField(unused, builder);
}

// FUNCTION: 0x0079F1F0
bool EffectsHolder::HasEffectList(Gff4::BlockRef *saveStruct)
{
    return HasEffectListField(saveStruct);
}

// From src/Game/0x0079F200_SEffectsHolder_WriteToSave.cpp
// FUNCTION: 0x0079F200
void SEffectsHolder::WriteToSave(Gff4::BlockRef *saveStruct)
{
    EffectList *list = GetEffectList();
    if (list != 0)
    {
        list->WriteToSave(saveStruct);
    }
}

// From src/Game/0x0079F220_SEffectsHolder_ReadFromSave.cpp
// FUNCTION: 0x0079F220
void SEffectsHolder::ReadFromSave(CResGFF *resGff, unsigned int *parentStruct, Gff4::BlockRef *blockRef)
{
    EffectList *list = GetEffectList();
    if (list)
    {
        list->ReadFromSave(resGff, parentStruct, blockRef);
    }
}

// From src/Game/0x0079F240_EffectsHolder_GetTopEffectAnimation.cpp
// FUNCTION: 0x0079F240
unsigned int EffectsHolder::GetTopEffectAnimation()
{
    unsigned int animation = 0;
    EffectList *list = vf04();
    if (list != 0)
    {
        CGameEffect *top = list->GetTopAnimationEffect();
        if (top != 0)
        {
            animation = top->GetAnimation();
        }
    }
    return animation;
}

// From src/Game/0x0079F270_EffectsHolder_GetTopEffectAnimationPriority.cpp
// FUNCTION: 0x0079F270
int EffectsHolder::GetTopEffectAnimationPriority()
{
    int priority = 0;
    EffectList *list = this->vf04();
    if (list)
    {
        CGameEffect *top = list->GetTopAnimationEffect();
        if (top)
        {
            priority = top->GetAnimationPriority();
        }
    }
    return priority;
}

// FUNCTION: 0x0079F2A0
void CGameEffect::AddElapsed(int delta)
{
    elapsed = min(duration, elapsed + delta);
}

// FUNCTION: 0x0079F2C0
bool EffectMatcherVector::IsSync(CGameEffect *effect, int)
{
    return effect->IsSync() == true;
}

// FUNCTION: 0x0079F2E0
bool EffectMatcherVector::EngineFlagIs(CGameEffect *effect, int flagIndex)
{
    return effect->engineParams.GetFlag(flagIndex) == 1;
}

// FUNCTION: 0x0079F300
int EffectsManager::ApplyCameraShake(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0 && effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
    {
        holder->ApplyCameraShake(effect);
        return 0;
    }
    return 1;
}

// From src/Game/0x0079F330_EffectsManager_IsVisualUnstarted.cpp
// FUNCTION: 0x0079F330
bool EffectsManager::IsVisualUnstarted(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect->vfxHandle != -1)
    {
        CCVisualEffect *visual = VfxManager::Get()->Find(effect->vfxHandle);
        if (visual != 0)
        {
            return visual->phase == 0;
        }
        effect->vfxHandle = holder->CreateVisualForEffect(effect);
    }
    return false;
}

// FUNCTION: 0x0079F380
int EffectsManager::IsHeldOrNonVisualEffect(CGameEffect *effect)
{
    int type = effect->effectType;
    bool held = effect->engineParams.GetFlag(5) == 1;
    if (type == EffectTypeVisual && !held)
    {
        return 0;
    }
    return 1;
}

// From src/Game/0x0079F3B0_EffectsManager_StartHeldVisualCallback.cpp
// FUNCTION: 0x0079F3B0
int EffectsManager::StartHeldVisualCallback(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (effect->engineParams.GetInteger(2) != 0)
        {
            if (effect->engineParams.GetInteger(5) == 1)
            {
                VfxManager::Get()->StartHeldEffect(effect->vfxHandle);
                effect->engineParams.SetInteger(5, 0);
            }
        }
    }
    return 3;
}

// FUNCTION: 0x0079F410
void __cdecl CGameEffect::SetCreatorFromObjectId(CGameEffect *effect, int creatorId)
{
    CCObject *obj = g_clientExoApp->GetObjectById(creatorId);
    if (obj && obj->AsAreaOfEffectObject())
        creatorId = obj->AsAreaOfEffectObject()->creatorId;
    effect->SetCreator(creatorId);
}

// From src/Game/0x0079F460_SEffectsHolder_SEffectsHolder.cpp
// FUNCTION: 0x0079F460
SEffectsHolder::SEffectsHolder()
{
    notify = 1;
    immediate = 0;
}

// From src/Game/0x0079F480_EffectsManager_Get.cpp
// FUNCTION: 0x0079F480
EffectsManager *EffectsManager::Get()
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai != 0)
    {
        return ai->effectsManager;
    }
    return 0;
}

// From src/Game/0x0079F4A0_SEffectsHolder_HasTopDeathEffect.cpp
// FUNCTION: 0x0079F4A0
bool SEffectsHolder::HasTopDeathEffect(bool requireFlag3)
{
    CGameEffect *top = vf04()->GetTopAnimationEffect();
    bool result = false;
    if (top != 0)
    {
        result = (top->durationType == ScriptConst::EFFECT_DURATION_TYPE_DEATH && top->invalid == 0);
        if (result && requireFlag3)
        {
            result = (top->engineParams.GetFlag(3) == 1);
        }
    }
    return result;
}

// FUNCTION: 0x0079F4F0
bool SEffectsHolder::IsHolderCreator(CGameEffect *effect)
{
    unsigned creatorId = effect->creatorId;
    return creatorId == Get();
}

// FUNCTION: 0x0079F510
int SEffectsHolder::SyncPartner(CGameEffect *effect)
{
    if (!IsHolderCreator(effect))
        return effect->creatorId;
    return effect->GetObject(1);
}

// FUNCTION: 0x0079F540
void SEffectsHolder::GetVisualParams(CGameEffect *effect, VisualEffectParams *params, int *heldMode)
{
    CDataArrays &engineParams = effect->engineParams;
    if (engineParams.GetInteger(4) != 0)
    {
        Math::VectorUA4f tint;
        params->SetTint(tint.SetFromVector3W(&engineParams.GetVector(3)->x, 1.0f));
    }
    float scale = engineParams.GetFloat(3);
    params->scale = scale;
    if (scale < Math::EPSILON)
    {
        params->scale = 1.0f;
    }
    params->row = engineParams.GetInteger(2);
    *heldMode = engineParams.GetInteger(5);
}

// FUNCTION: 0x0079F5D0
void EffectsManager::ForEachMatchingEffect(SEffectsHolder *holder, EffectMatcherVector *filter, Handler callback)
{
    EffectList *list = holder->GetEffectList();
    if (list == 0)
    {
        return;
    }

    bool changed = false;
    ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
    for (unsigned i = 0; i < effects.size(); i++)
    {
        CGameEffect *effect = effects[i];
        if (effect != 0 && filter->MatchesAll(effect) && (this->*callback)(holder, effect) == 1)
        {
            list->RemoveEffect(&effect);
            changed = true;
        }
    }
    if (changed)
    {
        holder->MarkEffectsDirty();
    }
}

// From src/Game/0x0079F6C0_SEffectsHolder_HasEffectOfType.cpp
// FUNCTION: 0x0079F6C0
bool SEffectsHolder::HasEffectOfType(int type)
{
    EffectMatcherVector matchers(0);
    matchers.push_back(EffectMatcher(&EffectMatcherVector::TypeIs, type, false));
    ECBase::ECDynArray<CGameEffect *> pattern(0);
    if (this->GetEffectList() != 0)
    {
        this->GetEffectList()->CollectEffectsMatchingPattern(&pattern, &matchers);
    }
    return pattern.InlineSize() > 0;
}

// FUNCTION: 0x0079F7A0
void EffectsManager::SelectTopEffectVisual(SEffectsHolder *holder, CGameEffect *effect, bool includeEffect)
{
    EffectList *list = holder->GetEffectList();

    if (list != 0)
    {
        ECBase::ECDynArray<CGameEffect *> matches(0);
        CGameEffect *top;
        EffectMatcherVector filter(&EffectMatcherVector::VfxIs, 0, true);
        filter.push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
        if (effect && !includeEffect)
        {
            filter.push_back(EffectMatcher(&EffectMatcherVector::IdIs, effect->id, true));
        }
        list->CollectEffectsMatchingPattern(&matches, &filter);

        top = 0;
        int topPriority = 0;
        if (effect && includeEffect)
        {
            topPriority = CCVisualEffect::GetRowPriority(effect->engineParams.GetInteger(2));
        }

        for (unsigned int i = 0; i < matches.size(); ++i)
        {
            CGameEffect *candidate = matches[i];
            if (candidate != 0)
            {
                int priority = CCVisualEffect::GetRowPriority(candidate->engineParams.GetInteger(2));
                if (priority > topPriority)
                {
                    top = candidate;
                    topPriority = priority;
                }
            }
        }

        if (top != 0)
        {
            VfxManager::Get()->ApplyRemoteMaterial(top->vfxHandle);
        }
    }
}

// From src/Game/0x0079F910_EffectsManager_GetEffectFloatProduct.cpp
// FUNCTION: 0x0079F910
float EffectsManager::GetEffectFloatProduct(SEffectsHolder *holder, int type, float initial, int excludedId)
{
    EffectList *list = holder->GetEffectList();
    if (list != 0)
    {
        ECBase::ECDynArray<CGameEffect *> found(0);
        EffectMatcherVector filters(&EffectMatcherVector::TypeIs, type, false);
        filters.push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
        if (excludedId != -1)
        {
            filters.push_back(EffectMatcher(&EffectMatcherVector::IdIs, excludedId, true));
        }
        list->CollectEffectsMatchingPattern(&found, &filters);
        unsigned int i = 0;
        while (i < found.InlineSize())
        {
            CGameEffect *effect = found[i];
            initial = effect->engineParams.GetFloat(1) * initial;
            ++i;
        }
    }
    return initial;
}

// From src/Game/0x0079FA30_EffectsManager_RemoveAlpha.cpp
// FUNCTION: 0x0079FA30
int EffectsManager::RemoveAlpha(SEffectsHolder *holder, CGameEffect *effect)
{
    int excludedId = -1;
    if (effect != 0)
    {
        excludedId = effect->id;
    }
    float alpha = GetEffectFloatProduct(holder, EffectTypeAlpha, 1.0f, excludedId);
    holder->SetFadeScale(alpha);
    return 1;
}

// FUNCTION: 0x0079FA70
void EffectsManager::FitDurationToVisual(SEffectsHolder *holder, CGameEffect *effect, unsigned char held)
{
    unsigned int handle = effect->vfxHandle;
    CCObject *obj = g_clientExoApp->GetObjectById(handle);
    if (obj != 0 && obj->AsVisualEffect() != 0)
    {
        CCVisualEffect *visual = obj->AsVisualEffect();
        bool stopModeOne = visual->GetStopMode() == 1;
        int durationType = effect->durationType;
        if (durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
        {
            if (stopModeOne)
            {
                return;
            }
        }
        else if (durationType != ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY && !stopModeOne)
        {
            return;
        }
        if (!held)
        {
            int duration = effect->duration;
            int total = max(0, obj->AnimationLength(0x1f6));
            total += max(0, obj->AnimationLength(0x1f5));
            int newDuration;
            if (durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
            {
                int trimLength = max(0, obj->AnimationLength(0x1f7));
                if (stopModeOne)
                {
                    newDuration = max(0, min(duration, total) - trimLength);
                }
                else
                {
                    newDuration = max(0, duration - trimLength);
                }
            }
            else
            {
                effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY;
                newDuration = total;
            }
            effect->duration = newDuration;
        }
        else if (!stopModeOne && durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
        {
            holder->RemoveVfx(handle, holder->immediate);
            SelectTopEffectVisual(holder, effect, false);
        }
    }
}

// From src/Game/0x0079FC10_EffectsManager_StartEffectVisual.cpp
// FUNCTION: 0x0079FC10
void EffectsManager::StartEffectVisual(SEffectsHolder *holder, CGameEffect *effect, Math::Vector4f *position)
{
    if (effect->engineParams.GetInteger(2) > 0 && effect->invalid == 0 &&
        EffectsHolder::ShouldStartEffectVisual(effect, holder))
    {
        VisualEffectParams params(0, -1);
        int heldMode;
        holder->GetVisualParams(effect, &params, &heldMode);
        int handle = effect->vfxHandle;
        effect->vfxHandle = holder->CreateVisual(&params, handle, heldMode, position, 0);
        SelectTopEffectVisual(holder, effect, true);
        return;
    }
    effect->engineParams.SetInteger(2, 0);
}

// From src/Game/0x0079FD00_SEffectsHolder_StartHeldVisualEffect.cpp
// FUNCTION: 0x0079FD00
void SEffectsHolder::StartHeldVisualEffect(int effectId)
{
    EffectsManager *manager = EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (manager)
    {
        manager->ForEachMatchingEffect(this, &EffectMatcherVector(&EffectMatcherVector::IdIs, effectId, false),
                                       &EffectsManager::StartHeldVisualCallback);
    }
}

// From src/Game/0x0079FD80_EffectsHolder_HasSimulateDeath.cpp
// FUNCTION: 0x0079FD80
bool EffectsHolder::HasSimulateDeath(bool requireFlag4)
{
    EffectMatcher matcher;
    EffectMatcherVector matchers(matcher, &EffectMatcherVector::TypeIs, EffectTypeSimulateDeath, false);
    if (requireFlag4)
    {
        matchers.push_back(EffectMatcher(&EffectMatcherVector::EngineFlagIs, 4, false));
    }
    matchers.push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
    EffectList *list = vf04();
    ECBase::ECDynArray<CGameEffect *> result(0);
    list->CollectEffectsMatchingPattern(&result, &matchers);
    return !result.empty();
}

// From src/Game/0x0079FE90_EffectsManager_RaiseApplyEffect.cpp
// FUNCTION: 0x0079FE90
void EffectsManager::RaiseApplyEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (holder->notify)
        {
            const int &abilityId = effect->abilityId;
            if (abilityId > 500000 && abilityId < 500100)
            {
                unsigned int hero = g_clientExoApp->GetParty()->GetHero();
                if (holder->Get() == hero)
                {
                    EffectList *list = holder->GetEffectList();
                    if (list != 0)
                    {
                        EffectMatcherVector filter(&EffectMatcherVector::AbilityIsInjury, 0, false);
                        filter.push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
                        ECBase::ECDynArray<CGameEffect *> injuries(0);
                        list->CollectEffectsMatchingPattern(&injuries, &filter);
                        if (injuries.size() > 5)
                        {
                            ECBase::ECString injuryCount;
                            ECBase::ECString::Format(&injuryCount, L"%d", static_cast<int>(injuries.size()));
                            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43494e4a,
                                                                                         injuryCount, 0);
                        }
                    }
                }
            }
            CScriptEvent *event = new CScriptEvent();
            event->type = ScriptConst::EVENT_TYPE_APPLY_EFFECT;
            event->SetEffect(0, effect);
            holder->RunEffectEventScript(event);
        }
        StartEffectVisual(holder, effect, 0);
    }
}

// From src/Game/0x007A00A0_EffectsManager_ApplyVisualEffect.cpp
// FUNCTION: 0x007A00A0
int EffectsManager::ApplyVisualEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (effect->vfxHandle == -1)
        {
            if (effect->durationType == 5 && effect->effectType == EffectTypeVisual && holder->HasTopDeathEffect(false))
            {
                return 0;
            }
            if (EffectsHolder::ShouldStartEffectVisual(effect, holder) != 0)
            {
                int visualRow = effect->GetInteger(0);
                effect->engineParams.SetInteger(2, visualRow);
                int handle = holder->CreateVisualForEffect(effect);
                effect->started = 0;
                effect->vfxHandle = handle;
                effect->SetObject(0, holder->Get());
                SelectTopEffectVisual(holder, effect, true);
                return 0;
            }
            return 1;
        }
        return 3;
    }
    return 1;
}

// From src/Game/0x007A0150_EffectsManager_RemoveVisualEffect.cpp
// FUNCTION: 0x007A0150
int EffectsManager::RemoveVisualEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect && effect->vfxHandle != -1)
    {
        holder->RemoveVfx(effect->vfxHandle, holder->immediate);
        effect->vfxHandle = -1;
        SelectTopEffectVisual(holder, effect, false);
    }
    return 1;
}

// FUNCTION: 0x007A01A0
int EffectsManager::ApplyInteractiveMarker(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        effect->SetInteger(0, 0x47b);
        if (g_ClientOptions->lootShimmer.Get())
        {
            return ApplyVisualEffect(holder, effect);
        }
        return 0;
    }
    return 1;
}

// From src/Game/0x007A0200_EffectsManager_RemoveInteractiveMarker.cpp
// FUNCTION: 0x007A0200
int EffectsManager::RemoveInteractiveMarker(SEffectsHolder *holder, CGameEffect *effect)
{
    return RemoveVisualEffect(holder, effect);
}

// FUNCTION: 0x007A0210
int EffectsManager::RemoveVisualEffectKeep(SEffectsHolder *holder, CGameEffect *effect)
{
    RemoveVisualEffect(holder, effect);
    return 3;
}

// From src/Game/0x007A0520_EffectsManager_RemoveAreaOfEffect.cpp
// FUNCTION: 0x007A0230
int EffectsManager::ApplyAreaOfEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    CCArea *area;
    unsigned int ownerId = holder->Get();
    CGameObject *owner = g_clientExoApp->GetGameObjectById(ownerId);
    int stationary = 1;
    Math::Vector4f position;
    Math::Vector4f orientation;
    if (effect != 0 && owner != 0)
    {
        area = owner->AsArea();
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        orientation.x = 0.0f;
        orientation.y = 0.0f;
        orientation.z = 0.0f;
        if (area != 0)
        {
            position.v = effect->GetVector(0)->simd;
            orientation.v = effect->GetVector(1)->simd;
        }
        else
        {
            CCObject *object = owner->AsObject();
            if (object != 0)
            {
                stationary = 0;
                area = object->GetArea();
                position.v = object->position.v;
                orientation.v = object->orientation.v;
            }
        }
        const unsigned instanceId = effect->aoeObjectId;
        if (instanceId != 0xffffffffu)
        {
            if (area != 0)
            {
                StartEffectVisual(holder, effect, &position);
                unsigned areaOfEffectId = effect->aoeObjectId;
                CCAreaOfEffectObject *found = g_clientExoApp->GetAreaOfEffectObjectById(areaOfEffectId);
                if (found != 0 && found->attachedToId == -1)
                {
                    found->AttachToObject(ownerId);
                }
            }
            return 3;
        }
        if (area != 0)
        {
            StartEffectVisual(holder, effect, &position);
            CCAreaOfEffectObject *aoe = new CCAreaOfEffectObject(instanceId);
            aoe->SetCreatorId(effect->creatorId);
            int areaId = effect->GetInteger(0);
            aoe->stationary = stationary;
            aoe->SetAreaEffectId(areaId);
            int abilityId = effect->abilityId;
            aoe->abilityId = abilityId;
            {
                ECBase::ECString eventScript(*effect->GetString(0));
                if (!eventScript.empty())
                {
                    aoe->SetEventScript(effect->GetString(0));
                }
                aoe->AttachToObject(ownerId);
                int notify = holder->notify;
                int eventWasEnabled = aoe->IsEventEnabled(ScriptConst::EVENT_TYPE_ENTER);
                aoe->SetEventEnabled(ScriptConst::EVENT_TYPE_ENTER, notify);
                aoe->SetOrientation(&orientation);
                aoe->SetLocation(area, &position, 0);
                aoe->SetEventEnabled(ScriptConst::EVENT_TYPE_ENTER, eventWasEnabled);
                int effectId = effect->id;
                aoe->effectId = effectId;
                effect->SetObject(0, aoe->CGameObject_data.Get());
                effect->aoeObjectId = aoe->CGameObject_data.Get();
                unsigned creatorId = effect->creatorId;
                CGameObject *creator = g_clientExoApp->GetGameObjectById(creatorId);
                if (creator != 0 && creator->AsObject() == 0)
                {
                    aoe->SetCreatorId(0xffffffff);
                }
            }
            return 0;
        }
        return (holder->notify == 0) ? 3 : 1;
    }
    return 1;
}

// FUNCTION: 0x007A0520
int EffectsManager::RemoveAreaOfEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    unsigned int id = holder->Get();
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0 && effect != 0)
    {
        CGameObject *target = g_clientExoApp->GetGameObjectById(effect->aoeObjectId);
        if (target != 0)
        {
            CCAreaOfEffectObject *inner = target->AsAreaOfEffectObject();
            if (inner != 0)
            {
                inner->effectId = -1;
                inner->ForScript_DestroyObject(0);
            }
        }
        effect->aoeObjectId = -1;
        effect->SetObject(0, -1);
        RemoveVisualEffect(holder, effect);
    }
    return 1;
}

// From src/Game/0x007A05B0_EffectsManager_ApplyParalyze.cpp
// FUNCTION: 0x007A05B0
int EffectsManager::ApplyParalyze(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    effect->flags = ScriptConst::EFFECT_FLAG_DISABLE_MOVEMENT | ScriptConst::EFFECT_FLAG_DISABLE_TURNING |
                    ScriptConst::EFFECT_FLAG_DISABLE_COMBAT | ScriptConst::EFFECT_FLAG_DISABLE_TALENTS |
                    ScriptConst::EFFECT_FLAG_DISABLE_SPELLS | ScriptConst::EFFECT_FLAG_DISABLE_SKILLS |
                    ScriptConst::EFFECT_FLAG_DISABLE_ITEMS | ScriptConst::EFFECT_FLAG_DISABLE_INPUT;
    effect->animationPriority = 0x3e6;
    StartEffectVisual(holder, effect, 0);
    holder->QueueEffectAnimation(effect);
    return 0;
}

// From src/Game/0x007A05F0_EffectsManager_RemoveParalyze.cpp
// FUNCTION: 0x007A05F0
int EffectsManager::RemoveParalyze(SEffectsHolder *holder, CGameEffect *effect)
{
    RemoveVisualEffect(holder, effect);
    return 1;
}

// From src/Game/0x007A0610_EffectsManager_ApplyMovementRate.cpp
// FUNCTION: 0x007A0610
int EffectsManager::ApplyMovementRate(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    float multiplier = effect->engineParams.GetFloat(1);
    int id = effect->id;
    multiplier = GetEffectFloatProduct(holder, 9, multiplier, id);
    id = effect->id;
    multiplier = GetEffectFloatProduct(holder, 11, multiplier, id);
    holder->SetMovementSpeedMultiplier(multiplier);
    return 0;
}

// From src/Game/0x007A0690_EffectsManager_RemoveMovementRate.cpp
// FUNCTION: 0x007A0690
int EffectsManager::RemoveMovementRate(SEffectsHolder *holder, CGameEffect *effect)
{
    int excludedId = -1;
    if (effect != 0)
    {
        excludedId = effect->id;
    }
    float multiplier = GetEffectFloatProduct(holder, 9, 1.0f, excludedId);
    multiplier = GetEffectFloatProduct(holder, 11, multiplier, excludedId);
    holder->SetMovementSpeedMultiplier(multiplier);
    return 1;
}

// FUNCTION: 0x007A06F0
int EffectsManager::ApplyAlpha(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    float alpha = effect->engineParams.GetFloat(1);
    int id = effect->id;
    alpha = GetEffectFloatProduct(holder, EffectTypeAlpha, alpha, id);
    holder->SetFadeScale(alpha);
    return 0;
}

// From src/Game/0x007A0750_SEffectsHolder_StopAllEffectVisuals.cpp
// FUNCTION: 0x007A0750
void SEffectsHolder::StopAllEffectVisuals()
{
    EffectsManager *mgr = EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr)
    {
        EffectMatcher matcher;
        EffectMatcherVector filter(matcher, &EffectMatcherVector::InvalidWordIs, 0, false);
        mgr->ForEachMatchingEffect(this, &filter, &EffectsManager::RemoveVisualEffectKeep);
    }
}

// From src/Game/0x007A07F0_SEffectsHolder_StopEffectVisualsMatching.cpp
// FUNCTION: 0x007A07F0
void SEffectsHolder::StopEffectVisualsMatching(EffectMatcherVector *filter)
{
    EffectsManager *mgr = EffectsManager::Get();
    // VC8 merges the two compiler barriers while keeping this in ESI across
    // Get().
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr != 0)
    {
        filter->push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
        mgr->ForEachMatchingEffect(this, filter, &EffectsManager::RemoveVisualEffectKeep);
    }
}

// From src/Game/0x007A0840_EffectsManager_RaiseRemoveEffect.cpp
// FUNCTION: 0x007A0840
void EffectsManager::RaiseRemoveEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (holder->notify)
        {
            CScriptEvent *event = new CScriptEvent();
            event->type = ScriptConst::EVENT_TYPE_REMOVE_EFFECT;
            event->SetEffect(0, effect);
            holder->RunEffectEventScript(event);
        }
        RemoveVisualEffect(holder, effect);
    }
}

// From src/Game/0x007A08E0_EffectsManager_RemoveEffect.cpp
// FUNCTION: 0x007A08E0
int EffectsManager::RemoveEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        unsigned type = effect->effectType;
        if (effect->engineParams.GetFlag(3))
        {
            GameModeController *mode = g_clientExoApp->gameModeController;
            CameraControllerExplore *camera = mode->cameraController;
            camera->SetObjectFollowed(holder->Get(), false);
        }
        if (type > 0 && type < EffectHandlerCount && removeHandlers[type])
            return (this->*removeHandlers[type])(holder, effect);

        RaiseRemoveEffect(holder, effect);
        holder->SEffectsHolder_OnSyncEffectRemoved(effect);
        if (effect->effectType == EffectTypeSimulateDeath && !holder->HasTopDeathEffect(false) &&
            !holder->HasSimulateDeath(false))
        {
            holder->SEffectsHolder_OnRevive();
        }
        if (type == EffectTypeAbilityUpkeep)
        {
            EffectList *list = holder->GetEffectList();
            if (list)
            {
                ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
                float sum = 0.0f;
                CGameEffect **first = effects.RawFirst();
                const unsigned count = effects.InlineSize();
                unsigned i = 0;
                _ReadWriteBarrier();
                for (; i < count; ++i)
                {
                    const unsigned available = first ? effects.RawLast() - first : 0;
                    CGameEffect *const &other = i < available ? first[i] : ECBase::ECDynArray<CGameEffect *>::s_default;
                    if (other && other->effectType == EffectTypeAbilityUpkeep && other->id != effect->id)
                    {
                        sum = other->GetFloat(0) + sum;
                        first = effects.RawFirst();
                    }
                }
                holder->SEffectsHolder_SetAbilityUpkeepCost(sum);
            }
        }
    }
    return 1;
}

// From src/Game/0x007A0A90_EffectsManager_EndEffect.cpp
// FUNCTION: 0x007A0A90
int EffectsManager::EndEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0 && effect->invalid == 0)
    {
        effect->SetInvalidWord(1);
        int result = RemoveEffect(holder, effect);
        if (result == 1)
        {
            holder->MarkEffectsDirty();
            if (holder->immediate != 0)
            {
                return 1;
            }
        }
        else
        {
            effect->SetInvalidWord(0);
        }
    }
    return 3;
}

// From src/Game/0x007A0AF0_EffectsManager_EndMatchingEffects.cpp
// FUNCTION: 0x007A0AF0
void EffectsManager::EndMatchingEffects(SEffectsHolder *holder, EffectMatcherVector *filter)
{
    ForEachMatchingEffect(holder, filter, &EffectsManager::EndEffect);
}

// From src/Game/0x007A0B10_EffectsManager_AgeEffect.cpp
// FUNCTION: 0x007A0B10
int EffectsManager::AgeEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 3;
    }
    if (effect->invalid == 1)
    {
        return 1;
    }
    if (!effect->started)
    {
        if (effect->engineParams.GetInteger(2) == 0)
            effect->started = 1;
        else if (!IsVisualUnstarted(holder, effect))
        {
            unsigned char held = IsHeldOrNonVisualEffect(effect);
            FitDurationToVisual(holder, effect, held);
            effect->started = 1;
        }
    }
    if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY && effect->started)
    {
        ObjectTimer *timer = holder->GetObjectTimer();
        if (timer != 0 && effect->started)
        {
            effect->AddElapsed(timer->deltaMilliseconds);
        }
        if (effect->duration - effect->elapsed <= 0)
        {
            EndEffect(holder, effect);
        }
    }
    if (effect->effectType == EffectTypeInteractiveMarker)
    {
        int gameMode = g_clientExoApp->GetGameMode();
        bool markersEnabled = g_ClientOptions->lootShimmer.Get();
        if (!markersEnabled || gameMode == ScriptConst::GM_CUTSCENE || gameMode == ScriptConst::GM_DIALOG)
        {
            RemoveVisualEffect(holder, effect);
        }
        else
        {
            ApplyVisualEffect(holder, effect);
        }
    }
    if (effect->invalid != 1)
    {
        if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT && effect->started)
        {
            return 1;
        }
        return 3;
    }
    return 1;
}

// From src/Game/0x007A0C20_EffectsManager_RemoveEffectAndDrop.cpp
// FUNCTION: 0x007A0C20
int EffectsManager::RemoveEffectAndDrop(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        EndEffect(holder, effect);
        holder->MarkEffectsDirty();
        return 1;
    }
    return 3;
}

// From src/Game/0x007A0C50_EffectsManager_RemoveEffectKeep.cpp
// FUNCTION: 0x007A0C50
int EffectsManager::RemoveEffectKeep(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect != 0)
    {
        if (RemoveEffect(holder, effect) == 1)
        {
            holder->MarkEffectsDirty();
        }
    }
    return 3;
}

// From src/Game/0x007A0C90_EffectsHolder_RemoveMatchingEffects.cpp
// FUNCTION: 0x007A0C90
void EffectsHolder::RemoveMatchingEffects(EffectMatcherVector *matcherVector, bool includeProtected)
{
    EffectsManager *mgr = EffectsManager::Get();
    if (this)
    {
        _ReadWriteBarrier();
    }
    else
    {
        _ReadWriteBarrier();
    }
    if (mgr)
    {
        if (!includeProtected)
        {
            matcherVector->push_back(
                EffectMatcher(&EffectMatcherVector::DurationTypeIs, ScriptConst::EFFECT_DURATION_TYPE_DEATH, true));
            matcherVector->push_back(EffectMatcher(&EffectMatcherVector::DurationTypeIs, 5, true));
            matcherVector->push_back(EffectMatcher(&EffectMatcherVector::DurationTypeIs, 4, true));
        }
        mgr->EndMatchingEffects(static_cast<SEffectsHolder *>(this), matcherVector);
    }
}

// From src/Game/0x007A0D30_SEffectsHolder_RemoveDeathEffects.cpp
// FUNCTION: 0x007A0D30
void SEffectsHolder::RemoveDeathEffects()
{
    EffectMatcher matcher;
    EffectMatcherVector matchers(matcher, &EffectMatcherVector::DurationTypeIs, ScriptConst::EFFECT_DURATION_TYPE_DEATH,
                                 false);
    RemoveMatchingEffects(&matchers, true);
}

// From src/Game/0x007A0DC0_EffectsHolder_RemoveSyncEffects.cpp
// FUNCTION: 0x007A0DC0
void EffectsHolder::RemoveSyncEffects()
{
    EffectMatcherVector filter(&EffectMatcherVector::IsSync, 0, false);
    RemoveMatchingEffects(&filter, false);
}

// FUNCTION: 0x007A0E30
int EffectsManager::ApplyEffect(SEffectsHolder *holder, CGameEffect *effect)
{
    if (!effect)
        return 1;
    if (effect->invalid)
        return 3;
    unsigned type = effect->effectType;
    if (type == ScriptConst::EFFECT_TYPE_INVALID)
    {
        effect->SetInvalidWord(1);
        return 3;
    }

    unsigned char follow = 0;
    g_rules->GetBool(0x88, type, 0xb996f185, &follow);
    if (follow)
    {
        GameModeController *mode = g_clientExoApp->gameModeController;
        CameraControllerExplore *camera = mode->cameraController;
        camera->SetObjectFollowed(holder->Get(), true);
        effect->engineParams.SetFlag(3, 1);
    }
    if (type > 0 && type < EffectHandlerCount && applyHandlers[type])
    {
        if (holder->IsActive())
            return (this->*applyHandlers[type])(holder, effect);
        return 0;
    }

    if (effect->IsSync())
    {
        int ability = effect->abilityId;
        EffectList *list = holder->GetEffectList();
        CGameEffect *top;
        if (list && (top = list->GetTopAnimationEffect()) &&
            top->GetAnimationPriority() >= effect->GetAnimationPriority())
        {
            effect->SetInvalidWord(1);
            unsigned creatorId = effect->creatorId;
            CCObject *creator = g_clientExoApp->GetObjectById(creatorId);
            if (creator)
            {
                EffectMatcherVector filters(&EffectMatcherVector::AbilityIs, ability, false);
                filters.push_back(EffectMatcher(&EffectMatcherVector::CreatorIs, effect->creatorId, false));
                creator->RemoveMatchingEffects(&filters, false);
            }
        }

        C2DASource *table;
        float syncDistance;
        if (!effect->invalid && (table = g_rules->gdaStore->FindTable(0x65)) &&
            table->GetFloatByRowId(ability, 0x909085da, &syncDistance))
        {
            CClientExoApp *app = g_clientExoApp;
            CCObject *first = app->GetObjectById(holder->Get());
            app = g_clientExoApp;
            CCObject *second = app->GetObjectById(holder->SyncPartner(effect));
            if (first && second)
            {
                float actual = Math::Vector4f::Distance(first->position, second->position);
                if (actual > syncDistance + 1.0)
                {
                    effect->SetInvalidWord(1);
                    EffectMatcherVector filters(&EffectMatcherVector::AbilityIs, ability, false);
                    filters.push_back(EffectMatcher(&EffectMatcherVector::CreatorIs, effect->creatorId, false));
                    second->RemoveMatchingEffects(&filters, false);
                }
            }
        }
    }

    int invalid = effect->invalid;
    if (!invalid)
    {
        RaiseApplyEffect(holder, effect);
        if (type == EffectTypeAbilityUpkeep)
        {
            float initial = effect->GetFloat(0);
            EffectList *list = holder->GetEffectList();
            if (list)
            {
                ECBase::ECDynArray<CGameEffect *> effects(list->GetEffects());
                float total = initial;
                unsigned count = effects.size();
                for (unsigned index = 0; index < count; ++index)
                {
                    CGameEffect *other = *effects.At(index);
                    if (count)
                        _ReadWriteBarrier();
                    else
                        _ReadWriteBarrier();
                    if (other && other->effectType == EffectTypeAbilityUpkeep)
                    {
                        int otherId = other->id;
                        if (otherId != effect->id)
                            total += other->GetFloat(0);
                    }
                }
                holder->SEffectsHolder_SetAbilityUpkeepCost(total);
            }
        }
    }

    if (effect->GetAnimationPriority() > 0)
    {
        AnimBase *anim = holder->GetAnimation();
        if (anim)
        {
            unsigned id = effect->GetAnimation();
            if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_INSTANT)
            {
                unsigned currentType = effect->effectType;
                if (!holder->HasEffectOfType(currentType))
                {
                    effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY;
                    effect->duration = anim->GetNodeLengthById(id);
                }
                else
                {
                    effect->SetInvalidWord(1);
                }
            }
            else if (effect->durationType == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
            {
                int end = effect->duration;
                if (!anim->IsAnimationLooping(id))
                    end += anim->GetNodeLengthById(id);
                effect->duration = end;
            }
        }
    }
    if (effect->invalid)
        return 3;
    if (effect->effectType == EffectTypeSimulateDeath && !holder->HasTopDeathEffect(false) &&
        !holder->HasSimulateDeath(false))
        holder->SEffectsHolder_OnDeath();
    holder->QueueEffectAnimation(effect);
    if (EffectsHolder::TryStartEffectAnimation(holder, effect) && holder->notify)
        holder->SEffectsHolder_OnSyncEffectApplied(effect);
    return 0;
}

// From src/Game/0x007A12E0_EffectsManager_ApplyDeathEffectHandler.cpp
// FUNCTION: 0x007A12E0
int EffectsManager::ApplyDeathEffectHandler(SEffectsHolder *holder, CGameEffect *effect)
{
    if (effect == 0)
    {
        return 1;
    }
    effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_DEATH;
    effect->animationPriority = 999;
    const unsigned int row = effect->GetInteger(0);
    const bool unsync = effect->GetInteger(1) == 0;
    effect->animation = GdaTables::GetDeathAnimation(row, unsync, false);
    if (unsync)
    {
        effect->engineParams.SetInteger(3, 1);
    }
    RaiseApplyEffect(holder, effect);
    if (effect->invalid != 0)
    {
        return 1;
    }
    EffectMatcherVector filter(&EffectMatcherVector::DurationTypeIs, 5, false);
    filter.push_back(EffectMatcher(&EffectMatcherVector::TypeIs, EffectTypeVisual, false));
    filter.push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
    ForEachMatchingEffect(holder, &filter, &EffectsManager::RemoveEffectKeep);
    holder->QueueEffectAnimation(effect);
    return 0;
}

// From src/Game/0x007A1410_EffectsManager_RemoveDeathEffectHandler.cpp
// FUNCTION: 0x007A1410
int EffectsManager::RemoveDeathEffectHandler(SEffectsHolder *holder, CGameEffect *effect)
{
    RaiseRemoveEffect(holder, effect);
    EffectMatcher matcher;
    EffectMatcherVector matchers(matcher, &EffectMatcherVector::DurationTypeIs, 5, false);
    matchers.push_back(EffectMatcher(&EffectMatcherVector::TypeIs, EffectTypeVisual, false));
    matchers.push_back(EffectMatcher(&EffectMatcherVector::InvalidWordIs, 0, false));
    ForEachMatchingEffect(holder, &matchers, &EffectsManager::ApplyEffect);
    return 1;
}

// From src/Game/0x007A1500_EffectsManager_Update.cpp
// FUNCTION: 0x007A1500
void EffectsManager::Update(SEffectsHolder *holder)
{
    EffectMatcherVector matcher(0);
    ForEachMatchingEffect(holder, &matcher, &EffectsManager::AgeEffect);
}

// From src/Game/0x007A1570_EffectsManager_RemoveAllEffectsAndDrop.cpp
// FUNCTION: 0x007A1570
void EffectsManager::RemoveAllEffectsAndDrop(SEffectsHolder *holder)
{
    EffectMatcherVector matches(0);
    ForEachMatchingEffect(holder, &matches, &EffectsManager::RemoveEffectAndDrop);
}

// From src/Game/0x007A15E0_EffectsManager_RemoveAllEffectsKeep.cpp
// FUNCTION: 0x007A15E0
void EffectsManager::RemoveAllEffectsKeep(SEffectsHolder *holder)
{
    EffectMatcherVector matches(0);
    ForEachMatchingEffect(holder, &matches, &EffectsManager::RemoveEffectKeep);
}

// From src/Game/0x007A1650_EffectsManager_ApplyAllEffects.cpp
// FUNCTION: 0x007A1650
void EffectsManager::ApplyAllEffects(SEffectsHolder *holder)
{
    EffectMatcherVector first(0);
    {
        EffectMatcherVector second(0);
        ForEachMatchingEffect(holder, &second, &EffectsManager::ApplyEffect);
    }
    holder->MarkEffectsDirty();
}

// From src/Game/0x007A16F0_SEffectsHolder_RemoveAllEffectsAndDropQuiet.cpp
// FUNCTION: 0x007A16F0
void SEffectsHolder::RemoveAllEffectsAndDropQuiet()
{
    EffectsManager *mgr = EffectsManager::Get();
    if (mgr != 0)
    {
        notify = 0;
        mgr->RemoveAllEffectsAndDrop(this);
        notify = 1;
    }
}

// From src/Game/0x007A1710_SEffectsHolder_RemoveAllEffects.cpp
// FUNCTION: 0x007A1710
void SEffectsHolder::RemoveAllEffects()
{
    EffectsManager *mgr = EffectsManager::Get();
    if (mgr != 0)
    {
        immediate = 1;
        notify = 0;
        mgr->RemoveAllEffectsKeep(this);
        notify = 1;
        immediate = 0;
    }
}

// From src/Game/0x007A1740_SEffectsHolder_RemoveEffectById.cpp
// FUNCTION: 0x007A1740
void SEffectsHolder::RemoveEffectById(int effectId)
{
    EffectMatcher matcher;
    EffectMatcherVector matchers(matcher, &EffectMatcherVector::IdIs, effectId, false);
    RemoveMatchingEffects(&matchers, false);
}

// From src/Game/0x007A17D0_SEffectsHolder_ApplyAllEffects.cpp
// FUNCTION: 0x007A17D0
void SEffectsHolder::ApplyAllEffects(unsigned char sendNotifications)
{
    EffectsManager *mgr = EffectsManager::Get();
    if (mgr != 0)
    {
        notify = sendNotifications;
        mgr->ApplyAllEffects(this);
        notify = 1;
    }
}

// From src/Game/0x007A1800_SEffectsHolder_UpdateEffects.cpp
// FUNCTION: 0x007A1800
void SEffectsHolder::UpdateEffects()
{
    EffectsManager *mgr = EffectsManager::Get();
    if (mgr)
    {
        mgr->Update(this);
    }
}

// Folded at 0x00A21F90.
int EffectsManager::ApplyEffectType1(SEffectsHolder *, CGameEffect *)
{
    return 0;
}

// Both removal handlers fold to 0x007421D0.
int EffectsManager::RemoveEffectType1(SEffectsHolder *, CGameEffect *)
{
    return 1;
}

int EffectsManager::RemoveCameraShake(SEffectsHolder *, CGameEffect *)
{
    return 1;
}

// FUNCTION: 0x007A1820
void EffectsManager::InitHandlerTables()
{
    applyHandlers = new Handler[EffectHandlerCount];
    removeHandlers = new Handler[EffectHandlerCount];
    for (int i = 0; i < EffectHandlerCount; ++i)
    {
        applyHandlers[i] = 0;
        removeHandlers[i] = 0;
    }
    applyHandlers[1] = &EffectsManager::ApplyEffectType1;
    removeHandlers[1] = &EffectsManager::RemoveEffectType1;
    applyHandlers[EffectTypeInteractiveMarker] = &EffectsManager::ApplyInteractiveMarker;
    removeHandlers[EffectTypeInteractiveMarker] = &EffectsManager::RemoveInteractiveMarker;
    applyHandlers[EffectTypeVisual] = &EffectsManager::ApplyVisualEffect;
    removeHandlers[EffectTypeVisual] = &EffectsManager::RemoveVisualEffect;
    applyHandlers[EffectTypeAreaOfEffect] = &EffectsManager::ApplyAreaOfEffect;
    removeHandlers[EffectTypeAreaOfEffect] = &EffectsManager::RemoveAreaOfEffect;
    applyHandlers[EffectTypeCameraShake] = &EffectsManager::ApplyCameraShake;
    removeHandlers[EffectTypeCameraShake] = &EffectsManager::RemoveCameraShake;
    applyHandlers[EffectTypeDeath] = &EffectsManager::ApplyDeathEffectHandler;
    removeHandlers[EffectTypeDeath] = &EffectsManager::RemoveDeathEffectHandler;
    applyHandlers[EffectTypeParalyze] = &EffectsManager::ApplyParalyze;
    removeHandlers[EffectTypeParalyze] = &EffectsManager::RemoveParalyze;
    applyHandlers[9] = &EffectsManager::ApplyMovementRate;
    removeHandlers[9] = &EffectsManager::RemoveMovementRate;
    applyHandlers[11] = &EffectsManager::ApplyMovementRate;
    removeHandlers[11] = &EffectsManager::RemoveMovementRate;
    applyHandlers[EffectTypeAlpha] = &EffectsManager::ApplyAlpha;
    removeHandlers[EffectTypeAlpha] = &EffectsManager::RemoveAlpha;
}

// From src/Game/0x007A1920_EffectsManager_AddEffect.cpp
// FUNCTION: 0x007A1920
int EffectsManager::AddEffect(SEffectsHolder *holder, CGameEffect **effectRef)
{
    EffectList *list;
    int invalid;
    if (*effectRef != 0)
    {
        invalid = (*effectRef)->invalid;
        list = holder->GetEffectList();
        if (list != 0)
        {
            int durationType = (*effectRef)->durationType;
            if (durationType == ScriptConst::EFFECT_DURATION_TYPE_DEATH)
            {
                ECBase::ECDynArray<CGameEffect *> matches(0);
                list->CollectMatchingEffects(&matches, 0, 0, -1, 0, -1, ScriptConst::EFFECT_DURATION_TYPE_DEATH);
                if (matches.InlineSize() > 0)
                {
                    invalid = 1;
                }
            }
            if (invalid == 0)
            {
                if (ApplyEffect(holder, *effectRef) != 1)
                    goto add;
            }
            else if (invalid != 1)
                goto add;
            (*effectRef)->SetInvalidWord(1);
        add:
            list->AddEffect(*effectRef);
            holder->MarkEffectsDirty();
        }
    }
    return 0;
}

// From src/Game/0x007A1A20_SEffectsHolder_AddEffect.cpp
// FUNCTION: 0x007A1A20
int SEffectsHolder::AddEffect(CGameEffect *effect)
{
    EffectsManager *mgr = EffectsManager::Get();
    if (mgr != 0)
    {
        return mgr->AddEffect(this, &effect);
    }
    return 0;
}

bool EffectsManager::s_staticsInitialized;

// From src/Game/0x007A1A40_SEffectsHolder_ApplyDeathEffect.cpp
// FUNCTION: 0x007A1A40
void SEffectsHolder::ApplyDeathEffect()
{
    CGameEffect *effect = new CGameEffect(EffectTypeDeath);
    unsigned int creator = this->Get();
    effect->SetCreator(creator);
    effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_DEATH;
    effect->SetInteger(0, 1);
    AddEffect(effect);
}

// The effects table's no-op slots share the exe's empty bodies (0x005BDCF0 no arguments, 0x00455850 one argument).
void SEffectsHolder::MarkEffectsDirty()
{
}

void SEffectsHolder::SetMovementSpeedMultiplier(float)
{
}

void SEffectsHolder::SEffectsHolder_OnSyncEffectApplied(CGameEffect *)
{
}

void SEffectsHolder::SEffectsHolder_OnSyncEffectRemoved(CGameEffect *)
{
}

void SEffectsHolder::SEffectsHolder_OnDeath()
{
}

void SEffectsHolder::SEffectsHolder_OnRevive()
{
}

void SEffectsHolder::SEffectsHolder_SetAbilityUpkeepCost(float)
{
}

// the exe folds this trivial body with Stub::ReturnMinusOne_Arg1 (0x00401E40)
int SEffectsHolder::CreateVisualForEffect(CGameEffect *)
{
    return -1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool SEffectsHolder::IsActive()
{
    return true;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SEffectsHolder::RemoveVfx(int, bool)
{
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
AnimBase *SEffectsHolder::GetAnimation()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::ApplyCameraShake(CGameEffect *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::QueueEffectAnimation(CGameEffect *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SEffectsHolder::SetFadeScale(float)
{
}
