// The original translation unit of the object 0x007A1AE0..0x007ABCB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Math/Vector3f.h"
#include "CSSubActionHandler.h"

#include "AnimBase.h"
#include "Angle.h"
#include "AnimationPlacement.h"
#include "AppearanceCache.h"
#include "CAIEvent.h"
#include "CAppearance.h"
#include "CCArea.h"
#include "CCAreaPathing.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CCPlaceable.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "CSAreaList.h"
#include "CScriptEvent.h"
#include "Combat.h"
#include "Command.h"
#include "DeathblowParams.h"
#include "EclipseGame.h"
#include "EffectList.h"
#include "EffectMatcherVector.h"
#include "FormPackage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Game/ScriptConstants.h"
#include "GameModeController.h"
#include "GameModeDialog.h"
#include "GameModeLoadingData.h"
#include "GdaTables.h"
#include "Geometry.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "ItemMove.h"
#include "Math/Vector3Normalized.h"
#include "MoveUpdateFrame.h"
#include "MovementController.h"
#include "MovementPath.h"
#include "ObjectTimer.h"
#include "OnlineFeatures.h"
#include "Pathfinding/PathEnd.h"
#include "Pathfinding/World.h"
#include "Quaternion.h"
#include "SubActionProgress.h"
#include "SubActions.h"
#include <dao_x87.h>
#include <utility>

#pragma intrinsic(_ReadWriteBarrier)

typedef ECBase::ECDynArray<CCCreature *> CreatureList;

extern template CCCreature *&CreatureList::operator[](unsigned int); // CCParty.cpp, 0x0062F560
// CCObjectCommandQueue.cpp owns the pool operations used here.
extern template bool ChunkPool<SubAction>::Grow(unsigned int);
extern template void ChunkPool<SubAction>::Release(SubAction **);

int __cdecl GetAbilityType(unsigned int ability, int hint);

extern CRules *g_rules;
extern AppearanceCache g_appearanceCache;
extern const float DAT_00B21168;
extern const float DAT_00B596AC;

float CSSubActionHandler::s_blockerProbeStepMax = 0.25f;
float CSSubActionHandler::s_flyMaxDistance = 30.0f;
int CSSubActionHandler::s_standingLimitMs = 1000;

static inline Math::Vector4f operator-(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f r;
    r.v = _mm_sub_ps(a.v, b.v);
    return r;
}

static inline Math::Vector4f NormalizeSwingVec4(const Math::Vector4f &v)
{
    Math::Vector4f r;
    Vector3::Normalized(&r, &v);
    return r;
}

// Same original TU (0x007A1AE0):
// InteractWithObject and ExecuteEffect rely on VC8 seeing that RemainingMs preserves EDX,
// which VC8 only tracks for non-inline functions in the same TU.
// FUNCTION: 0x007A1AE0
int CSSubActionHandler::RemainingMs(SubAction *self)
{
    if (self != 0 && self->durationMs > 0)
    {
        return self->durationMs - self->elapsedMs;
    }
    return 0;
}

// FUNCTION: 0x007A1B00
int CSSubActionHandler::AddMoveToLocationSubAction(CCObject *object, Math::Vector4f *position, int flag, float value,
                                                   int a, int b)
{
    if (object != 0)
    {
        CDataArrays *p = new CDataArrays();
        p->SetFlag(1, flag);
        p->SetFloat(0, value);
        p->SetVector(0, position);
        object->AddSubAction(0xe, p, b, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A1BD0
int CSSubActionHandler::AddApproachRangedSubAction(CGameObject *owner, unsigned int targetId, int flag1, float f0,
                                                   float f1, int unused, int front)
{
    CCObject *self = owner->GetCreature();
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

// FUNCTION: 0x007A1CC0
int CSSubActionHandler::AddWaitSubAction(CCObject *owner, int delayMs, int front)
{
    if (owner != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetInteger(0, delayMs);
        (owner)->AddSubAction(0x24, arr, front, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A1D70
int CSSubActionHandler::AddSubAction41(CCObject *owner, unsigned int targetId, float distance, int value, int front)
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

// FUNCTION: 0x007A1E40
int CSSubActionHandler::CommandStep(SubAction *subAction, CCObject *owner)
{
    int idx = subAction->data->GetInteger(0);
    ActionHandler fn = commandSteps[idx];
    if (fn != 0)
    {
        (this->*fn)(subAction, owner);
    }
    return 1;
}

// FUNCTION: 0x007A1E70
int CSSubActionHandler::WaitForAnimationLength(SubAction *subAction, CCObject *owner)
{
    int flag = subAction->data->GetFlag(0);
    unsigned short id = subAction->data->GetInteger(0);
    if (flag == 0)
    {
        subAction->data->SetFlag(flag, 1);
        subAction->durationMs = owner->AnimationLength(id);
        return 0;
    }
    return (subAction->durationMs - subAction->elapsedMs) <= 0;
}

// FUNCTION: 0x007A1ED0
int CSSubActionHandler::SwitchWeaponSet(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature != 0)
    {
        int value = subAction->data->GetInteger(0);
        creature->ForScript_SwitchWeaponSet(value);
        return 1;
    }
    return -3;
}

// FUNCTION: 0x007A1F10
int CSSubActionHandler::ForceFollowObject(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    unsigned int targetId = arrays->GetObject(0);
    float fVal = arrays->GetFloat(0);
    arrays->GetFloat(2);
    int value = arrays->GetInteger(0);
    int delayMs = arrays->GetInteger(1);
    if (owner == 0)
    {
        return -1;
    }
    AddSubAction41(owner, targetId, fVal, value, 1);
    AddWaitSubAction(owner, delayMs, 1);
    AddApproachRangedSubAction(owner, targetId, 1, 0.0f, 0.0f, 0, 0);
    return 0;
}

// FUNCTION: 0x007A1FC0
int CSSubActionHandler::SpeakString(SubAction *subAction, CCObject *owner)
{
    ECBase::ECString text;
    CDataArrays *arrays = subAction->data;
    text = *arrays->GetString(0);
    arrays->GetInteger(0);
    CCCreature *r = owner->GetCreature();
    if (r == 0)
    {
        return -1;
    }
    return 1;
}

// FUNCTION: 0x007A2080
int CSSubActionHandler::SpeakStrref(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    arrays->GetInteger(0);
    arrays->GetInteger(1);
    return owner->GetCreature() != 0 ? 1 : -1;
}

// FUNCTION: 0x007A20C0
int CSSubActionHandler::Wait(SubAction *subAction, CCObject *owner)
{
    int v = subAction->data->GetInteger(0);
    if (subAction->durationMs == 0)
    {
        subAction->durationMs = v;
    }
    if (owner != 0)
    {
        if (owner->ForScript_IsDead() != 1)
        {
            int remaining = RemainingMs(subAction);
            return remaining <= 0;
        }
    }
    return -1;
}

// FUNCTION: 0x007A2110
int CSSubActionHandler::ApplyOrRemoveAnimationTree(SubAction *subAction, CCObject *owner)
{
    bool abStack[4];
    CCCreature *creature = owner->GetCreature();
    int kind;
    if (creature == 0)
    {
        return -1;
    }
    ECBase::ECString name(*subAction->data->GetString(0));
    kind = subAction->data->GetInteger(1);
    bool remove = subAction->data->GetFlag(0) == 1;
    CDataArrays *arrays = subAction->data;
    abStack[0] = arrays->GetFlag(1) == 1;
    if (!remove)
    {
        creature->ApplyAnimationTree(kind, &name, abStack[0]);
    }
    else
    {
        creature->RemoveTemporaryAnimationTrees();
    }
    return 1;
}

// FUNCTION: 0x007A2210
bool CSSubActionHandler::ApproachTimedOut(CCCreature *creature, CDataArrays *data)
{
    if (data->GetFloat(5) > 0.0f)
    {
        if (creature->UpdateApproachTimeout())
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007A2240
bool CSSubActionHandler::HasCreatureAndSubAction(CCCreature *creature, SubAction *subAction)
{
    if (creature == 0)
        return false;
    return subAction != 0 ? true : false;
}

// FUNCTION: 0x007A2260
bool CSSubActionHandler::HasData(CDataArrays *data, CCCreature *creature)
{
    return data ? true : false;
}

// FUNCTION: 0x007A2270
void CSSubActionHandler::ClampRangeFloats(CDataArrays *data)
{
    float outerRange = data->GetFloat(0);
    float innerRange = data->GetFloat(1);
    if (outerRange < 0.0f)
    {
        outerRange = 0.0f;
        data->SetFloat(0, 0.0f);
    }
    if (innerRange < 0.0f)
    {
        innerRange = 0.0f;
        data->SetFloat(1, innerRange);
    }
    if (innerRange > outerRange)
    {
        data->SetFloat(0, innerRange);
    }
}

// FUNCTION: 0x007A2300
inline CSubActionController::~CSubActionController()
{
}

// FUNCTION: 0x007A2330 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::const_iterator::_Inc
// FUNCTION: 0x007A23A0
inline __declspec(noinline) int MovementController::HasAlternatePath()
{
    if (alternateInUse && alternatePath != 0)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007A23C0
void MovementController::SetDesiredDirection(Math::Vector4f *vector)
{
    Math::Vector4f tmp;
    movementDirection.v = Vector3::Normalized(&tmp, vector)->v;
}

// FUNCTION: 0x007A23F0
inline AnimationPlacement::AnimationPlacement() : hasTargetYaw(false), hasTargetPosition(false), pos(0.0f, 0.0f, 0.0f)
{
    resetSyncRate = 0;
    targetYaw = 0.0f;
    rootMotionDurationFraction = 1.0f;
}

// FUNCTION: 0x007A2410
int CSSubActionHandler::AimWait(SubAction *subAction, CCObject *owner)
{
    CCCreature *obj = owner->GetCreature();
    if (obj == 0)
    {
        return -3;
    }
    if (subAction->data->GetFlag(0) == 0)
    {
        subAction->durationMs = obj->combatData->aimLoopDuration;
        subAction->data->SetFlag(0, 1);
    }
    if (RemainingMs(subAction) <= 0)
    {
        return 1;
    }
    Math::Vector4f pt, delta, out, result;
    Math::Vector4f facing;
    unsigned int id = subAction->data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    result.x = 0.0f;
    result.y = 0.0f;
    result.z = 0.0f;
    if (target != 0)
    {
        if (target->ForScript_IsDead() != 0)
            return -7;
        if (!Combat::LineOfSight(obj, target, id, 0))
            return -1;
        _mm_store_ps(&pt.x, _mm_sub_ps(_mm_load_ps(&target->position.x), _mm_load_ps(&obj->position.x)));
        result.v = Vector3::Normalized(&delta, &pt)->v;
    }
    else
    {
        CDataArrays *arrays = subAction->data;
        const Vector3f *p = arrays->GetVector(0);
        pt.x = p->x;
        pt.y = p->y;
        pt.z = p->z;
        if (!Combat::LineOfSightToPoint(obj, &pt, 0xffffffff))
            return -1;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&pt.x), _mm_load_ps(&obj->position.x)));
        result.v = Vector3::Normalized(&out, &delta)->v;
    }

    facing.x = obj->orientation.x;
    facing.y = obj->orientation.y;
    facing.z = obj->orientation.z;
    float ang = Vector3::AngleBetweenUnitDegrees(&facing.x, &result.x);
    if (ang > 67.5f)
    {
        return -1;
    }
    return 0;
}

// FUNCTION: 0x007A25C0
int CSSubActionHandler::Equip(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    unsigned int id = arrays->GetObject(0);
    int a = arrays->GetInteger(0);
    int b = arrays->GetInteger(1);
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item == 0)
    {
        return -3;
    }
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -1;
    }
    int dead = creature->IsDead();
    if (dead == 1)
    {
        return -1;
    }
    unsigned char r = creature->Equip(item, a, b);
    return (r != 0) ? 1 : -1;
}

// FUNCTION: 0x007A2650
int CSSubActionHandler::Unequip(SubAction *subAction, CCObject *owner)
{
    unsigned int id = subAction->data->GetObject(0);
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }
    int dead = creature->IsDead();
    if (dead == 1)
    {
        return -3;
    }
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item == 0)
    {
        return -1;
    }
    unsigned char c = creature->Unequip(item).success;
    return (c != 0) * 2 - 1;
}

enum WeaponAnimation
{
    Draw = 100,
    Sheathe = 101,
    DrawOverlay = 108,
    SheatheOverlay = 109,
    DrawFallback = 110,
    SheatheFallback = 111,
    CombatDraw = 177,
    CombatSheathe = 178
};

// FUNCTION: 0x007A26E0
int CSSubActionHandler::DrawOrSheathe(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature)
    {
        bool skipInCombat = subAction->data->GetFlag(0) == 1;
        if (skipInCombat && creature->IsInCombat() == true)
            return 1;

        int requestedAnimation;
        switch (subAction->data->GetInteger(0))
        {
        case 0:
            requestedAnimation = Sheathe;
            break;
        case 1:
            requestedAnimation = Draw;
            break;
        default:
            requestedAnimation = creature->combatData->WeaponsDrawn() ? Sheathe : Draw;
        }

        unsigned char drawn = creature->combatData->WeaponsDrawn();
        bool drawing;
        if (creature->GetAnimation()->GetWeightById(DrawOverlay, 0) > 0.0f)
            drawing = true;
        else
            static_cast<volatile bool &>(drawing) = false;
        bool sheathing = creature->GetAnimation()->GetWeightById(SheatheOverlay, 0) > 0.0f;

        if (requestedAnimation == Draw)
        {
            if (drawn || drawing)
                return 1;
        }
        else if (requestedAnimation == Sheathe)
        {
            if (!drawn || sheathing)
                return 1;
        }
        else
        {
            return 1;
        }

        int animation = requestedAnimation;
        CDataArrays *data = 0;
        const int &combatState = creature->combatData->combatState;
        if (combatState)
        {
            if (requestedAnimation == Draw)
                animation = CombatDraw;
            else if (requestedAnimation == Sheathe)
                animation = CombatSheathe;
        }

        if (creature->HasAnimation(animation))
        {
            data = new CDataArrays;
            data->SetInteger(0, animation);
            data->SetFlag(3, 1);
            creature->AddSubAction(0x25, data, 1, 1, 0);

            data = new CDataArrays;
            data->SetFlag(0, 1);
            owner->AddSubAction(5, data, 0, 1, 0);
        }
        else
        {
            CCCombatData *combatData = creature->combatData;
            bool draw = !drawn;
            combatData->SetWeaponsDrawn(draw, 0);

            int fallback = 0;
            if (animation == Draw)
                fallback = DrawFallback;
            else if (animation == Sheathe)
                fallback = SheatheFallback;

            if (creature->HasAnimation(fallback))
            {
                data = new CDataArrays;
                data->SetInteger(0, fallback);
                data->SetFlag(3, 1);
                creature->AddSubAction(0x25, data, 1, 1, 0);
            }
            else
            {
                creature->SetCombatTrees(draw);
            }
        }
    }
    return 1;
}

// FUNCTION: 0x007A2990
int CSSubActionHandler::GiveItem(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    unsigned int id = arrays->GetObject(0);
    unsigned int gid = arrays->GetObject(1);
    arrays->GetFlag(0);
    CCItem *item = g_clientExoApp->GetItemById(id);
    CGameObject *go = g_clientExoApp->GetGameObjectById(gid);
    if (go != 0)
    {
        if (go->AsObject() != 0 && owner != 0)
        {
            if (owner->ForScript_IsDead() != 1 && item != 0)
            {
                __declspec(align(16)) ItemPossessor *p = go->GetItemContainer();
                if (p != 0)
                {
                    p->MoveItemIn(item);
                }
                return 1;
            }
        }
    }
    return -3;
}

// FUNCTION: 0x007A2A50
int CSSubActionHandler::TakeItem(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    unsigned int id = arrays->GetObject(0);
    arrays->GetFlag(0);
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (owner != 0)
    {
        if (owner->ForScript_IsDead() != 1 && item != 0)
        {
            ItemPossessor *p = owner->GetItemContainer();
            if (p != 0)
            {
                p->MoveItemIn(item);
            }
            return 1;
        }
    }
    return -3;
}

// FUNCTION: 0x007A2AE0
bool CSSubActionHandler::MoveBlockedByHoldPosition(CCCreature *creature)
{
    unsigned int flags = creature->GetEffectsFlags();
    if ((flags & 1) != 0)
    {
        return true;
    }
    if (creature->GetCurrentCommand() != 0)
    {
        Command *cmd = creature->GetCurrentCommand();
        if (cmd->playerIssued == 0)
        {
            if (creature->isInParty.Get())
            {
                if (creature->GetParty() != 0)
                {
                    if (creature->GetParty()->holdPositions.Get())
                    {
                        if (cmd->RespectsHoldPosition())
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x007A2B60
int CSSubActionHandler::Fly(SubAction *subAction, CCObject *owner)
{
    static float s_flyTurnMaxDistance = 15.0f;
    static float s_flyDefaultEventFraction = 0.7f;
    static float s_flySmallTurnMaxDegrees = 45.0f;
    static float s_flyMediumTurnMaxDegrees = 120.0f;
    CCCreature *creature = owner->GetCreature();
    if (creature)
    {
        Math::Vector4f destination[2];
        Math::Vector4f &goal = destination[0];
        Math::Vector4f &facing = destination[1];
        const Vector3f *v = subAction->data->GetVector(0);
        goal.x = v->x;
        goal.y = v->y;
        goal.z = v->z;
        v = subAction->data->GetVector(1);
        facing.x = v->x;
        facing.y = v->y;
        facing.z = v->z;
        float angle = Vector3::ToAngle(facing);
        Math::Vector4f work = creature->position - goal;
        float zero = 0;
        float distance = sqrt(work.x * work.x + work.y * work.y + zero * zero);
        {
            float sine;
            float cosine;
            float radians = -angle * 0.017453279346227646f;
            DAO_SinCos(radians, &sine, &cosine);
            work.x = sine;
            work.y = cosine;
            work.z = 0.0f;
        }
        float turnAngle = Vector3::SignedAngleBetween(&work.x, &creature->orientation.x);
        if (distance < Math::EPSILON && fabs(turnAngle) < Math::EPSILON)
            return 1;
        if (distance > s_flyMaxDistance)
            return -4;
        CDataArrays *arrays = subAction->data;
        const int walkOverride = arrays->GetFlag(0);
        if (!walkOverride)
        {
            CClientExoApp *app = g_clientExoApp;
            Pathfinding::PathEnd from;
            from.position = creature->position;
            from.direction = creature->orientation;
            from.areaId = creature->areaId;
            Pathfinding::PathEnd to;
            to.position = goal;
            to.direction = facing;
            to.areaId = creature->areaId;
            if (!app->pathfindingWorld->CanWalkStraight(from, to, 1, 1))
                return -4;
        }
        int anim = 0xfc;
        if (distance < s_flyTurnMaxDistance)
        {
            anim = 0xfb;
            if (distance < creature->PersonalSpace())
            {
                if (turnAngle > 0)
                {
                    if (turnAngle < s_flySmallTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x171))
                        {
                            anim = 0x171;
                            angle += 30.0f;
                        }
                    }
                    else if (turnAngle >= s_flySmallTurnMaxDegrees && turnAngle <= s_flyMediumTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x120))
                        {
                            anim = 0x120;
                            angle += 90.0f;
                        }
                    }
                    else if (turnAngle > s_flyMediumTurnMaxDegrees && creature->HasAnimation(0x16f))
                    {
                        anim = 0x16f;
                        angle += 180.0f;
                    }
                }
                else
                {
                    if (turnAngle > -s_flySmallTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x172))
                        {
                            anim = 0x172;
                            angle -= 30.0f;
                        }
                    }
                    else if (turnAngle <= -s_flySmallTurnMaxDegrees && turnAngle >= -s_flyMediumTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x121))
                        {
                            anim = 0x121;
                            angle -= 90.0f;
                        }
                    }
                    else if (turnAngle < -s_flyMediumTurnMaxDegrees && creature->HasAnimation(0x170))
                    {
                        anim = 0x170;
                        angle -= 180.0f;
                    }
                }
            }
        }
        AnimBase::ClipEventsEntry *entry = creature->GetAnimation()->FindNodeByAnimationId(anim);
        if (!entry || entry->GetEventTimeMs(0x23) == -1)
            creature->DisableControllerCollision();
        float fraction = s_flyDefaultEventFraction;
        if (entry)
        {
            int eventMs = entry->GetEventTimeMs(0x24);
            int lengthMs = creature->AnimationLength(anim);
            if (eventMs != -1 && lengthMs > 0)
                fraction = static_cast<float>(eventMs) / lengthMs;
        }
        CDataArrays *data = new CDataArrays;
        data->SetInteger(0, anim);
        data->SetFlag(1, 1);
        data->SetFlag(2, 1);
        data->SetVector(1, &goal);
        data->SetFloat(2, angle);
        data->SetFloat(1, fraction);
        creature->AddSubAction(0x25, data, 0, 1, 0);
        return 1;
    }
    return -1;
}

// FUNCTION: 0x007A3090
unsigned char SubActions::WithinBand(const Math::Vector4f *a, const Math::Vector4f *b, float p3, float p4)
{
    Math::Vector4f d;
    _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&b->x), _mm_load_ps(&a->x)));
    float zero = 0.0f;
    float sum = d.y * d.y + d.x * d.x + zero * zero;
    float s = sqrt(sum);
    double band = 0.05000000074505806;
    double lo = p4 - band;
    if (lo < 0.0)
    {
        lo = 0.0;
    }
    int ok = (lo <= s) ? 1 : 0;
    int res = (s <= p3 + band) ? 1 : 0;
    return res & ok;
}

// FUNCTION: 0x007A3130
void CSSubActionHandler::StoreProgress(SubActionProgress *progress, SubAction *subAction, int result)
{
    if (progress != 0 && subAction != 0)
    {
        if (result == 0)
        {
            progress->SetValue(subAction->GetProgress());
            return;
        }
        if (result == 1)
        {
            progress->SetValue(1.0f);
            return;
        }
        progress->SetValue(0.0f);
    }
}

// FUNCTION: 0x007A3190
int CSSubActionHandler::FilterMoveResult(CCCreature *creature, int result)
{
    if (result == 0 || result == 2)
    {
        if (MoveBlockedByHoldPosition(creature))
        {
            return -8;
        }
    }
    return result;
}

// FUNCTION: 0x007A31C0
Math::Vector4f *CSSubActionHandler::PlainApproachGoal(Math::Vector4f *out, CCArea *area, CCCreature *creature,
                                                      const Math::Vector4f *place, float distance, float minimum)
{
    std::pair<Math::Vector4f, Math::Vector4f> directions;
    Math::Vector4f &away = directions.first;
    Math::Vector4f d;
    d.v = _mm_sub_ps(creature->position.v, place->v);
    d.z = 0.0f;
    Vector3::Normalized(&away, &d);
    float zero = 0.0f;
    float lenSq = d.x * d.x + d.y * d.y + zero * zero;
    float len = sqrtf(lenSq);
    __m128 base = place->v;
    d.x = away.x * distance;
    d.y = away.y * distance;
    d.z = away.z * distance;
    d.v = _mm_add_ps(d.v, base);
    out->x = d.x;
    out->y = d.y;
    out->z = d.z;
    double maxRadius = minimum - distance;
    if (maxRadius < 0.5)
    {
        maxRadius = 0.5;
    }
    float minRadius = 0.0f;
    int found = area->GetSafeLocation(&d, maxRadius, creature->Movement(), 0, out, true, 0, minRadius);
    if (found == 0)
    {
        if (len < distance)
        {
            area->NearestFree(&d, &away, maxRadius, creature->Movement(), 0, out);
            return out;
        }
        if (minimum < len)
        {
            Math::Vector4f &toward = directions.second;
            toward.x = -away.x;
            toward.y = -away.y;
            toward.z = -away.z;
            area->NearestFree(&d, &toward, maxRadius, creature->Movement(), 0, out);
        }
    }
    return out;
}

// FUNCTION: 0x007A3370
void __cdecl CSSubActionHandler::ApplyAnimationPlacement(CCObject *owner, int ms, AnimationPlacement *placement)
{
    if (placement->hasTargetPosition)
    {
        owner->SetRootMotionTargetPosition(placement->pos);
    }
    if (placement->hasTargetYaw)
    {
        owner->SetRootMotionTargetYaw(placement->targetYaw);
        CCCreature *actor = owner->GetCreature();
        if (actor != 0)
        {
            Math::Vector4f facing(0.0f, 0.0f, 0.0f);
            actor->movementController.SetDesiredFacing(&facing.x);
        }
    }
    int endTimeMs = static_cast<int>(placement->rootMotionDurationFraction * ms);
    if (endTimeMs < 101)
    {
        endTimeMs = 101;
    }
    owner->SetRootMotionEndTime(endTimeMs);
}

// FUNCTION: 0x007A3400
void MovementController::SetMoveTarget(int targetId, bool flag)
{
    if (targetId != -1)
    {
        SetVector3(moveTargetPoint, 0.0f, 0.0f, 0.0f);
        moveTargetId = targetId;
        aimAtStrikePoint = flag;
        hasMoveTarget = true;
    }
}

// FUNCTION: 0x007A3440
int CSSubActionHandler::AttackPendingTurn(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }
    if (creature->GetEffectsFlags() & 4)
    {
        return -8;
    }
    if (creature->GetEffectsFlags() & 2)
    {
        return -8;
    }
    CDataArrays *data = subAction->data;
    int objectId = data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(objectId);
    if (target == 0)
    {
        return -7;
    }
    CScriptEvent *ev = new CScriptEvent();
    unsigned int creatorId = creature->CGameObject_data.Get();
    ev->creator = creatorId;
    ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
    ev->SetInteger(0, ScriptConst::COMMAND_TYPE_ATTACK);
    ev->SetInteger(1, 1);
    unsigned int selfId = creature->CGameObject_data.Get();
    ev->SetObject(0, selfId);
    unsigned int targetId = target->CGameObject_data.Get();
    ev->SetObject(1, targetId);
    creature->RunEventScript(ev);
    if (creature->commandResult != 1)
    {
        return -1;
    }
    Math::Vector4f strike;
    target->GetStrikePoint(&strike, &creature->position);
    Vector3f side(Vector3f::Uninitialized);
    Vector3::Cross(&side, &creature->orientation, &Vector3f::UnitZ());
    Vector3f diff(_mm_sub_ps(strike.v, creature->position.v));
    Vector3f dir = Vector3::Normalized(diff);
    float dot = Vector3::Dot3(&dir.x, &side.x);
    int anim;
    float angle;
    if (dot > 0.0f)
    {
        anim = 0xb3;
        angle = Vector3::ToAngle(*Vector3::Cross(&side, &Vector3f::UnitZ(), &dir));
    }
    else
    {
        anim = 0xb4;
        angle = Vector3::ToAngle(*Vector3::Cross(&diff, &dir, &Vector3f::UnitZ()));
    }
    CDataArrays *arrays = new CDataArrays();
    arrays->SetInteger(0, anim);
    arrays->SetFlag(2, 1);
    arrays->SetFloat(2, angle);
    arrays->SetFloat(1, 0.25f);
    creature->AddSubAction(0x25, arrays, 0, 1, 0);
    return 1;
}

// FUNCTION: 0x007A3700
int CSSubActionHandler::Talk(SubAction *subAction, CCObject *owner)
{
    int id = subAction->data->GetObject(0);
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (!obj->ForScript_IsDead())
        {
            if (subAction->data->GetFlag(0) == 0)
            {
                subAction->data->SetFlag(0, 1);
                return 0;
            }
            CDataArrays *arrays;
            CScriptEvent *ev = new CScriptEvent(*(arrays = subAction->data));
            ev->type = ScriptConst::EVENT_TYPE_DIALOGUE;
            ev->creator = owner->CGameObject_data.Get();
            obj->RunEventScript(ev);
            return 1;
        }
    }
    return -1;
}

static inline int BlockingPriority(CCCreature *creature)
{
    const unsigned appearanceType = creature->appearance->appearanceType;
    return static_cast<AppearanceCache::AppearanceEntry *>(g_appearanceCache.GetEntry(appearanceType))->iA4.v;
}

static __forceinline int ResolveBlockers(CCCreature *creature, CreatureList *blockers, Math::Vector4f &goal,
                                         CDataArrays *data, CCArea *area, bool &blocked)
{
    area->CreaturesInTheWay(creature, &goal, false, blockers);
    const CreatureList &list = *blockers;
    unsigned int count = list.size();
    bool inParty = creature->InPartyByte();
    int priority = BlockingPriority(creature);
    for (unsigned int i = 0; i < count; ++i)
    {
        CCCreature *other = list[i];
        if (other != 0 && other->ghost == 0)
        {
            bool otherInParty = other->InPartyByte();
            bool push = false;
            if (!inParty)
            {
                if (otherInParty && priority >= BlockingPriority(other))
                    push = true;
            }
            else if (otherInParty)
            {
                if (!other->IsControlled())
                    push = true;
                else if (data->GetFlag(0xc) != 0)
                {
                    creature->StopMovement(true);
                    return 2;
                }
            }
            if (push)
            {
                Math::Vector4f projection = Geometry::ProjectOnLine(&creature->position, &goal, &other->position);
                if (!creature->PushAside(other, &projection))
                    blocked = true;
            }
            else
                blocked = true;
        }
    }
    if (!blocked)
        return 0;
    return 1;
}

// FUNCTION: 0x007A3810
int __cdecl CSSubActionHandler::HandleCreaturesInTheWay(CDataArrays *data, CCCreature *creature,
                                                        Math::Vector4f *direction, CreatureList *blockers)
{
    if (creature->ghost != 0)
        return 0;
    bool blocked = false;
    CCArea *area = creature->Area();
    if (area == 0)
        return 0;
    Math::Vector4f goal;
    {
        float length = Vector3::Length2D(direction);
        Math::Vector4f unit;
        Vector3::Normalized(&unit, direction);

        float step;
        goal.x = unit.x * (step = min(s_blockerProbeStepMax, length));
        goal.y = unit.y * step;
        goal.z = step * unit.z;
        goal.v = _mm_add_ps(creature->position.v, goal.v);
    }
    return ResolveBlockers(creature, blockers, goal, data, area, blocked);
}

// FUNCTION: 0x007A3A20
void __cdecl CSSubActionHandler::ReactToCreatureInTheWay(CCCreature *creature, CreatureList *list)
{
    static int s_reactBaseChance = 50;
    static int s_reactChancePerCreature = 20;
    MovementPath *mp = creature->Movement();
    if (creature->ghost == 0 && mp != 0 && mp->inTheWayState != 3)
    {
        if (list->RawFirst() != 0)
        {
            int count = list->size();
            if (count >= 1)
            {
                CCCreature *other = (*list)[0];
                if (other != 0 && other->ghost == 0)
                {
                    CCParty *party = g_clientExoApp->GetParty();
                    if (mp->inTheWayState == 0)
                    {
                        if (creature->IsActivePartyMember() && other->IsActivePartyMember())
                        {
                            if (party != 0)
                            {
                                unsigned int a = creature->CGameObject_data.Get();
                                unsigned int ctrl = ControlledCreatureId(party);
                                if (a == ctrl)
                                {
                                    mp->inTheWayState = 2;
                                    return;
                                }
                                unsigned int b = other->CGameObject_data.Get();
                                if (b != ctrl)
                                {
                                    int sb = party->GetFollowerSlot(b, ctrl);
                                    int sa = party->GetFollowerSlot(a, ctrl);
                                    if (sa < sb)
                                    {
                                        mp->inTheWayState = 2;
                                        return;
                                    }
                                }
                                mp->inTheWayState = 4;
                                mp->inTheWayTimerMs = MovementPath::RandomWaitMs();
                                return;
                            }
                        }
                        else
                        {
                            int roll = RandomBelow(100);
                            if (roll <= s_reactBaseChance - (count - 1) * s_reactChancePerCreature)
                            {
                                mp->inTheWayState = 2;
                                return;
                            }
                            mp->inTheWayState = 4;
                            mp->inTheWayTimerMs = MovementPath::RandomWaitMs();
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007A3B90
void __cdecl CSSubActionHandler::KeepWalkerOutOfConversation(CCCreature *creature, const Math::Vector4f &direction)
{
    if (g_clientExoApp->GetGameMode() != 4)
        return;
    MovementPath *mp = creature->Movement();
    if (mp == 0 || mp->inTheWayState == 4)
        return;
    GameModeDialog *dlg = static_cast<GameModeDialog *>(g_clientExoApp->gameModeController->modes[4]);

    float distance = creature->PersonalSpace() * 2.0f;
    Math::Vector4f off(direction.x * distance, direction.y * distance, direction.z * distance);
    Math::Vector4f sum;
    __m128 pos = _mm_load_ps(&creature->position.x);
    sum.v = _mm_add_ps(pos, off.v);
    if (dlg->IsPointInBounds(&creature->position.x))
        return;
    if (!dlg->IsPointInBounds(&sum.x))
        return;
    mp->inTheWayState = 4;
    mp->inTheWayTimerMs = 0x7fffffff;
    unsigned int id = creature->CGameObject_data.Get();
    dlg->AddKeptCreature(id);
}

// FUNCTION: 0x007A3C80
int CSSubActionHandler::JumpToObject(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    CDataArrays *arrays = subAction->data;
    CCObject *target = g_clientExoApp->GetObjectById(arrays->GetObject(0));
    if (creature != 0 && creature->IsDead() != 1 && target != 0 &&
        target->CGameObject_data.Get() != creature->CGameObject_data.Get())
    {
        Math::Vector4f facing;
        Math::Vector4f pos;
        Math::Vector4f outPos;
        Math::Vector4f delta;
        Math::Vector4f normalPlaceable;
        Math::Vector4f nearest;
        Math::Vector4f normalCreature;
        Math::Vector4f normalDefault;
        __m128 lhs, rhs, posValue;
        Math::Vector4f *normalOut;
        SetXYZ(pos, 0.0f, 0.0f, 0.0f);
        SetXYZ(facing, 0.0f, 0.0f, 0.0f);
        _ReadWriteBarrier();
        int ty = target->objectType;
        switch (ty)
        {
        default:
            rhs = Vector3::Scale3(&target->orientation.x, creature->PersonalSpace()).v;
            lhs = target->position.v;
            normalOut = &normalDefault;
            _ReadWriteBarrier();
            posValue = _mm_add_ps(lhs, rhs);
            pos.v = posValue;
            delta.v = _mm_sub_ps(target->position.v, posValue);
            facing.v = Vector3::Normalized(normalOut, &delta)->v;
            goto StoreLocation;
        case 13:
            pos.v = target->position.v;
            facing.v = target->orientation.v;
            goto StoreLocation;
        case 10: {
            CCPlaceable *pl = target->AsPlaceable();
            pos.v = pl->GetNearestPointInList(&nearest, &pl->position)->v;
            delta.v = _mm_sub_ps(pl->position.v, pos.v);
            facing.v = Vector3::Normalized(&normalPlaceable, &delta)->v;
        }
            goto StoreLocation;
        case 6: {
            CCCreature *pc = target->GetCreature();
            if (pc && pc->IsControlled() && creature->InPartyByte())
            {
                creature->PlaceInPartyFormation(pc, &pos);
                facing.v = creature->orientation.v;
                goto StoreLocation;
            }
            float angle = RandomSymmetric(360) * 0.017453279346227646f;
            Math::Vector4f direction;
            Vector3::RotateAboutAxis(&direction, &Vector3f::UnitX(), &Vector3f::UnitZ(), angle);
            float ts = target->PersonalSpace();
            float s = creature->PersonalSpace() + ts;
            lhs = Vector3::Scale3(&direction.x, s).v;
            rhs = target->position.v;
            normalOut = &normalCreature;
        }
        }
        _ReadWriteBarrier();
        posValue = _mm_add_ps(lhs, rhs);
        pos.v = posValue;
        delta.v = _mm_sub_ps(_mm_load_ps(&target->position.x), posValue);
        facing.v = Vector3::Normalized(normalOut, &delta)->v;
    StoreLocation:
        CCArea *area = target->Area();
        if (area == 0)
            return -1;
        creature->Movement()->Clear();
        SetXYZ(outPos, 0.0f, 0.0f, 0.0f);
        int ok = area->GetSafeLocation(&pos, 5.0f, creature->Movement(), 0, &outPos, true, 1, 0.0f);
        if (ok != 1)
            return -1;
        creature->RemoveSyncEffects();
        creature->syncAlign.SetRate(0.0f);
        creature->syncAlign.StopPartnerRate();
        if (area == creature->GetArea())
        {
            creature->SetPosition(&outPos, false);
            creature->SetOrientation(&facing);
            creature->ReattachAreasOfEffect(&outPos, area->CGameObject_data.Get());
            return 1;
        }
        CCPlayer *player = g_clientExoApp->player;
        if (player != 0)
        {
            CCObject *controlled = player->GetControlledCreature();
            if (creature == controlled->GetCreature())
            {
                CCModule *module = g_clientExoApp->GetModule();
                CSAreaList *areas = module->areaList;
                if (areas != 0)
                {
                    int idx = areas->FindAreaIndexById(area->CGameObject_data.Get());
                    if (idx != -1)
                    {
                        ArrivalPoint ap;
                        ap.areaTag = area->tag;
                        ap.position.v = outPos.v;
                        ap.facing.v = facing.v;
                        g_clientExoApp->SetGameMode(9, 1, new GameModeLoadingData(5, &ap));
                        return 1;
                    }
                }
                return -1;
            }
        }
        creature->SetLocation(area, &outPos, 0);
        return 1;
    }
    return -3;
}

// FUNCTION: 0x007A4100
int CSSubActionHandler::JumpToLocation(SubAction *subAction, CCObject *owner)
{
    Math::Vector4f position;
    Math::Vector4f facing;
    Math::Vector4f safePosition;
    position.x = 0;
    position.y = 0;
    position.z = 0;
    facing.x = 0;
    facing.y = 0;
    facing.z = 0;
    safePosition.x = 0;
    safePosition.y = 0;
    safePosition.z = 0;
    CDataArrays *arrays = subAction->data;
    position.v = arrays->GetVector(0)->simd;
    facing.v = arrays->GetVector(1)->simd;
    int obj = arrays->GetObject(0);
    int flag = arrays->GetFlag(0);
    CCArea *area = g_clientExoApp->GetAreaById(obj);
    CCCreature *c = owner->GetCreature();
    if (c != 0 && c->IsDead() != 1 && area != 0)
    {
        if (c->GetArea() == 0 && c->charType == 1)
            return 0;
        c->Play(1, 1.0f, -2.0f, 1);
        int mover = owner->CGameObject_data.Get();
        c->Movement()->parameters->moverId = mover;
        if (c->InPartyByte() && !c->IsControlled())
        {
            CCCreature *controlled = g_clientExoApp->GetControlledCreature();
            if (controlled != 0)
            {
                Math::Vector4f offset;
                offset.v = _mm_sub_ps(position.v, controlled->position.v);
                if (Vector3::LengthSquared2D(&offset) < 0.01f)
                {
                    c->PlaceInPartyFormation(controlled, &position);
                }
            }
        }
        int r = area->GetSafeLocation(&position, 20.0f, c->Movement(), flag, &safePosition, true, 1, 0.0f);
        if (r == 1)
        {
            c->RemoveSyncEffects();
            c->syncAlign.SetRate(0.0f);
            c->syncAlign.StopPartnerRate();
            c->Movement()->Clear();
            CCPlayer *player = g_clientExoApp->player;
            CCArea *cur = c->GetArea();
            if (area == cur)
            {
                c->SetPosition(&safePosition, false);
                c->ReattachAreasOfEffect(&safePosition, area->CGameObject_data.Get());
            }
            else
            {
                if (player != 0)
                {
                    c->ReattachAreasOfEffect(&safePosition, -1);
                }
                c->SetLocation(area, &safePosition, 0);
                if (player == 0)
                    c->ReattachAreasOfEffect(&safePosition, area->CGameObject_data.Get());
            }
            c->SetOrientation(&facing);
            return 1;
        }
        c->Movement()->Clear();
    }
    return -1;
}

// FUNCTION: 0x007A4390
int CSSubActionHandler::PlayAnimation(SubAction *action, CCObject *owner)
{
    CDataArrays *data = action->data;
    if (!owner || !data)
        return -3;
    int anim = data->GetInteger(0);
    if (!anim || !GdaTables::HasAnimName(anim))
        return -3;
    bool adjust = data->GetFlag(5) == 1;
    int blend = data->GetFlag(3);
    int started = data->GetFlag(0);
    int count = data->GetInteger(2);
    int next = data->GetInteger(4);
    bool transition = data->GetFlag(4) == 1 || next != 0;
    int length;
    if (!started)
    {
        if (!transition)
            length = owner->AnimationStepLength(anim);
        else
            length = owner->AnimationLength(anim);
        float speed = 1.0f;
        if (data->GetFloat(3) > 0.0f)
        {
            speed = data->GetFloat(3);
            length = static_cast<int>(length / speed);
        }
        if (blend == 1)
            length -= owner->BlendLength(length, -2.0f);
        if (!owner->IsAnimationLooping(anim))
            action->durationMs = length;
        else
        {
            data->SetInteger(3, 1);
            action->durationMs = length * count;
        }
        if (next != GdaTables::GetAnimTransitionTo(anim) && next)
            data->SetInteger(5, data->GetInteger(5) > 100 ? data->GetInteger(5) : 100);
        if (!data->GetFlag(6) || anim != owner->GetPlayingAnimation())
        {
            float rate = 2.5f;
            int mode = data->GetInteger(7);
            if (mode == 1)
                rate = 3.0f;
            else if (mode == 2)
                rate = -1.0f;
            owner->Play(anim, speed, rate, true);
            AnimationPlacement placement;
            placement.rootMotionDurationFraction = data->GetFloat(1);
            placement.hasTargetPosition = data->GetFlag(1) == 1;
            placement.hasTargetYaw = data->GetFlag(2) == 1;
            placement.pos.v = data->GetVector(1)->simd;
            placement.targetYaw = data->GetFloat(2);
            ApplyAnimationPlacement(owner, length, &placement);
        }
        CCCreature *creature = owner->GetCreature();
        if (creature)
        {
            if (adjust)
                creature->AdjustControllerInteractionCount(false);
            creature->DropWalk();
        }
        data->SetFlag(0, 1);
    }
    int remaining = RemainingMs(action);
    int limit = data->GetInteger(6);
    if (adjust && remaining - limit <= 0)
    {
        CCCreature *creature = owner->GetCreature();
        if (creature)
            creature->AdjustControllerInteractionCount(true);
        data->SetFlag(5, 0);
    }
    int state = data->GetInteger(3);
    int delay = data->GetInteger(5);
    volatile int result = 0;
    if (remaining - delay <= 0)
    {
        switch (state)
        {
        case 2: {
            result = 1;
            return 1;
        }
        case 1:
            if (count >= 0)
            {
                data->SetInteger(5, 0);
                if (transition)
                {
                    int target = GdaTables::GetAnimTransitionTo(anim);
                    int length = owner->AnimationStepLength(target);
                    action->durationMs = action->elapsedMs + length;
                    data->SetInteger(3, 2);
                    data->SetInteger(0, target);
                    owner->Play(target, 1.0f, -2.0f, true);
                    return result;
                }
                {
                    (volatile int &)length = 1;
                    return 1;
                }
            }
            {
                length = 2;
                return (volatile int &)length;
            }
        case 0:
            if (!owner->deactivationPending)
            {
                int target = GdaTables::GetAnimTransitionTo(anim);
                if (!next)
                    next = target;
                if (transition && (delay > 0 || next != target))
                    owner->Play(next, 1.0f, 1000.0f / delay, true);
                data->SetInteger(5, 0);
                int length = owner->AnimationLength(next);
                if (owner->IsAnimationLooping(next))
                {
                    if (transition)
                    {
                        action->durationMs = action->elapsedMs + length * count;
                        data->SetInteger(0, next);
                        data->SetInteger(3, 1);
                        return result;
                    }
                }
                else if (transition)
                {
                    data->SetInteger(0, next);
                    action->durationMs = action->elapsedMs + length;
                    data->SetInteger(3, 2);
                    return result;
                }
            }
            result = 1;
            break;
        default:
            result = -3;
            return result;
        }
    }
    return result;
}

// FUNCTION: 0x007A48B0
int CSSubActionHandler::StayNearObject(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    unsigned int targetId = arrays->GetObject(0);
    CCCreature *a = owner->GetCreature();
    CGameObject *b = g_clientExoApp->GetGameObjectById(targetId);
    if (a != 0)
    {
        int r = a->IsDead();
        if (r != 1 && b != 0)
        {
            if (b->AsObject() != 0)
            {
                CCObject *c = b->AsObject();
                if (c->areaId != a->areaId)
                {
                    return -1;
                }
                float range = arrays->GetFloat(0);
                Math::Vector4f unusedPos;
                unusedPos.x = 0.0f;
                if (!SubActions::WithinBand(&a->position, &c->position, range, 0.0f))
                {
                    AddApproachRangedSubAction(owner, targetId, arrays->GetFlag(1), range, 0.0f, 0, 1);
                    return 0;
                }
                return 1;
            }
        }
    }
    return -7;
}

// FUNCTION: 0x007A49E0
int CSSubActionHandler::StayNearObjectBand(SubAction *volatile subAction, CCObject *__restrict owner)
{
    struct __declspec(align(16)) BandState
    {
        float outerRange;
        float innerRange;
        CCCreature *creature;
        CSSubActionHandler *volatile self;
    };
    SubAction *sa = subAction;
    BandState s;
    s.self = this;
    s.creature = owner->GetCreature();
    if (s.creature != 0 && s.creature->IsDead() != 1)
    {
        CDataArrays *arrays = sa->data;
        unsigned int id = arrays->GetObject(0);
        s.outerRange = arrays->GetFloat(0);
        s.innerRange = arrays->GetFloat(1);
        int flag = arrays->GetFlag(1);
        CCObject *target = g_clientExoApp->GetObjectById(id);
        if (target == 0)
        {
            return -1;
        }
        if (!SubActions::WithinBand(&((CCCreature *volatile &)s.creature)->position, &target->position, s.outerRange,
                                    s.innerRange))
        {
            s.self->AddApproachRangedSubAction(owner, id, flag, s.outerRange, s.innerRange, 0, 1);
            return 0;
        }
        return 1;
    }
    return -7;
}

// FUNCTION: 0x007A4AF0
int CSSubActionHandler::StayNearLocation(SubAction *subAction, CCObject *owner)
{
    Math::Vector4f v(0, 0, 0);
    CCCreature *creature = owner->GetCreature();
    if (creature != 0)
    {
        int r = creature->IsDead();
        if (r != 1)
        {
            v.v = subAction->data->GetVector(0)->simd;
            if (!SubActions::WithinBand(&creature->position, &v, 0.0f, 0.0f))
            {
                AddMoveToLocationSubAction(owner, &v, 0, 0.0f, 0, 1);
                AddWaitSubAction(owner, 300, 1);
                return 0;
            }
            return 1;
        }
    }
    return -3;
}

// FUNCTION: 0x007A4BC0
int __cdecl CSSubActionHandler::GetInteractionAnimation(unsigned int tableId, char initiator, int phase, int action,
                                                        int variant)
{
    int animation = 0;
    unsigned int columnHash;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table != 0)
    {
        columnHash = 0;
        switch (phase)
        {
        case 0:
            columnHash = initiator ? 0x90674659u : 0x57bc1d1bu; // enter or entersync
            break;
        case 1: {
            ECBase::ECString suffix;
            if (initiator == 0)
            {
                suffix = "sync";
            }
            ECBase::ECString column;
            ECBase::ECString::Format(&column, L"pose%s%d", suffix.c_str(), variant);
            columnHash = column.Crc32();
            break;
        }
        case 2:
            columnHash = initiator ? 0x1725fa61u : 0xa717b7e2u; // exit or exitsync
            break;
        }
        table->GetIntByRowId(action, columnHash, &animation);
    }
    return animation;
}

// FUNCTION: 0x007A4D50
void __cdecl CSSubActionHandler::PlayClipTimed(CCObject *owner, SubAction *subAction, unsigned int value,
                                               AnimationPlacement *out)
{
    int ms = owner->AnimationStepLength(value);
    ApplyAnimationPlacement(owner, ms, out);
    float f;
    if (out->rootMotionDurationFraction < 0.01)
    {
        f = -1.0f;
    }
    else
    {
        f = 3.0f;
    }
    owner->Play(value, 1.0f, f, out->resetSyncRate);
    if (subAction != 0)
    {
        subAction->durationMs = subAction->elapsedMs + ms;
    }
}

// FUNCTION: 0x007A4DD0
void CSSubActionHandler::QueueAimFireIfSeen(CCCreature *creature, CCObject *target, Math::Vector4f *aim)
{
    if (creature == 0)
    {
        return;
    }
    bool los;
    if (target != 0)
    {
        unsigned int attr = target->CGameObject_data.Get();
        los = Combat::LineOfSight(creature, target, attr, 0);
    }
    else
    {
        los = Combat::LineOfSightToPoint(creature, aim, 0xffffffff);
    }
    if (!los)
    {
        return;
    }
    CDataArrays *p = new CDataArrays();
    p->SetInteger(0, 0xf9);
    int attackDuration = creature->combatData->attackDuration;
    if (attackDuration > 0)
    {
        int len = creature->AnimationLength(0xf9);
        p->SetFloat(3, static_cast<float>(len) / attackDuration);
    }
    creature->AddSubAction(0x25, p, 0, 1, 0);

    p = new CDataArrays();
    p->SetFlag(0, 0);
    int obj;
    if (target != 0)
    {
        obj = target->CGameObject_data.Get();
    }
    else
    {
        obj = -1;
    }
    p->SetObject(0, obj);
    p->SetVector(0, aim);
    creature->AddSubAction(6, p, 0, 1, 0);

    p = new CDataArrays();
    p->SetInteger(0, 0xf3);
    creature->AddSubAction(0x25, p, 0, 1, 0);
}

// FUNCTION: 0x007A4F90
void CSSubActionHandler::SetWeaponState(CCCreature *creature, int mode, unsigned char overlay)
{
    if (mode == 0)
        return;
    bool draw = true;
    if (mode == 2)
        draw = false;
    unsigned char drawn = creature->combatData->WeaponsDrawn();
    if (drawn != static_cast<unsigned char>(draw))
    {
        if (overlay != 0)
        {
            int id = 0x6c;
            if (!draw)
                id = 0x6d;
            if (creature->HasAnimation(id))
            {
                creature->PlayOverlayAnimation(id, 0, 3.0f);
            }
            else
            {
                creature->SetCombatTrees(draw);
            }
            if (creature->IsInCombat() || !draw)
                return;
            creature->SetCombatTrees(true);
            return;
        }
        else
        {
            int v = 1;
            if (!draw)
                v = 0;
            CDataArrays *data = new CDataArrays();
            data->SetInteger(0, v);
            creature->AddSubAction(0x30, data, 1, 1, 0);
            return;
        }
    }
    if (creature->movementController.combatSpeed == draw)
        return;
    bool noWeaponSet =
        creature->combatData->GetCombatTreeSetRecord().weaponSet == CCCombatData::s_weaponSetNone.weaponSet;
    if (!noWeaponSet)
        return;
    creature->SetCombatTrees(draw);
}

// FUNCTION: 0x007A50F0
bool CSSubActionHandler::ApproachGoalMoved(CCCreature *creature, CDataArrays *subAction, MovementController *controller)
{
    static float s_approachRepathNearRange = 4.0f;
    static float s_approachRepathFarTolerance = 1.5f;
    const Vector3f *v = subAction->GetVector(3);
    Math::Vector4f local;
    __m128 cur = _mm_load_ps(&creature->position.x);
    local.x = v->x;
    local.y = v->y;
    local.z = v->z;
    Math::Vector4f d;
    _mm_store_ps(&d.x, _mm_sub_ps(cur, local.v));
    float zero = 0.0f;
    float sum = d.x * d.x + d.y * d.y + zero * zero;
    float dist = sqrt(sum);
    float stop = controller->StopClipTravelLeft();
    float diff = dist - stop;
    if (DAT_00B21168 < diff)
    {
        float tol = 0.0f;
        if (s_approachRepathNearRange < diff)
        {
            tol = s_approachRepathFarTolerance;
        }
        bool ok = SubActions::WithinBand(&local, &subAction->GetVector(0)->xyzw, tol, 0.0f) != 0;
        if (!ok)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007A51F0
int CSSubActionHandler::TurnToward(CCObject *owner, CDataArrays *arrays, Math::Vector4f *dir, int target, bool flag)
{
    float lenSq = dir->y * dir->y + dir->x * dir->x + dir->z * dir->z;
    if (!(lenSq < Math::EPSILON))
    {
        Math::Vector4f in;
        in.x = dir->x;
        in.y = dir->y;
        in.z = 0.0f;

        {
            Math::Vector4f tmp;
            in.v = Vector3::Normalized(&tmp, &in)->v;
        }
        double heading = Vector3::ToAngle(in);
        float turnAngle = Angle::Wrap(heading - Vector3::ToAngle(owner->orientation), -180.0f, 180.0f);
        float turnDegrees = fabsf(turnAngle);
        if (arrays->GetFlag(0) == 0)
        {
            if (turnDegrees <= DAT_00B596AC)
            {
                return 1;
            }
            arrays->SetFlag(0, 1);
        }
        if (turnDegrees > DAT_00B596AC && (owner->GetEffectsFlags() & 2) != 0)
        {
            return -8;
        }
        CCCreature *ctl = owner->GetCreature();
        if (ctl != 0)
        {
            CCCreature *obj = owner->GetCreature();
            MovementController *mc = &obj->movementController;
            mc->SetDesiredFacing(&dir->x);
            mc->SetMoveTarget(target, flag);
            if (mc->visible == 0)
            {
                MoveUpdateFrame snap;
                snap.milliseconds = obj->objectTimer->deltaMilliseconds;
                snap.area = obj->GetArea();
                snap.position.v = obj->position.v;
                snap.direction.v = obj->orientation.v;
                CClientExoApp *app = g_clientExoApp;
                unsigned id = mc->moveTargetId;
                snap.target = app->GetObjectById(id);
                mc->Update(&snap);
                obj->SetOrientation(&snap.direction);
            }
            if (turnDegrees <= DAT_00B596AC)
            {
                mc->ClearMoveTarget();
                mc->RequestStop();
                return 1;
            }
        }
        else
        {
            owner->SetFacingAngle(Vector3::ToAngle(in));
            if (turnDegrees <= DAT_00B596AC)
                return 1;
        }
    }
    else
    {
        return 1;
    }
    return 0;
}

static __forceinline Math::Vector4f AwayGoalPoint(const Math::Vector4f &place, const Math::Vector4f &direction,
                                                  int angle, float distance)
{
    Math::Vector4f point;
    Math::Vector4f rotated;
    Vector3::RotateAboutAxis(&rotated, &direction, &Vector3f::UnitZ(), angle * 0.017453279346227646);
    Math::Vector4f offset(rotated.x * distance, rotated.y * distance, rotated.z * distance);
    point.v = _mm_add_ps(place.v, offset.v);
    return point;
}

// A min macro: the step's clamp below calls PersonalSpace() once per use.
// FUNCTION: 0x007A5450
bool CSSubActionHandler::ChooseAwayGoal(CCArea *area, CCCreature *creature, Math::Vector4f *place, float distance,
                                        Math::Vector4f *out)
{
    static unsigned int s_randomSeed;
    const Math::Vector4f &position = creature->position;
    int baseAngle;
    Math::Vector4f direction;
    {
        // Flat direction from the place to the creature; standing on the place,
        // start from a random angle instead.
        Math::Vector4f away;
        away.v = (Vector3f(position.v) - Vector3f(place->v)).simd;
        away.z = 0.0f;
        float lengthSq = away.x * away.x + away.y * away.y + away.z * away.z;
        if (lengthSq > Math::EPSILON)
        {
            baseAngle = 0;
        }
        else
        {
            s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
            int random = s_randomSeed >> 16 & 0x7fff;
            baseAngle = random % 720 - 360;
        }
        Vector3::Normalized(&direction, &away);
    }

    MovementPath *path = creature->Movement();
    int areaId = area->CGameObject_data.Get();
    path->LiftObstacle();
    path->SetStart(areaId, position, Vector3f::UnitX().simd);

    // Angular step: the creature's personal space as degrees of the circle,
    // clamped to 10..90.
    double circumference = distance * 1.2599999904632568;
    bool result = false;
    bool found = false;
    int step = max(10, min(90, static_cast<int>(creature->PersonalSpace() * 360.0 / circumference)));

    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    bool relaxed = false;
    int random = s_randomSeed >> 16 & 0x7fff;
    // Fan out from the away direction, trying both sides; the first free point
    // the path reaches directly wins, else the first reachable one.
    for (int angle = random % 20 - 10; angle <= 170; angle += step)
    {
        {
            Math::Vector4f point = AwayGoalPoint(*place, direction, baseAngle + angle, distance);
            if (path->IsFree(&point, areaId, 0, relaxed))
            {
                path->SetGoal(areaId, &point, &Vector3f::UnitX().simd);
                if (path->Direct(0, 1))
                {
                    if (relaxed || path->IsFree(&point, areaId, 0, 1))
                    {
                        out->v = point.v;
                        goto success;
                    }
                    if (!found)
                    {
                        found = true;
                        out->v = point.v;
                        relaxed = true;
                    }
                }
            }
        }
        if (angle > 5)
        {
            Math::Vector4f point = AwayGoalPoint(*place, direction, baseAngle - angle, distance);
            if (path->IsFree(&point, areaId, 0, relaxed))
            {
                path->SetGoal(areaId, &point, &Vector3f::UnitX().simd);
                if (path->Direct(0, 1))
                {
                    if (relaxed || path->IsFree(&point, areaId, 0, 1))
                    {
                        out->v = point.v;
                        goto success;
                    }
                    if (!found)
                    {
                        found = true;
                        out->v = point.v;
                        relaxed = true;
                    }
                }
            }
        }
    }
    if (found)
    {
    success:
        out->z = area->GroundHeight(out, 0, 0);
        result = true;
    }
    creature->PlaceObstacle();
    return result;
}

// FUNCTION: 0x007A59C0
bool CSSubActionHandler::ApproachTargetValid(CCObject *target, CCCreature *creature, float distance, int allowDead)
{
    if (target == 0)
    {
        return false;
    }
    if (target->ForScript_IsDead() != 0)
    {
        if (allowDead == 0)
        {
            return false;
        }
    }
    if (creature->areaId != target->areaId)
    {
        return false;
    }
    int a = target->CGameObject_data.Get();
    int b = creature->CGameObject_data.Get();
    if (b == a && distance == 0.0f)
    {
        return false;
    }
    return true;
}

// FUNCTION: 0x007A5A30
// Use the sync table to place the actor relative to the partner. The clip can override
// the yaw or supply a target point. A negative offset sets the distance to that
// point, a positive one backs up along the yaw.
void __cdecl CSSubActionHandler::ComputeClipPlacement(CCObject *actor, DeathblowParams *clipRequest,
                                                      AnimationPlacement *placement)
{
    CCObject *const self = actor;
    DeathblowParams *clip = clipRequest;
    AnimationPlacement *out = placement;
    Math::Vector4f &outPos = out->pos;

    { // its own scope: the duration shares its slot with angleAttack
        float duration = clip->blendTime > 0.0f ? clip->blendTime : 0.25f;
        out->hasTargetPosition = false;
        out->hasTargetYaw = false;
        out->rootMotionDurationFraction = duration;
    }
    outPos.v = self->position.v;
    out->targetYaw = Vector3::ToAngle(self->orientation);

    CCObject *partner = g_clientExoApp->GetObjectById(clip->partnerId);
    if (partner != 0)
    {
        int a = self->CGameObject_data.Get();
        int b = partner->CGameObject_data.Get();
        if (b != a && clip->reserved31 == 0)
        {
            Vector3f pos(partner->position.x, partner->position.y, partner->position.z);
            float angleAttack = 0.0f;
            float angleTarget = 0.0f;
            float distance = 0.0f;
            if (GdaTables::GetSyncPlacement(clip->tableId, clip->rowId, &out->rootMotionDurationFraction, &angleAttack,
                                            &angleTarget, &distance))
            {
                Vector3f facing(partner->orientation.x, partner->orientation.y, partner->orientation.z);
                Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
                float turn;
                if (clip->isInitiator == 0)
                {
                    q = Quaternion::FromYawPitchRoll(angleAttack, 0.0f, 0.0f);
                    turn = angleTarget;
                }
                else
                {
                    q = Quaternion::FromYawPitchRoll(-angleTarget, 0.0f, 0.0f);
                    turn = angleAttack;
                }
                Vector3f rotated(Vector3f::Uninitialized);
                Quaternion::RotateVector(&rotated, &q, &facing);
                Vector3f scaled(rotated.x * distance, rotated.y * distance, rotated.z * distance);
                outPos.v = _mm_add_ps(pos.simd, scaled.simd);
                out->hasTargetPosition = true;
                out->targetYaw = Vector3::ToAngle(-facing) + turn;
            }
            else
            {
                out->targetYaw = Vector3::ToAngle(Vector3f(_mm_sub_ps(pos.simd, outPos.v)));
            }
            out->hasTargetYaw = true;
            if (clip->distanceOffset < -Math::EPSILON)
            {
                Math::Vector4f dir((pos - Vector3f(outPos.v)).simd);
                float d = clip->distanceOffset;
                Math::Vector4f nrm; // 16-aligned out buffer; read back through the returned pointer
                Math::Vector4f *n = Vector3::Normalized(&nrm, &dir);
                outPos.v = (Vector3f(d * n->x, n->y * d, d * n->z) + pos).simd;
                out->hasTargetPosition = true;
            }
        }
    }
    if (clip->reserved30 != 0)
    {
        out->targetYaw = clip->reserved18;
        out->hasTargetYaw = true;
    }
    else if (clip->reserved31 != 0)
    {
        if (clip->distanceOffset < -Math::EPSILON)
        {
            out->targetYaw = Vector3::ToAngle(Vector3f(_mm_sub_ps(outPos.v, clip->reserved20.v)));
            Vector3f dir(_mm_sub_ps(clip->reserved20.v, outPos.v));
            float d = clip->distanceOffset;
            outPos.v = _mm_add_ps(clip->reserved20.v, Vector3::Normalized(dir).ScaledDirection(d).simd);
            out->hasTargetPosition = true;
        }
        else
        {
            out->targetYaw = Vector3::ToAngle(Vector3f(clip->reserved20.v) - Vector3f(outPos.v));
        }
        out->hasTargetYaw = true;
    }
    if (clip->distanceOffset > Math::EPSILON)
    {
        Math::Vector4f r;
        Quaternion::RotateVector(&r, &Quaternion::FromYawPitchRoll(out->targetYaw, 0.0f, 0.0f), &Vector3::UnitY()->xyz);
        float d = clip->distanceOffset;
        outPos.v = (Vector3f(outPos.v) - Vector3f(r.x * d, r.y * d, d * r.z)).simd;
        out->hasTargetPosition = true;
    }
    if (clip->reserved10 != 0)
    {
        out->pos.z = self->GetArea()->GetGroundHeight(&out->pos);
        out->hasTargetPosition = true;
    }
}

// FUNCTION: 0x007A5E80
int CSSubActionHandler::PlayClipOnce(SubAction *subAction, CCObject *creature, int value, int p4, unsigned char p5,
                                     unsigned char p6, unsigned char p7)
{
    SubAction *sa = subAction;
    CDataArrays *arrays = sa->data;
    int result = 0;
    if (arrays != 0)
    {
        if (arrays->GetFlag(0) == 0)
        {
            arrays->SetFlag(0, 1);
            DeathblowParams req(p4, p5);
            req.reserved10 = p6;
            AnimationPlacement placement;
            CSSubActionHandler::ComputeClipPlacement(creature, &req, &placement);
            placement.resetSyncRate = p7;
            CSSubActionHandler::PlayClipTimed(creature, subAction, value, &placement);
        }
        if (sa->durationMs - sa->elapsedMs <= 0)
        {
            result = 1;
        }
    }
    else
    {
        result = -3;
    }
    return result;
}

// FUNCTION: 0x007A5F80 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::_Erase
// FUNCTION: 0x007A5FC0
int CCObject::AddPlayAnimationSubAction(CCObject *self, int animationId, int front, int flag3, int flag5, int value,
                                        DeathblowParams *clipRequest)
{
    if (animationId != 0)
    {
        CDataArrays *arr = new CDataArrays();
        if (clipRequest != 0)
        {
            AnimationPlacement blk;
            CSSubActionHandler::ComputeClipPlacement(self, clipRequest, &blk);
            arr->SetFloat(1, blk.rootMotionDurationFraction);
            arr->SetFlag(2, blk.hasTargetYaw);
            arr->SetFloat(2, blk.targetYaw);
            arr->SetFlag(1, blk.hasTargetPosition);
            arr->SetVector(1, &blk.pos);
            arr->SetObject(0, clipRequest->partnerId);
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

// FUNCTION: 0x007A6150
int CSSubActionHandler::AttackPrepare(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (!creature)
        return -1;

    unsigned int id = subAction->data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    if (!target || target->ForScript_IsDead())
        return -7;

    SetWeaponState(creature, 1, 0);
    CDataArrays *data = subAction->data;
    if (data->GetInteger(1) == 1)
    {
        CDataArrays *prepare = new CDataArrays;
        prepare->SetObject(0, id);
        creature->AddSubAction(0x27, prepare, 0, 0, 0);
        CDataArrays *attack = new CDataArrays;
        attack->SetObject(0, id);
        attack->SetInteger(2, subAction->data->GetInteger(2));
        creature->AddSubAction(2, attack, 0, 0, 0);
        return 1;
    }

    bool turnAttack = false;
    if (creature->GetAppearanceHasTurnAttacks())
    {
        Math::Vector4f strike;
        target->GetStrikePoint(&strike, &creature->position);
        Math::Vector4f offset;
        offset.v = _mm_sub_ps(strike.v, creature->position.v);
        Math::Vector4f direction;
        Vector3::Normalized(&direction, &offset);
        float angle = Vector3::AngleBetweenUnitDegrees(&creature->orientation.x, &direction.x);
        float delta = angle - 90.0f;
        turnAttack = fabs(delta) <= 45.0f;
    }
    if (!turnAttack)
    {
        CDataArrays *prepare = new CDataArrays;
        prepare->SetObject(0, id);
        creature->AddSubAction(0x27, prepare, 0, 0, 0);
        CDataArrays *attack = new CDataArrays;
        attack->SetObject(0, id);
        attack->SetInteger(2, subAction->data->GetInteger(2));
        creature->AddSubAction(1, attack, 0, 1, 0);
        return 1;
    }

    CDataArrays *turn = new CDataArrays;
    turn->SetObject(0, id);
    creature->AddSubAction(0x0d, turn, 0, 1, 0);
    return 1;
}

// FUNCTION: 0x007A6490
int CSSubActionHandler::ShotPending(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    int id = subAction->data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    if (creature == 0 || creature->IsDead() == 1)
    {
        return -3;
    }
    if (creature->GetEffectsFlags() & 4)
    {
        return -8;
    }
    if (target == 0 || target->ForScript_IsDead() == 1)
    {
        return -7;
    }
    bool ready = true;
    int mode = subAction->data->GetInteger(2);
    if (mode == 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = creature->CGameObject_data.Get();
        ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
        ev->SetInteger(0, ScriptConst::COMMAND_TYPE_ATTACK);
        ev->SetInteger(1, 1);
        ev->SetObject(0, creature->CGameObject_data.Get());
        ev->SetObject(1, target->CGameObject_data.Get());
        creature->RunEventScript(ev);
        ready = creature->commandResult == 1;
    }
    else
    {
        creature->GetMainHandAttackRecord()->result = mode;
    }
    if (ready)
    {
        CCObject *queueTarget = mode ? target : (CCObject *volatile &)target;
        Math::Vector4f aim(0.0f, 0.0f, 0.0f);
        QueueAimFireIfSeen(creature, queueTarget, &aim);
        return 1;
    }
    return -1;
}

// FUNCTION: 0x007A66A0
int CSSubActionHandler::Conjure(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }
    int flags = subAction->data->GetInteger(2);
    unsigned int eff = creature->GetEffectsFlags();
    if ((flags & eff) != 0)
    {
        return -8;
    }
    if (subAction->data->GetFlag(0) == 0)
    {
        int ms = subAction->data->GetInteger(5);
        if (ms != 0)
        {
            int h = subAction->data->GetInteger(3);
            if (h != 0)
            {
                creature->StartHeldVisualEffect(h);
            }
            creature->DropWalk();
            int n = subAction->data->GetInteger(4);
            if (n > 0)
            {
                float f = subAction->data->GetFloat(0);
                creature->Play(ms, f, -2.0f, 1);
            }
            int mode = subAction->data->GetInteger(6);
            this->SetWeaponState(creature, mode, 1);
            subAction->durationMs = n;
            subAction->data->SetFlag(0, 1);
        }
        else
        {
            return 1;
        }
    }
    return RemainingMs(subAction) <= 0;
}

// FUNCTION: 0x007A67C0
int CSSubActionHandler::DropItem(SubAction *subAction, CCObject *owner)
{
    Math::Vector4f vec(0, 0, 0);
    CDataArrays *arrays = subAction->data;
    unsigned int id = arrays->GetObject(0);
    vec.v = arrays->GetVector(0)->simd;
    int flag = arrays->GetFlag(0);
    CCCreature *obj = owner->GetCreature();
    if (obj != 0)
    {
        int r = obj->IsDead();
        if (r != 1)
        {
            CCItem *item = g_clientExoApp->GetItemById(id);
            if (flag == 0)
            {
                CCObject::AddPlayAnimationSubAction(owner, 0xffff, 1, 0, 0, -1, 0);
                arrays->SetFlag(0, 1);
                return 0;
            }
            if (item != 0)
            {
                if (obj->RemoveItemFromItsLocation(item, -1).success)
                {
                    item->SetLocation(obj->Area(), &vec, 0);
                    return 1;
                }
            }
            return -1;
        }
    }
    return -3;
}

// FUNCTION: 0x007A68F0
int CSSubActionHandler::PickUpItem(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    unsigned int id = arrays->GetObject(0);
    arrays->GetObject(1);
    int flag = arrays->GetFlag(0);
    CCItem *item = g_clientExoApp->GetItemById(id);
    CCCreature *creature = owner->GetCreature();
    if (creature != 0)
    {
        int r = creature->IsDead();
        if (r != 1 && item != 0 && item->ownerId == 0xffffffff)
        {
            if (flag == 0)
            {
                CCObject::AddPlayAnimationSubAction(owner, 0xffff, 1, 0, 0, -1, 0);
                arrays->SetFlag(0, 1);
                return 0;
            }
            __declspec(align(16)) bool success = creature->MoveItemIn(item).success;
            return success ? 1 : -1;
        }
    }
    return -3;
}

// FUNCTION: 0x007A69E0
int CSSubActionHandler::TurnToObject(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature != 0 && creature->IsDead() != 1)
    {
        CDataArrays *arr = subAction->data;
        if (arr != 0)
        {
            unsigned int id = arr->GetObject(0);
            CCObject *target = g_clientExoApp->GetObjectById(id);
            if (target != 0)
            {
                __m128 s;
                Math::Vector4f tmp;
                tmp.x = target->position.x;
                tmp.y = target->position.y;
                tmp.z = target->position.z;
                Math::Vector4f dir;
                bool flag = false;
                if (!creature->HasRangedWeapon())
                {
                    Math::Vector4f *r = target->GetStrikePoint(&tmp, &creature->position);
                    s = r->v;
                    flag = true;
                }
                else
                {
                    s = tmp.v;
                }
                tmp.v = _mm_sub_ps(s, creature->position.v);
                Vector3::Normalized(&dir, &tmp);
                return TurnToward(creature, arr, &dir, id, flag);
            }
        }
    }
    return -1;
}

// FUNCTION: 0x007A6AF0
int CSSubActionHandler::TurnToPoint(SubAction *subAction, CCObject *owner)
{
    CCCreature *c = owner->GetCreature();
    if (c != 0)
    {
        if (c->IsDead() != 1)
        {
            CDataArrays *arrays = subAction->data;
            if (arrays != 0)
            {
                const Vector3f *v = arrays->GetVector(0);
                __m128 p = c->position.v;
                Math::Vector4f d;
                d.x = v->x;
                d.y = v->y;
                d.z = v->z;
                d.v = _mm_sub_ps(d.v, p);
                Math::Vector4f out;
                Vector3::Normalized(&out, &d);
                return TurnToward(c, arrays, &out, -1, 1);
            }
        }
    }
    return -1;
}

// FUNCTION: 0x007A6BA0
int CSSubActionHandler::Turn(SubAction *subAction, CCObject *owner)
{
    if (owner != 0)
    {
        if (owner->ForScript_IsDead() == 0)
        {
            CDataArrays *arr = subAction->data;
            if (arr != 0)
            {
                const Vector3f *src = arr->GetVector(0);
                Math::Vector4f local;
                local.x = src->x;
                local.y = src->y;
                local.z = src->z;
                return TurnToward(owner, arr, &local, -1, 1);
            }
        }
    }
    return -1;
}

// FUNCTION: 0x007A6C10
void CSSubActionHandler::PlayClipWithPlacement(CCObject *self, int value, bool flag, DeathblowParams *clipRequest)
{
    if (flag)
    {
        AnimationPlacement cp;
        ComputeClipPlacement(self, clipRequest, &cp);
        PlayClipTimed(self, 0, value, &cp);
        return;
    }
    self->Play(value, 1.0f, -2.0f, 1);
}

// FUNCTION: 0x007A6CA0
bool CSSubActionHandler::SetApproachGoal(CCCreature *creature, CDataArrays *arrays, CCArea *area)
{
    float awayDistance;
    float minimum;
    float distance;
    Math::Vector4f goal;
    Math::Vector4f place;
    Math::Vector4f result;
    bool found;

    const Vector3f *pv = arrays->GetVector(1);
    place.x = pv->x;
    place.y = pv->y;
    place.z = pv->z;
    minimum = arrays->GetFloat(0);
    distance = arrays->GetFloat(1);
    awayDistance = arrays->GetFloat(4);
    found = true;
    goal.x = 0.0f;
    goal.y = 0.0f;
    goal.z = 0.0f;
    if (awayDistance == 0.0f)
    {
        goal.v = PlainApproachGoal(&result, area, creature, &place, distance, minimum)->v;
    }
    else
    {
        found = ChooseAwayGoal(area, creature, &place, awayDistance, &goal);
    }
    if (found)
    {
        arrays->SetVector(1, &goal);
        arrays->SetFlag(3, 1);
    }
    return found;
}

// FUNCTION: 0x007A6DA0
void __cdecl CSSubActionHandler::SyncEffectPlacement(CCObject *self, CGameEffect *effect, AnimationPlacement *out)
{
    DeathblowParams clip(-1, 0);
    clip.isInitiator = self->IsHolderCreator(effect);
    int partner = self->SyncPartner(effect);
    clip.partnerId = partner;
    clip.rowId = effect->abilityId;
    clip.tableId = 0x65;
    if (clip.isInitiator)
    {
        CCCreature *actor = self->GetCreature();
        if (actor)
        {
            SyncAlign *al = &actor->syncAlign;
            SyncRecord *sub = al->record;
            if (sub)
            {
                sub->dwarfOffset = 1.0f;
            }
            al->SetDwarfOffsetFromTable(0x65, clip.rowId, partner);
        }
    }
    CDataArrays *arr = &effect->engineParams;
    clip.distanceOffset = arr->GetFloat(2);
    clip.reserved30 = arr->GetInteger(1) == 1;
    clip.reserved18 = arr->GetFloat(0);
    clip.reserved31 = arr->GetInteger(1) == 2;
    clip.reserved20.v = arr->GetVector(2)->simd;
    ComputeClipPlacement(self, &clip, out);
}

// FUNCTION: 0x007A6EA0
int CSSubActionHandler::InteractWithObject(SubAction *subAction, CCObject *owner)
{
    CDataArrays *arrays = subAction->data;
    CCCreature *creature = owner->GetCreature();
    if (creature && arrays)
    {
        CCObject *target = g_clientExoApp->GetObjectById(arrays->GetObject(0));
        if (!target)
            return -7;
        int type = 0x7b;
        if (target->GetCreature())
            type = 0x7c;
        bool side = arrays->GetFlag(2) == 1 || !target->GetCreature();
        int action = arrays->GetInteger(0);
        int variant = arrays->GetInteger(1);
        int phase = arrays->GetInteger(3);
        if (creature->interaction.action == -1)
        {
            creature->interaction.variant = variant;
            creature->interaction.action = action;
            creature->interaction.loopCount = arrays->GetInteger(2);
            creature->interaction.repeat = arrays->GetFlag(4) == 1;
        }
        unsigned char repeat = creature->interaction.repeat;
        arrays->SetInteger(2, creature->interaction.loopCount);
        arrays->SetFlag(4, repeat);
        bool changed = action != creature->interaction.action;
        bool reset = changed || (phase == 1 && variant != creature->interaction.variant);
        bool playClip = false;
        int result = 0;
        bool started = arrays->GetFlag(0) == 1;
        if (reset || !started)
        {
            if (changed || !started)
                phase = 0;
            arrays->SetInteger(0, creature->interaction.action);
            arrays->SetInteger(1, creature->interaction.variant);
            arrays->SetFlag(0, 1);
            creature->SetControllerInteractionCount(0);
            creature->manualPlacement = 1;
            playClip = true;
        }
        else
        {
            if (RemainingMs(subAction) <= 0)
            {
                if (phase == 0 && (creature->interaction.loopCount == 0 || creature->interaction.variant <= 0))
                    phase = 1;
                switch (phase)
                {
                case 0:
                    playClip = true;
                    break;
                case 1:
                    if (creature->interaction.loopCount >= 0)
                    {
                        if (repeat)
                            playClip = true;
                        else
                            result = 1;
                    }
                    else
                        result = 2;
                    break;
                case 2:
                    result = 1;
                    break;
                default:
                    result = -3;
                    break;
                }
                ++phase;
            }
        }
        if (playClip)
        {
            arrays->SetInteger(3, phase);
            int anim =
                GetInteractionAnimation(type, side, phase, creature->interaction.action, creature->interaction.variant);
            if (anim)
            {
                int length;
                if (!owner->IsAnimationLooping(anim))
                    length = owner->AnimationStepLength(anim);
                else
                    length = owner->AnimationLength(anim) * creature->interaction.loopCount;
                subAction->durationMs = subAction->elapsedMs + length;
                bool playOwnerClip = true;
                playClip = false;
                bool initiator = true;
                unsigned int id = arrays->GetObject(0);
                target = g_clientExoApp->GetObjectById(id);
                if (target && target->GetCreature())
                {
                    bool needsClip = creature->GetPlayingAnimation() != anim;
                    playOwnerClip = needsClip;
                    playClip = needsClip;
                    initiator = arrays->GetFlag(2) == 1;
                }
                DeathblowParams params;
                params.rowId = creature->interaction.action;
                params.tableId = type;
                if (playOwnerClip)
                {
                    params.partnerId = id;
                    params.isInitiator = initiator;
                    PlayClipWithPlacement(creature, anim, initiator && phase == 0, &params);
                }
                if (playClip)
                {
                    params.partnerId = creature->CGameObject_data.Get();
                    params.isInitiator = !initiator;
                    int anim2 = GetInteractionAnimation(type, !initiator, phase, creature->interaction.action,
                                                        creature->interaction.variant);
                    PlayClipWithPlacement(target, anim2, !initiator && phase == 0, &params);
                }
            }
            else
                return -3;
        }
        return result;
    }
    return -3;
}

// FUNCTION: 0x007A7290
void __cdecl CSSubActionHandler::PlayEffectOneShotPlaced(CCObject *self, SubAction *subAction, CGameEffect *effect)
{
    AnimationPlacement buf;
    SyncEffectPlacement(self, effect, &buf);
    PlayClipTimed(self, subAction, effect->GetAnimation(), &buf);
}

// FUNCTION: 0x007A7300
int CSSubActionHandler::Execute(CCObject *owner, SubAction *subAction)
{
    int result = -1;
    if (subAction != 0 && owner != 0)
    {
        int id = subAction->type;
        if (handlers[id] != 0)
        {
            SubActionProgress *st = owner->GetOrCreateSubActionProgress();
            if (st != 0 && subAction->elapsedMs == 0)
            {
                if (st->subActionType == 0 || st->progress.Get() == 0.0f || st->progress.Get() == 1.0f ||
                    progressTypes.VectorContains(static_cast<ProgressType>(id)))
                {
                    st->subActionType = id;
                    st->SetValue(0.0f);
                }
                else
                {
                    st->interrupted = 1;
                }
            }
            result = (this->*handlers[id])(subAction, owner);
            if (st != 0 && progressTypes.VectorContains(static_cast<ProgressType>(id)) == true)
            {
                StoreProgress(st, subAction, result);
            }
        }
    }
    return result;
}

// FUNCTION: 0x007A73F0 ChunkPool<SubAction>::ReleaseAll

// FUNCTION: 0x007A7440
int CSSubActionHandler::UseAbility(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }
    unsigned int ability = subAction->data->GetInteger(1);
    int castAnim = 0; // abi_base CastAnim row
    if (!g_rules->GetInt(1, ability, 0xf95409f5, &castAnim))
    {
        return -1;
    }
    unsigned int mask = subAction->data->GetInteger(2);
    if (mask & ((CCObject *volatile &)owner)->GetEffectsFlags())
    {
        return -8;
    }
    int itemId = subAction->data->GetObject(1);
    int obj0 = subAction->data->GetObject(0);
    if (g_rules != 0 && obj0 != -1)
    {
        if (obj0 != creature->CGameObject_data.Get())
        {
            int ranged;
            g_rules->GetInt(1, ability, 0x81f2a384, &ranged);
            if (ranged == 0)
            {
                CCObject *target = g_clientExoApp->GetObjectById(obj0);
                if (target != 0)
                {
                    bool inReach = creature->InStrikingReach(target);
                    if (!inReach)
                    {
                        return -1;
                    }
                }
            }
        }
    }
    int attrVal = creature->CGameObject_data.Get();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_ABILITY_CAST_START;
    ev->creator = attrVal;
    ev->SetObject(0, attrVal);
    creature->SetItemObjectForAbility(ev, ability, itemId, 1);
    ev->SetObject(2, subAction->data->GetObject(0));
    ev->SetInteger(0, ability);
    DeliverNamedEvent(creature, ev, L"ability_core");
    CastRecord *castRecord = creature->GetCastRecord();
    int castAnimRow = castAnim;
    int mode = subAction->data->GetInteger(6);
    this->SetWeaponState(creature, mode, 0);
    if (castAnimRow != 0)
    {
        CDataArrays *c2 = new CDataArrays();
        c2->SetInteger(0, castAnimRow);
        c2->SetFlag(3, 1);
        creature->AddSubAction(0x25, c2, 0, 1, 0);
        return 1;
    }
    CDataArrays *args = subAction->data;
    if (args->GetFlag(1) == 0)
    {
        return 1;
    }
    CScriptEvent *e3 = new CScriptEvent();
    e3->type = ScriptConst::EVENT_TYPE_ABILITY_CAST_IMPACT;
    e3->creator = creature->CGameObject_data.Get();
    e3->SetObject(0, creature->CGameObject_data.Get());
    creature->SetItemObjectForAbility(e3, castRecord->ability, castRecord->itemId, 1);
    e3->SetObject(2, castRecord->targetId);
    e3->SetInteger(0, castRecord->ability);
    e3->SetInteger(1, castRecord->result);
    e3->SetVector(0, &castRecord->location);
    e3->ownScript = L"ability_core";
    if (GetAbilityType(castRecord->ability, 0) == 4)
    {
        if (creature->IsActivePartyMember())
        {
            AIEventPayload payload = {e3};
            creature->EventHandler(10, creature->CGameObject_data.Get(), payload, 0, 0);
            creature->GetStats();
            if (GetAbilityType(castRecord->ability, 0) == 4)
            {
                CCItem *item = g_clientExoApp->GetItemById(castRecord->itemId);
                if (item != 0)
                {
                    item->ReleaseReservation(creature->CGameObject_data.Get());
                }
            }
            return 1;
        }
    }
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, creature->CGameObject_data.Get(),
                                                creature->CGameObject_data.Get(), 10, e3);
    return 1;
}

// FUNCTION: 0x007A7840 ChunkPool<SubAction>::~ChunkPool

// FUNCTION: 0x007A78F0
int CSSubActionHandler::UseObject(SubAction *subAction, CCObject *owner)
{
    CScriptEvent *event;
    CCObject *actor = owner;
    CDataArrays *data = subAction->data;
    unsigned id = data->GetObject(0);
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (!obj || !obj->AsObject() || !actor)
        return -3;

    CCObject *target = obj->AsObject();
    CCPlaceable *placeable = target->AsPlaceable();
    if (obj->AsObject()->ForScript_IsDead() == 1 && (!placeable || placeable->IsInventoryEmpty()))
        return -3;

    unsigned targetId = target->CGameObject_data.Get();
    if (!Combat::LineOfSight(actor, target, targetId, 0))
        return -1;

    if (target->objectType == 10)
    {
        if (placeable->isBodyBag)
        {
            CClientExoApp *app = g_clientExoApp;
            unsigned lootableId = placeable->lootableObjectId;
            CCCreature *creature = app->GetCreatureById(lootableId);
            if (creature)
                creature->MoveLootToBag(placeable);
        }

        short action = static_cast<short>(data->GetInteger(0));
        if (action != placeable->GetAction(0) && action != placeable->GetAction(1))
            return -1;
        placeable->action = action;

        if (actor->objectType == 6 && placeable->trapFlag == 1)
        {
            if (placeable->IsEventEnabled(ScriptConst::EVENT_TYPE_TRAP_TRIGGERED) == 1)
            {
                CCCreature *creator = actor->GetCreature();
                event = new CScriptEvent;
                event->type = ScriptConst::EVENT_TYPE_TRAP_TRIGGERED;
                event->creator = creator->CGameObject_data.Get();
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, creator->CGameObject_data.Get(), id, 10, event);
            }
            return 1;
        }

        if (placeable->IsEventEnabled(ScriptConst::EVENT_TYPE_USE) == 1)
        {
            Math::Vector4f delta, direction;
            __m128 actorPosition = _mm_load_ps(&actor->position.x);
            __m128 targetPosition = _mm_load_ps(&placeable->position.x);
            delta.v = _mm_sub_ps(actorPosition, targetPosition);
            Vector3::Normalized(&direction, &delta);
            int side = Vector3::Dot3(&placeable->orientation.x, &direction.x) >= 0.0f;
            event = new CScriptEvent;
            event->type = ScriptConst::EVENT_TYPE_USE;
            event->creator = actor->CGameObject_data.Get();
            event->SetInteger(0, side);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, actor->CGameObject_data.Get(), id, 10, event);
        }
    }
    return 1;
}

// FUNCTION: 0x007A7C00 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::erase
// FUNCTION: 0x007A7EC0 std::_Tree<std::_Tmap_traits<unsigned int,std::pair<unsigned int,unsigned int> > >::erase
// FUNCTION: 0x007A83C0
void CCItem::AddReservationIfAbsent(unsigned int id)
{
    if (reservations.IndexOf(id) == -1)
        reservations.push_back(id);
}

static inline CDataArrays *ActionData(SubAction *subAction)
{
    return subAction->data;
}

// FUNCTION: 0x007A83F0
int CSSubActionHandler::UseAbilityPending(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }

    int command = ActionData(subAction)->GetInteger(0);
    int ability = ActionData(subAction)->GetInteger(1);
    const Vector3f *position = ActionData(subAction)->GetVector(0);
    Math::Vector4f targetPosition;
    targetPosition.x = position->x;
    targetPosition.y = position->y;
    targetPosition.z = position->z;
    int targetId = ActionData(subAction)->GetObject(0);
    int itemId = ActionData(subAction)->GetObject(1);

    CScriptEvent *created = new CScriptEvent();
    CScriptEvent *event = created;
    unsigned int ownerId = owner->CGameObject_data.Get();
    created->creator = ownerId;
    event->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
    event->SetInteger(0, command);
    event->SetInteger(1, ability);
    event->SetVector(0, &targetPosition);
    event->SetObject(0, ownerId);
    event->SetObject(1, targetId);
    creature->SetItemObjectForAbility(event, ability, itemId, 2);
    creature->RunEventScript(event);

    int result = creature->commandResult;
    CCCreatureStats *stats = creature->stats.Get();
    if (stats != 0)
    {
        stats->SetAbilityGuiAttribute(ability, 0);
        if (GetAbilityType(ability, 0) == 4)
        {
            CCItem *item = g_clientExoApp->GetItemById(itemId);
            if (item != 0)
            {
                unsigned int itemOwner = item->ownerId;
                if (itemOwner != creature->CGameObject_data.Get())
                {
                    CCParty *party = g_clientExoApp->GetParty();
                    if (itemOwner != party->CGameObject_data.Get() || !creature->IsActivePartyMember())
                    {
                        return -1;
                    }
                }
                int stackSize = item->stackSize.Get();
                if (item->GetReservationCount() >= stackSize)
                {
                    if (!item->HasReservation(creature->CGameObject_data.Get()))
                    {
                        return -1;
                    }
                }
                item->AddReservationIfAbsent(creature->CGameObject_data.Get());
            }
        }
    }

    if (result == 1)
    {
        int flags = 0;
        g_rules->GetInt(1, ability, 0xd97c90c5, &flags);
        CDataArrays *preparation = new CDataArrays(*ActionData(subAction));
        preparation->SetFlag(0, 0);
        creature->AddSubAction(7, preparation, 0, 1, 0);
        CDataArrays *useAbility = new CDataArrays(*ActionData(subAction));
        useAbility->SetFlag(0, 0);
        useAbility->SetFlag(1, (~flags) & 1);
        creature->AddSubAction(8, useAbility, 0, 1, 0);
        SubActionProgress *progress = owner->GetOrCreateSubActionProgress();
        if (progress != 0)
        {
            progress->subActionType = 0;
            progress->SetValue(0.0f);
            progress->interrupted = 0;
        }
        if (flags & 1)
        {
            CCObject *target = g_clientExoApp->GetObjectById(targetId);
            QueueAimFireIfSeen(creature, target, &targetPosition);
        }
        FormPackage::AcquireForAbility(ability);
        return 1;
    }

    return -1;
}

// FUNCTION: 0x007A87C0
int CSSubActionHandler::Swing(SubAction *sa, CCObject *command)
{
    CCCreature *c = command->GetCreature();
    if (c != 0 && c->IsDead() != 1)
    {
        if (c->GetEffectsFlags() & 4)
            return -8;
        unsigned int attackerId = c->CGameObject_data.Get();

        if (sa->data->GetFlag(0) == 0)
        {
            unsigned int targetId = sa->data->GetObject(0);
            CCObject *t = g_clientExoApp->GetObjectById(targetId);
            if (t == 0 || t->ForScript_IsDead() != 0)
                return -7;
            if (!c->InStrikingReach(t))
                return -1;
            Math::Vector4f n = NormalizeSwingVec4(t->position - c->position);
            if (fabs(Vector3::Elevation(&n)) > 60.0)
                return -1;
            if (!Combat::LineOfSight(c, t, targetId, 0))
                return -1;
            CCCreature *cc = c->GetCreature();
            int anim = 0;
            if (cc != 0)
            {
                int swing;
                int wield;
                int v = sa->data->GetInteger(2);
                if (v == 0)
                {
                    cc->SignalAttackPending(targetId);
                    if (!cc->GetSwingResults(&swing, &wield))
                        return -1;
                }
                else
                {
                    swing = v;
                    wield = 3;
                }
                if (swing != 0)
                {
                    ECBase::ECDynArray<int> v1(0);
                    ECBase::ECDynArray<int> v2(0);
                    ECBase::ECDynArray<int> v3(0);
                    v2.push_back(swing);
                    v1.push_back(wield);
                    unsigned int animationId = combatAnimPicker.PickAnimation(&v1, &v2, &v3, attackerId);
                    int row = 0;
                    C2DASource *table = g_rules->gdaStore->FindTable(0x68);
                    if (table != 0)
                        table->GetIntByRowId(animationId, 0x7a868a6a, &row);
                    anim = cc->PlayAttackAnimationRow(row);
                }
            }
            sa->durationMs = anim;
            if (anim > 0)
            {
                sa->data->SetFlag(0, 1);
                CCCreature *tc = t->GetCreature();
                if (tc != 0 && (tc->combatData == 0 || c->CGameObject_data.Get() != tc->combatData->attackTargetId ||
                                !tc->IsRootMotionLunging()))
                {
                    Math::Vector4f spot(0.0f, 0.0f, 0.0f);
                    int id = c->CGameObject_data.Get();
                    if (t->MeleeRingSpot(id, &spot, 0.0f, true, 0))
                    {
                        const Math::Vector4f delta = c->position - spot;
                        if (Vector3::Magnitude(delta) > 0.25f)
                        {
                            Math::Vector4f strike;
                            Math::Vector4f *p = t->GetStrikePoint(&strike, &c->position);
                            const Math::Vector4f direction = NormalizeSwingVec4(*p - spot);
                            if (Vector3::AngleBetween(&c->orientation, &direction) < 30.0)
                                cc->StartRootMotionLunge(&spot.v);
                        }
                    }
                    else
                        return -5;
                }
            }
        }
        return RemainingMs(sa) <= 0;
    }
    return -1;
}

// v *= s, through three named products
static inline void ScaleInPlace(Math::Vector4f &v, float s)
{
    const float sx = s * v.x;
    const float sy = s * v.y;
    const float sz = s * v.z;
    v.x = sx;
    v.y = sy;
    v.z = sz;
}

// FUNCTION: 0x007A8C20
int CSSubActionHandler::Drive(SubAction *subAction, CCObject *owner)
{
    unsigned int id;
    CCCreature *creature = owner->GetCreature();
    if (creature != 0)
    {
        if (!creature->IsDead())
        {
            if (this->MoveBlockedByHoldPosition(creature))
            {
                return -8;
            }
            if (creature->Area() != 0)
            {
                MovementPath *path = creature->Movement();
                if (path != 0 && subAction->data != 0)
                {
                    Math::Vector4f direction;
                    Math::Vector4f position;
                    __declspec(align(16)) Vector3 facing; // 16-aligned slot (0x44), 12 bytes used
                    CDataArrays *arrays = subAction->data;
                    arrays->GetVector(0);
                    float movementAngle = arrays->GetFloat(0);
                    float facingAngle = arrays->GetFloat(1);
                    bool started = arrays->GetFlag(0) != 0;
                    bool moving = arrays->GetFlag(1) != 0;
                    bool restart = arrays->GetFlag(2) != 0;
                    position.x = owner->position.x;
                    position.y = owner->position.y;
                    position.z = owner->position.z;
                    MovementController *controller = &creature->movementController;
                    bool steer;
                    if (restart || !started || controller->state == 1)
                    {
                        steer = true;
                    }
                    else
                    {
                        steer = false;
                        if (controller->state == 2)
                        {
                            steer = true;
                        }
                    }
                    arrays->SetFlag(2, 0);
                    if (creature->GetParty() != 0)
                    {
                        if (steer)
                        {
                            id = creature->CGameObject_data.Get();
                            int controlledId = ControlledCreatureId(creature->GetParty());
                            steer = true;
                            if (controlledId == id)
                            {
                                goto decided;
                            }
                        }
                        steer = false;
                    }
                decided:
                    if (!started)
                    {
                        arrays->SetFlag(0, 1);
                        path->LiftObstacle();
                        int mode = arrays->GetInteger(2);
                        this->SetWeaponState(creature, mode, 1);
                        creature->stats.Get()->CheckModalAbilities(1, 0, 0);
                        if (creature->GetParty() != 0)
                        {
                            creature->GetParty()->ForceReplan();
                        }
                    }
                    if (steer)
                    {
                        Vector3::FromAngle(&direction.x, movementAngle);
                        Vector3::FromAngle(&facing.x, facingAngle);
                        controller->SetDesiredDirection(&direction);
                        controller->SetDesiredFacing(&facing.x);
                        controller->driven = true;
                        controller->SetMoving(moving);
                        float fx = facing.x * 0.1f;
                        float fy = facing.y * 0.1f;
                        float fz = facing.z * 0.1f;
                        direction.x = fx;
                        direction.y = fy;
                        direction.z = fz;
                        direction.v = _mm_add_ps(position.v, direction.v);
                        id = -1;
                        if (creature->IsWithinCombatApproachRange(&id, &direction, true))
                        {
                            controller->SetMoveTarget(id, true);
                        }
                        else
                        {
                            controller->ClearMoveTarget();
                        }
                    }
                    CreatureList list(0);
                    Math::Vector4f dir;
                    HandleCreaturesInTheWay(
                        arrays, creature, reinterpret_cast<Math::Vector4f *>(Vector3::FromAngle(&dir.x, movementAngle)),
                        &list);
                    arrays->SetVector(0, &position);
                    if (controller->state == 0)
                    {
                        if (creature->GetParty() != 0)
                        {
                            creature->GetParty()->ForceReplan();
                        }
                        creature->PlaceObstacle();
                        controller->ClearMoveTarget();
                        return 1;
                    }
                    return 0;
                }
            }
        }
    }
    return -3;
}

// FUNCTION: 0x007A8FF0
void __cdecl CSSubActionHandler::CreaturesInTheWayInCombat(CCCreature *creature, const Math::Vector4f *dir)
{
    Math::Vector4f pos;
    {
        float x = dir->x;
        float y = dir->y;
        float zero = 0.0f;
        float len = sqrtf(y * y + x * x + zero * zero);
        Math::Vector4f n;
        Vector3::Normalized(&n, dir);
        ScaleInPlace(n, s_blockerProbeStepMax < len ? s_blockerProbeStepMax : len);
        _mm_store_ps(&pos.x, _mm_add_ps(creature->position.v, n.v));
    }
    {
        CreatureList blockers(0);
        CCArea *area = creature->Area();
        if (area != 0)
        {
            area->CreaturesInTheWay(creature, &pos, 0, &blockers);
            ReactToCreatureInTheWay(creature, &blockers);
        }
    }
}

static inline bool HasCombatState(const int &state)
{
    return state != 0;
}

static inline const ObjectTimer &Timer(const CCCreature &creature)
{
    return *creature.objectTimer;
}

static inline int GetMoveTargetId(const MovementController &controller)
{
    return controller.moveTargetId;
}

// FUNCTION: 0x007A9130
int CSSubActionHandler::MoveUpdate(CCCreature *creature, CDataArrays *data, float radius, int flags)
{
    static const double s_stalledMoveDistanceSquared = 0.00039999998989515007;
    static bool s_reactToBlockersInCombat = true;
    MovementPath *path = creature->Movement();
    CCArea *area = creature->Area();
    if (!path || !area)
        return FilterMoveResult(creature, -3);
    if (path->inTheWayState == 4)
        return FilterMoveResult(creature, 0);
    bool moving = data->GetFlag(0) != 0;
    bool repath = data->GetFlag(3) != 0;
    bool failed = data->GetFlag(4) != 0;
    std::pair<Math::Vector4f, Math::Vector4f> goalAndPrevious;
    Math::Vector4f &goal = goalAndPrevious.first;
    Math::Vector4f direction;
    unsigned int approachTarget;
    const Vector3f *v = data->GetVector(1);
    goal.x = v->x;
    goal.y = v->y;
    goal.z = v->z;
    v = data->GetVector(4);
    direction.x = v->x;
    direction.y = v->y;
    direction.z = v->z;
    Math::Vector4f *dir = 0;
    if (flags & 8)
        dir = &direction;
    if (path->inTheWayState == 2)
        repath = true;
    if (repath || !moving || failed)
    {
        bool held = false;
        if (repath)
        {
            if (path->inTheWayState != 2)
            {
                data->SetInteger(1, 0);
                data->SetFlag(8, 1);
            }
            if (moving)
            {
                path->HoldAtWaypoint();
                held = true;
            }
            path->Free();
            path->Reset();
            creature->StopMovement(!moving);
            if (s_reactToBlockersInCombat)
            {
                path->inTheWayState = 3;
                path->inTheWayTimerMs = 200;
            }
        }
        else
            path->Cancel();
        int target = data->GetObject(0);
        path->parameters->moverId = creature->CGameObject_data.Get();
        if (target != -1)
            path->targetId = target;
        path->stopRadius = radius;
        int result = area->RequestPath(creature, &goal, dir);
        data->SetFlag(3, 0);
        if (result == 5 || result == 8)
        {
            creature->StopMovement(true);
            return FilterMoveResult(creature, -4);
        }
        if (result != 1)
            data->SetFlag(4, 1);
        else
            data->SetFlag(4, 0);
        if (result != 1)
        {
            if (result == 6)
            {
                path->HoldAtWaypoint();
                creature->StopMovement(false);
                return FilterMoveResult(creature, -9);
            }
            if (result == 4)
            {
                if (moving && held)
                    path->FinishDirectPath();
                data->SetFlag(0, 1);
                data->SetVector(2, &creature->position);
                data->SetInteger(0, 0);
                return FilterMoveResult(creature, 0);
            }
        }
        if (!path->NextWaypoint() || !creature->movementController.IsMoving())
        {
            MovementController &controller = creature->movementController;
            controller.driven = false;
            bool run = false;
            bool walking = data->GetFlag(1) != 0;
            if ((walking || HasCombatState(creature->combatData->combatState)) && !controller.suppressRun &&
                path->IsLongPath(2.0f))
                run = true;
            controller.SetMoving(run);
        }
    }
    if (flags & 2)
    {
        data->SetFlag(0, 1);
        int result = 0;
        MovementController &controller = creature->movementController;
        bool combatApproach = data->GetFlag(2) != 0;
        approachTarget = -1;
        if (!combatApproach && creature->IsWithinCombatApproachRange(&approachTarget, &goal, false))
            controller.SetMoveTarget(approachTarget, true);
        else
            controller.ClearMoveTarget();

        MoveUpdateFrame frame;
        frame.milliseconds = Timer(*creature).deltaMilliseconds;
        CCArea *frameArea = creature->GetArea();
        CClientExoApp *app = g_clientExoApp;
        frame.area = frameArea;
        frame.position.v = creature->position.v;
        frame.direction.v = creature->orientation.v;
        frame.target = app->GetObjectById(GetMoveTargetId(creature->movementController));
        if (!controller.visible)
        {
            controller.Update(&frame);
            creature->SetPosition(&frame.position, false);
            creature->SetOrientation(&frame.direction);
        }
        v = data->GetVector(2);
        goalAndPrevious.second.x = v->x;
        goalAndPrevious.second.y = v->y;
        goalAndPrevious.second.z = v->z;
        int waypoint = path->NextWaypoint();
        data->SetVector(2, &frame.position);
        data->SetInteger(0, waypoint);
        Math::Vector4f delta;
        Math::Vector4f *point = path->GetWaypoint(&delta, waypoint);
        delta.v = _mm_sub_ps(point->v, creature->position.v);
        if (creature->IsInCombat())
        {
            if (s_reactToBlockersInCombat)
                CreaturesInTheWayInCombat(creature, &delta);
        }
        else
        {
            CreatureList list(0);
            int r = HandleCreaturesInTheWay(data, creature, &delta, &list);
            if (r == 1)
                ReactToCreatureInTheWay(creature, &list);
            else if (r == 2)
                return FilterMoveResult(creature, 1);
        }
        KeepWalkerOutOfConversation(creature, creature->orientation);
        float band = data->GetFloat(2);
        unsigned char within = SubActions::WithinBand(&frame.position, &goal, band, 0.0f);
        int checkSight = data->GetFlag(7);
        if (within && checkSight)
        {
            CCObject *object = g_clientExoApp->GetObjectById(data->GetObject(0));
            int sight;
            if (object)
            {
                int objectId = object->CGameObject_data.Get();
                sight = Combat::LineOfSight(creature, object, objectId, 0);
            }
            else
                sight = Combat::LineOfSightToPoint(creature, &data->GetVector(0)->xyzw, -1);
            if (!sight)
            {
                if ((band -= 1.0) > CCObject::PersonalSpaces(creature, object))
                {
                    data->SetFloat(2, band);
                    within = false;
                }
                else
                    result = -6;
            }
        }
        if (!(flags & 4))
        {
            if (result)
                creature->StopMovement(true);
            return FilterMoveResult(creature, result);
        }
        {
            if (within)
            {
                result = 1;
            }
            else
            {
                int standing = data->GetFlag(8);
                Math::Vector4f pos;
                pos.x = creature->position.x;
                pos.y = creature->position.y;
                pos.z = creature->position.z;
                if (Math::Vector4f::DistanceSquaredXY(&pos, &goalAndPrevious.second) < s_stalledMoveDistanceSquared)
                {
                    if (standing == 1 && creature->aiLevel > 1)
                    {
                        int dt = creature->objectTimer->deltaMilliseconds;
                        if (dt < 300)
                        {
                            int elapsed = data->GetInteger(1) + dt;
                            data->SetInteger(1, elapsed);
                            int multiplier = 1;
                            if (!creature->combatData->combatState || !creature->modelOnScreen)
                                multiplier = 2;
                            if (elapsed > multiplier * s_standingLimitMs)
                                result = -4;
                        }
                    }
                }
                else
                {
                    data->SetFlag(8, 1);
                    data->SetInteger(1, 0);
                }
            }
        }
        if (result)
            creature->StopMovement(true);
        return FilterMoveResult(creature, result);
    }
    return FilterMoveResult(creature, 0);
}

// FUNCTION: 0x007A98C0 ChunkPool<SubAction>::ChunkPool

// FUNCTION: 0x007A9950 ECBase::ECDynArray<enum CSSubActionHandler::ProgressType>::ECDynArray(unsigned int)

// FUNCTION: 0x007A99B0
int CSSubActionHandler::MoveToLocation(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (!HasCreatureAndSubAction(creature, subAction))
    {
        return -3;
    }
    CDataArrays *arrays = subAction->data;
    if (!HasData(arrays, creature))
    {
        return -3;
    }
    CCArea *area = creature->Area();
    if (area == 0)
    {
        return -3;
    }
    if (arrays->GetFlag(0) == 0)
    {
        Math::Vector4f goal;
        Math::Vector4f position(creature->position.x, creature->position.y, creature->position.z);
        arrays->SetVector(2, &position);

        const Vector3f *destination = arrays->GetVector(0);
        goal.x = destination->x;
        goal.y = destination->y;
        goal.z = destination->z;
        goal.z = area->GroundHeight(&goal, 0, 0);
        arrays->SetVector(0, &goal);
        arrays->SetVector(1, &goal);
        ClampRangeFloats(arrays);

        double diff = arrays->GetFloat(0) - arrays->GetFloat(1);
        arrays->SetFloat(2, diff < 0.0 ? 0.0 : arrays->GetFloat(0) - arrays->GetFloat(1));
        int mode = arrays->GetInteger(2);

        int hasLineOfSight = 1;
        if (arrays->GetFlag(7) != 0)
        {
            hasLineOfSight = Combat::LineOfSightToPoint(creature, &goal, 0xffffffff);
        }

        unsigned char inRange =
            SubActions::WithinBand(&position, &arrays->GetVector(0)->xyzw, arrays->GetFloat(0), arrays->GetFloat(1));
        if (inRange && hasLineOfSight)
        {
            return 1;
        }

        SetWeaponState(creature, mode, 1);
        creature->stats.Get()->CheckModalAbilities(1, 0, 0);
        SetApproachGoal(creature, arrays, area);
    }
    return MoveUpdate(creature, arrays, 0.05f, 7);
}

static __forceinline void ClearAlternate(MovementController &mc)
{
    MovementPath *path = mc.alternatePath;
    mc.alternateInUse = false;
    if (path)
    {
        delete path;
        mc.alternatePath = 0;
    }
    mc.alternatePath = 0;
}

// FUNCTION: 0x007A9BD0
int CSSubActionHandler::MoveToMultiLocations(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (!HasCreatureAndSubAction(creature, subAction))
        return -3;
    CDataArrays *data = subAction->data;
    if (!HasData(data, creature))
        return -3;
    CCArea *area = creature->Area();
    if (!area)
        return -3;

    int count = data->GetInteger(4);
    if (!data->GetFlag(0))
    {
        Math::Vector4f position;
        position.x = creature->position.x;
        position.y = creature->position.y;
        position.z = creature->position.z;
        data->SetVector(2, &position);
        data->SetFlag(3, 1);
        data->SetFlag(4, 1);
        data->SetFlag(14, 1);
        float maximum = data->GetFloat(0);
        float minimum = data->GetFloat(1);
        if (count > 0)
        {
            int i = 5;
            int remaining = count;
            do
            {
                const Vector3f *v = data->GetVector(i);
                Math::Vector4f point;
                point.x = v->x;
                point.y = v->y;
                point.z = v->z;
                Math::Vector4f goal;
                PlainApproachGoal(&goal, area, creature, &point, minimum, maximum);
                data->SetVector(i, &goal);
                ++i;
            } while (--remaining);
        }
        ClampRangeFloats(data);
        double diff = data->GetFloat(0) - data->GetFloat(1);
        data->SetFloat(2, diff < 0.0 ? 0.0 : data->GetFloat(0) - data->GetFloat(1));
        ClearAlternate(creature->movementController);
    }

    int current = data->GetInteger(5);
    bool loop = data->GetFlag(15) != 0;
    bool last = !loop && current == count - 1;
    int index = current + 5;
    data->SetVector(1, &data->GetVector(index)->xyzw);
    int result = MoveUpdate(creature, data, 0.05f, 7);
    bool flag = data->GetFlag(4) != 0;

    if (!last && !flag)
    {
        const Vector3f *v = data->GetVector(index);
        Math::Vector4f point;
        point.x = v->x;
        point.y = v->y;
        point.z = v->z;
        float distance = data->GetFloat(2);
        if ((loop || current < count - 1) && 1.5 > distance)
            distance = 1.5f;
        bool reached = result != 0;
        if (reached || SubActions::WithinBand(&creature->position, &point, distance, 0.0f))
        {
            CScriptEvent *event = new CScriptEvent();
            event->type = ScriptConst::EVENT_TYPE_REACHED_WAYPOINT;
            event->creator = creature->CGameObject_data.Get();
            event->SetInteger(0, current);
            event->SetInteger(1, count);
            creature->RunEventScript(event);
            ++current;
            if (loop && current == count)
                current = 0;
            if (current < count)
            {
                data->SetInteger(5, current);
                if (!reached && static_cast<unsigned char>(creature->movementController.HasAlternatePath()))
                {
                    creature->movementController.AdoptAlternatePath();
                    creature->movementController.SelectPrimaryPath();
                    data->SetFlag(4, data->GetFlag(14));
                    return 0;
                }
                data->SetFlag(3, 1);
                data->SetFlag(4, 1);
                data->SetInteger(6, current);
                return 0;
            }
            return 1;
        }

        int next = data->GetInteger(6);
        bool flag14 = data->GetFlag(14) != 0;
        int prev = next - 1;
        bool advanced = false;
        if (prev < 0)
            prev += count;
        if (current != next)
        {
            if (current != prev || !flag14)
            {
                goto done;
            }
        }
        else
        {
            advanced = true;
            ++next;
            if (loop && next == count)
                next = 0;
            flag14 = true;
            data->SetFlag(14, 1);
        }
        if (next >= count)
            goto done;
        data->SetInteger(6, next);
        if (advanced)
            data->SetFlag(3, 1);
        else
            data->SetFlag(3, 0);
        data->SetFlag(4, flag14);
        MovementController *movement = &creature->movementController;
        movement->CreateAlternatePath();
        data->SetVector(4, &data->GetVector(index)->xyzw);
        data->SetVector(1, &data->GetVector(next + 5)->xyzw);
        if (MoveUpdate(creature, data, 0.05f, 9))
            return result;
        {
            bool moved = data->GetFlag(4) != 0;
            data->SetFlag(14, moved);
        }
        data->SetFlag(4, 0);
        movement->SelectPrimaryPath();
        return 0;
    }
done:
    if (result)
        ClearAlternate(creature->movementController);
    return result;
}

// FUNCTION: 0x007AA200
int CSSubActionHandler::ApproachRanged(SubAction *subAction, CCObject *owner)
{
    float zero = 0.0f;
    CCCreature *creature = owner->GetCreature();
    if (!HasCreatureAndSubAction(creature, subAction))
    {
        return -3;
    }
    CDataArrays *data = subAction->data;
    if (!HasData(data, creature))
    {
        return -3;
    }
    CCObject *target = g_clientExoApp->GetObjectById(data->GetObject(0));
    float dist = data->GetFloat(4);
    int allowDead = data->GetFlag(0xd);
    if (!ApproachTargetValid(target, creature, dist, allowDead))
    {
        return -7;
    }
    CCArea *area = creature->Area();
    if (!area)
    {
        return -3;
    }
    Math::Vector4f targetPosition;
    const Math::Vector4f &position = target->position;
    targetPosition.x = position.x;
    targetPosition.y = position.y;
    targetPosition.z = position.z;
    data->SetVector(0, &targetPosition);
    if (data->GetFlag(0) == 0)
    {
        float seconds = data->GetFloat(5);
        if (seconds > zero)
        {
            int durationMs = static_cast<int>(seconds * 1000.0);
            creature->approachTimer = durationMs;
            creature->approachTimerActive = durationMs > 0;
        }
        Math::Vector4f creaturePosition;
        creaturePosition.x = creature->position.x;
        creaturePosition.y = creature->position.y;
        creaturePosition.z = creature->position.z;
        data->SetVector(2, &creaturePosition);
        data->SetVector(1, &targetPosition);
        data->SetVector(3, &targetPosition);
        ClampRangeFloats(data);
        double maximum = data->GetFloat(0);
        double difference = maximum - data->GetFloat(1);
        data->SetFloat(2, difference < zero ? 0.0 : data->GetFloat(0) - data->GetFloat(1));
        int mode = data->GetInteger(2);
        int hasLineOfSight = 1;
        if (data->GetFlag(7))
        {
            unsigned int targetId = target->CGameObject_data.Get();
            hasLineOfSight = Combat::LineOfSight(creature, target, targetId, 0);
        }
        unsigned char approach = data->GetFloat(4) == 0.0f;
        unsigned char withinBand =
            SubActions::WithinBand(&creaturePosition, &target->position, data->GetFloat(0), data->GetFloat(1));
        if ((approach & withinBand) && hasLineOfSight)
        {
            return 1;
        }
        SetWeaponState(creature, mode, 1);
        creature->stats.Get()->CheckModalAbilities(1, 0, 0);
        if (!SetApproachGoal(creature, data, area))
        {
            return -4;
        }
    }
    else
    {
        if (data->GetFlag(5) == 0 && ApproachGoalMoved(creature, data, &creature->movementController))
        {
            data->SetVector(3, &targetPosition);
            data->SetVector(1, &targetPosition);
            if (!SetApproachGoal(creature, data, area))
            {
                return -4;
            }
        }
        if (ApproachTimedOut(creature, data))
        {
            return -10;
        }
    }
    return MoveUpdate(creature, data, 0.05f, 7);
}

// FUNCTION: 0x007AA560
int CSSubActionHandler::ApproachMelee(SubAction *action, CCObject *owner)
{
    static const float s_pathShortcutBudgetSeconds = 0.003f;
    CCCreature *creature = owner->GetCreature();
    if (!HasCreatureAndSubAction(creature, action))
        return -3;
    CDataArrays *data = action->data;
    if (!HasData(data, creature))
        return -3;
    unsigned id = data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    if (!ApproachTargetValid(target, creature, 0.0f, 0))
        return -7;
    CCArea *area = creature->Area();
    if (!area)
        return -3;
    float distance = data->GetFloat(3);
    bool isCreature = target->GetCreature() != 0;
    Math::Vector4f spot(0.0f, 0.0f, 0.0f);
    if (isCreature)
    {
        unsigned int targetId = creature->CGameObject_data.Get();
        if (!target->MeleeRingSpot(targetId, &spot, distance, true, 0))
            return -5;
        data->SetVector(0, &spot);
    }
    else
    {
        data->SetVector(0, &target->position);
    }
    if (!data->GetFlag(0))
    {
        float seconds = data->GetFloat(5);
        if (seconds > 0.0f)
        {
            int ms = static_cast<int>(seconds * 1000.0);
            creature->approachTimer = ms;
            creature->approachTimerActive = ms > 0;
        }
        if (isCreature)
        {
            data->SetVector(3, &spot);
        }
        else
        {
            data->SetVector(3, &target->position);
            unsigned int targetId = creature->CGameObject_data.Get();
            if (!target->MeleeRingSpot(targetId, &spot, distance, true, 0))
                return -5;
            data->SetInteger(3, 1500);
        }
        data->SetVector(1, &spot);
        if (target->InMeleeReach(creature, &spot))
            return 1;
        int weaponState = data->GetInteger(2);
        SetWeaponState(creature, weaponState, 1);
        creature->stats.Get()->CheckModalAbilities(1, 0, 0);
        data->SetVector(2, &creature->position);
        data->SetFloat(2, 0.0f);
        SetApproachGoal(creature, data, area);
    }
    else
    {
        if (creature->GetEffectsFlags() & 1)
            return -8;
        bool refresh = false;
        if (!isCreature)
        {
            if (target->AsPlaceable() && target->AsPlaceable()->baseType != 1)
            {
                spot.v = data->GetVector(1)->simd;
                if (target->InMeleeReach(creature, &spot))
                    return 1;
            }
            int timer = data->GetInteger(3) - creature->objectTimer->deltaMilliseconds;
            if (timer < 0)
            {
                refresh = true;
                timer = 1500;
            }
            data->SetInteger(3, timer);
        }
        if (refresh || ApproachGoalMoved(creature, data, &creature->movementController))
        {
            bool moved = true;
            if (!isCreature)
            {
                data->SetInteger(3, 1500);
                const Vector3f *old = data->GetVector(1);
                unsigned int targetId = creature->CGameObject_data.Get();
                if (!target->MeleeRingSpot(targetId, &spot, distance, true, 0))
                    return -5;
                Math::Vector4f delta;
                delta.v = _mm_sub_ps(old->simd, spot.v);
                moved = Vector3::LengthSquared2D(&delta) > 0.01f;
            }
            if (moved)
            {
                data->SetVector(1, &spot);
                SetApproachGoal(creature, data, area);
                if (isCreature)
                {
                    data->SetVector(3, &data->GetVector(1)->xyzw);
                    if (creature->Movement()->LookAheadApproach(creature->position, spot, s_pathShortcutBudgetSeconds))
                        data->SetFlag(3, 0);
                }
                else
                {
                    data->SetVector(3, &target->position);
                }
            }
        }
        if (ApproachTimedOut(creature, data))
            return -10;
    }
    int result = MoveUpdate(creature, data, 0.05f, 7);
    if (result == -9 && creature->PathBlocker() == static_cast<int>(id) && !isCreature)
    {
        unsigned int targetId = creature->CGameObject_data.Get();
        if (!target->MeleeRingSpot(targetId, &spot, distance, true, 1))
            return -5;
        data->SetVector(1, &spot);
        SetApproachGoal(creature, data, area);
        data->SetInteger(3, 1500);
        creature->Movement()->FinishDirectPath();
        return 0;
    }
    return result;
}

// FUNCTION: 0x007AAA50
CombatAnimPicker::CombatAnimPicker() : lastPickByAttacker(std::pair<unsigned int, unsigned int>())
{
}

// FUNCTION: 0x007AAAD0
CombatAnimPicker::~CombatAnimPicker()
{
}

// FUNCTION: 0x007AAB60
CSSubActionHandler::~CSSubActionHandler()
{
    if (handlers != 0)
    {
        delete[] handlers;
        handlers = 0;
    }
    if (commandSteps != 0)
    {
        delete[] commandSteps;
        commandSteps = 0;
    }
    pool.ReleaseAll();
}

// FUNCTION: 0x007AAC10
int CSSubActionHandler::ExecuteEffect(SubAction *action, CCObject *owner)
{
    if (!owner || !action || !action->data)
        return -1;
    CDataArrays *data = action->data;
    int result = 0;
    if (owner->effectList)
    {
        CGameEffect *effect = owner->effectList->GetTopAnimationEffect();
        bool active = false;
        int priority = data->GetInteger(2);
        if (effect)
            active = effect->GetAnimationPriority() >= priority;
        int type = data->GetInteger(0);
        if (active)
        {
            CDataArrays *initialParams = &effect->engineParams;
            int anim = effect->GetAnimation();
            if (!initialParams->GetFlag(0))
                anim = owner->SkipToStateLoop(owner->GetNextAnimation(), anim);
            bool first = data->GetFlag(0) == 1;
            bool sync = data->GetFlag(3) == 1;
            int next = owner->GetNextAnimation();
            int newType = effect->effectType;
            if (type != newType || first)
            {
                if (sync)
                {
                    int creator = data->GetObject(3);
                    int partner = data->GetObject(2);
                    int ability = data->GetInteger(5);
                    EffectMatcherVector matchers(&EffectMatcherVector::AbilityIs, ability, false);
                    matchers.push_back(EffectMatcher(&EffectMatcherVector::CreatorIs, creator, false));
                    CCCreature *other = g_clientExoApp->GetCreatureById(partner);
                    if (other)
                    {
                        other->RemoveMatchingEffects(&matchers, false);
                        int restoreAnim = partner == creator ? 1 : 0x107;
                        other->Play(restoreAnim, 1.0f, 2.5f, false);
                        SyncAlign *align = &other->syncAlign;
                        align->partnerId = -1;
                        if (align->IsRatePositive())
                            align->ReverseIfPositive();
                    }
                    CCCreature *creature = owner->GetCreature();
                    if (creature)
                    {
                        EffectMatcherVector ownMatchers(&EffectMatcherVector::AbilityIs, ability, false);
                        ownMatchers.push_back(EffectMatcher(&EffectMatcherVector::CreatorIs, creator, false));
                        creature->RemoveMatchingEffects(&ownMatchers, false);
                        SyncAlign *align = &creature->syncAlign;
                        int restoreAnim = partner == creator ? 0x107 : 1;
                        align->partnerId = -1;
                        next = restoreAnim;
                        if (align->IsRatePositive())
                            align->ReverseIfPositive();
                    }
                }
                data->SetInteger(2, 0);
                data->SetInteger(1, 0);
                data->SetObject(1, -1);
                data->SetObject(0, -1);
                data->SetFlag(0, 0);
                data->SetFlag(1, 0);
                data->SetFlag(2, 0);
                int abilityId = effect->abilityId;
                data->SetInteger(5, abilityId);
                data->SetObject(2, owner->SyncPartner(effect));
                int creatorId = effect->creatorId;
                data->SetObject(3, creatorId);
                sync = effect->IsSync();
                data->SetFlag(3, sync);
                CCCreature *creature = owner->GetCreature();
                if (creature && !sync)
                {
                    creature->syncAlign.ReverseIfPositive();
                    creature->syncAlign.StopPartnerRate();
                }
                bool wasManual = data->GetFlag(5) == 1;
                if (wasManual && effect->engineParams.GetInteger(0) != 1)
                {
                    CCCreature *manual = owner->GetCreature();
                    if (manual)
                    {
                        manual->AdjustControllerInteractionCount(true);
                        manual->EndManualPlacement();
                        data->SetFlag(5, 0);
                    }
                }
                if (type == 8)
                    owner->SetAnimationPaused(false);
                type = effect->effectType;
                data->SetInteger(0, type);
                if (type == 8)
                {
                    owner->SetAnimationPaused(true);
                    creature->Play(next, 1.0f, 2.5f, false);
                }
                else if (anim)
                {
                    unsigned flags = owner->GetEffectsFlags();
                    if (!sync && (flags & 5) && GdaTables::GetAnimState(owner->GetNextAnimation()) == 1)
                        anim = 3;
                    CCCreature *actor = owner->GetCreature();
                    if (actor)
                    {
                        if (effect->engineParams.GetFlag(1) != 1)
                        {
                            int sourceId = effect->creatorId;
                            CCCreature *creator = g_clientExoApp->GetCreatureById(sourceId);
                            ECBase::ECString tree("");
                            if (creator)
                            {
                                int id = creator->CGameObject_data.Get();
                                if (id != actor->CGameObject_data.Get() && creator->GetSyncTreeName(&tree))
                                    actor->ApplyAnimationTree(1, &tree, 1);
                            }
                        }
                        else
                            effect->engineParams.SetFlag(1, 0);
                        actor->FillCastRecordFromEffect(effect);
                        if (sync)
                            actor->syncAlign.partnerId = owner->SyncPartner(effect);
                    }
                    if (!owner->IsAnimationLooping(anim))
                    {
                        if (!effect->engineParams.GetFlag(0))
                        {
                            if (!effect->engineParams.GetInteger(3))
                                PlayEffectOneShotPlaced(owner, action, effect);
                            else
                            {
                                int length = owner->AnimationStepLength(anim);
                                int duration = action->elapsedMs + length;
                                action->durationMs = duration;
                                if (actor)
                                {
                                    CAppearance *appearance = actor->appearance;
                                    unsigned short appearanceType = appearance->appearanceType;
                                    switch (appearanceType)
                                    {
                                    case 0x4e29:
                                        owner->Play(anim, 1.0f, -3.0f, false);
                                        goto playedEffect;
                                    }
                                }
                                owner->Play(anim, 1.0f, 2.5f, false);
                            playedEffect:;
                            }
                        }
                        else
                        {
                            effect->engineParams.SetFlag(0, 0);
                            int length = owner->AnimationStepLength(anim);
                            int duration = action->elapsedMs + length;
                            action->durationMs = duration;
                        }
                        if (effect->engineParams.GetFlag(2) != 1)
                        {
                            if (effect->engineParams.GetInteger(0) == 1 && !wasManual)
                            {
                                CCCreature *manual = owner->GetCreature();
                                if (manual)
                                {
                                    data->SetFlag(5, 1);
                                    manual->AdjustControllerInteractionCount(false);
                                    manual->manualPlacement = 1;
                                }
                            }
                        }
                        else
                        {
                            effect->engineParams.SetFlag(2, 0);
                            data->SetFlag(5, 1);
                        }
                    }
                    else
                    {
                        owner->Play(anim, 1.0f, -2.0f, true);
                        action->durationMs = 0;
                    }
                }
                else
                    result = -1;
            }
            if (effect->durationType == 6)
            {
                if (owner->GetHealth() > 0)
                    owner->SetCurrentHealth(0, 0);
                int anim = owner->GetAnimation()->currentAnimId;
                if (owner->IsAnimationLooping(anim) && GdaTables::GetAnimState(anim) != 1)
                    owner->Play(3, 1.0f, -2.0f, true);
                if (anim != 3 && !owner->visible)
                    owner->Play(3, 1.0f, -2.0f, true);
                CDataArrays *params = &effect->engineParams;
                bool marked = params->GetFlag(3) == 1;
                if (marked)
                    data->SetFlag(1, 1);
                bool dead = data->GetFlag(1) == 1;
                if (dead)
                    params->SetFlag(3, 1);
                int remaining = RemainingMs(action);
                if (!dead && remaining <= 0)
                {
                    data->SetFlag(1, 1);
                    params->SetFlag(3, 1);
                    CScriptEvent *event = new CScriptEvent;
                    event->type = ScriptConst::EVENT_TYPE_DEATH;
                    int creatorId = effect->creatorId;
                    event->creator = creatorId;
                    owner->RunEventScript(event);
                    CCCreature *creature = owner->GetCreature();
                    if (creature)
                    {
                        if (creature->isInParty.Get())
                        {
                            creature->GetParty()->Deselect(creature->CGameObject_data.Get());
                            if (EclipseGame::Get())
                            {
                                ECBase::ECString telemetry;
                                float z = creature->position.z, y = creature->position.y, x = creature->position.x;
                                ECBase::ECString::Format(
                                    &telemetry, L"%ls/%hs/%.2f/%.2f/%.2f", creature->tagText.c_str(),
                                    g_clientExoApp->GetModule()->CurrentArea()->GetResRef().GetBuffer(), x, y, z);
                                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4348524b,
                                                                                             telemetry, 0);
                            }
                        }
                        if (creature->GetDecayBehaviour() != 2)
                            creature->DestroyPhysicsController();
                    }
                }
            }
        }
        else if (priority > 0)
        {
            int anim = data->GetInteger(1);
            int object = data->GetObject(1);
            result = PlayClipOnce(action, owner, anim, object, 0, 0, 0);
        }
        else if (type)
        {
            if (type == 8)
                owner->SetAnimationPaused(false);
            CCCreature *creature = owner->GetCreature();
            int anim = 0;
            if (!data->GetFlag(0))
            {
                if (type == 8)
                    anim = owner->GetAnimation()->currentAnimId;
                else
                {
                    if (data->GetFlag(3) == 1 && creature && creature->syncAlign.AreBothRatesStopped())
                    {
                        anim = 0x107;
                        data->SetFlag(3, 0);
                    }
                    else
                    {
                        data->SetInteger(4, 3);
                        anim = GdaTables::GetAnimTransitionTo(owner->GetPlayingAnimation());
                        if (owner->IsAnimationLooping(anim))
                            anim = GdaTables::GetAnimTransitionTo(anim);
                        if (!owner->HasAnimation(anim))
                            anim = 1;
                    }
                }
            }
            else if (data->GetInteger(4) > 0 && data->GetFlag(3) == 1 && creature &&
                     creature->syncAlign.AreBothRatesStopped())
            {
                anim = 0x107;
                data->SetFlag(3, 0);
                data->SetFlag(0, 0);
            }
            data->SetInteger(4, data->GetInteger(4) - 1 > 0 ? data->GetInteger(4) - 1 : 0);
            if (!owner->IsAnimationLooping(anim))
                result = PlayClipOnce(action, owner, anim, -1, 0, 1, 0);
            else
            {
                owner->Play(anim, 1.0f, -2.0f, true);
                result = 1;
            }
            if (result == 1 && data->GetFlag(5) == 1 && creature)
            {
                data->SetFlag(5, 0);
                creature->AdjustControllerInteractionCount(true);
                creature->EndManualPlacement();
            }
        }
        else
            result = 1;
    }
    return result;
}

// FUNCTION: 0x007AB830
CSSubActionHandler::CSSubActionHandler() : pool(8), progressTypes(0), combatAnimPicker()
{
    handlers = 0;
    commandSteps = 0;
}

// FUNCTION: 0x007AB8D0
void CSSubActionHandler::Initialize()
{
    handlers = new ActionHandler[54];
    for (int i = 0; i < 54; ++i)
        handlers[i] = 0;
    commandSteps = new ActionHandler[43];
    for (int i = 0; i < 43; ++i)
        commandSteps[i] = 0;

    handlers[1] = &CSSubActionHandler::Swing;
    handlers[0xd] = &CSSubActionHandler::AttackPendingTurn;
    handlers[2] = &CSSubActionHandler::ShotPending;
    handlers[3] = &CSSubActionHandler::WaitForAnimationLength;
    handlers[6] = &CSSubActionHandler::AimWait;
    handlers[ProgressType_Conjure] = &CSSubActionHandler::Conjure;
    handlers[8] = &CSSubActionHandler::UseAbility;
    handlers[0xc] = &CSSubActionHandler::Talk;
    handlers[4] = &CSSubActionHandler::ApproachMelee;
    handlers[0xe] = &CSSubActionHandler::MoveToLocation;
    handlers[0x34] = &CSSubActionHandler::MoveToMultiLocations;
    handlers[0xf] = &CSSubActionHandler::ApproachRanged;
    handlers[0x2f] = &CSSubActionHandler::Fly;
    handlers[0x27] = &CSSubActionHandler::TurnToObject;
    handlers[0x28] = &CSSubActionHandler::TurnToPoint;
    handlers[0x2a] = &CSSubActionHandler::Turn;
    handlers[0x10] = &CSSubActionHandler::Drive;
    handlers[0x1b] = &CSSubActionHandler::ForceFollowObject;
    handlers[0x11] = &CSSubActionHandler::DropItem;
    handlers[0x12] = &CSSubActionHandler::PickUpItem;
    handlers[0x13] = &CSSubActionHandler::Equip;
    handlers[0x14] = &CSSubActionHandler::Unequip;
    handlers[0x15] = &CSSubActionHandler::UseObject;
    handlers[0x16] = &CSSubActionHandler::SwitchWeaponSet;
    handlers[0x30] = &CSSubActionHandler::DrawOrSheathe;
    handlers[0x1d] = &CSSubActionHandler::HandleAction1D;
    handlers[0x1e] = &CSSubActionHandler::GiveItem;
    handlers[0x1f] = &CSSubActionHandler::TakeItem;
    handlers[0x20] = &CSSubActionHandler::JumpToObject;
    handlers[0x21] = &CSSubActionHandler::JumpToLocation;
    handlers[0x22] = &CSSubActionHandler::SpeakString;
    handlers[0x23] = &CSSubActionHandler::SpeakStrref;
    handlers[0x24] = &CSSubActionHandler::Wait;
    handlers[0x25] = &CSSubActionHandler::PlayAnimation;
    handlers[5] = &CSSubActionHandler::ApplyOrRemoveAnimationTree;
    handlers[0x29] = &CSSubActionHandler::HandleAction29;
    handlers[0x2c] = &CSSubActionHandler::StayNearObject;
    handlers[0x2d] = &CSSubActionHandler::StayNearObjectBand;
    handlers[0x2e] = &CSSubActionHandler::StayNearLocation;
    handlers[0x31] = &CSSubActionHandler::HandleAction31;
    handlers[0x32] = &CSSubActionHandler::CommandStep;
    handlers[0x33] = &CSSubActionHandler::ExecuteEffect;
    handlers[0x35] = &CSSubActionHandler::InteractWithObject;
    commandSteps[1] = &CSSubActionHandler::AttackPrepare;
    commandSteps[0x19] = &CSSubActionHandler::UseAbilityPending;

    ProgressType conjure = ProgressType_Conjure;
    if (progressTypes.IndexOf(conjure) == -1)
    {
        progressTypes.push_back(conjure);
    }

    ECBase::ECDynArray<int> thirdColumns(0);
    ECBase::ECDynArray<int> firstColumns(0);
    ECBase::ECDynArray<int> secondColumns(0);
    int col = 0xe4d64bce;
    secondColumns.push_back(col);
    col = 0x1de44006;
    firstColumns.push_back(col);
    combatAnimPicker.Load(0x68, &firstColumns, &secondColumns, &thirdColumns);
}

int CSSubActionHandler::HandleAction1D(SubAction *, CCObject *)
{
    return 1;
}

int CSSubActionHandler::HandleAction29(SubAction *, CCObject *)
{
    return 1;
}

int CSSubActionHandler::HandleAction31(SubAction *, CCObject *)
{
    return 1;
}
