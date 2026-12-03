#include "dao_vc8_intrin.h"
#include <windows.h>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <dao_x87.h>
#include <new>
#include <vector>
#include <xutility>

#ifdef GetObject
#undef GetObject
#endif

#include "CCModule.h"
#include "CAppearance.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CSSubActionHandler.h"
#include "CSubActionController.h"
#include "SubAction.h"
#include "SubActionPool.h"
#include "SubActionProgress.h"
#include "SubActions.h"
#include "Abilities.h"
#include "ClampedUnitFloat.h"
#include "FormPackage.h"
#include "CDataArrays.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCCombatData.h"
#include "StringPairEntry.h"
#include "WeaponSetRecord.h"
#include "CCPlaceable.h"
#include "CCArea.h"
#include "CCItem.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "CSAreaList.h"
#include "CGameEffect.h"
#include "CScriptEvent.h"
#include "CRules.h"
#include "AIMaster.h"
#include "Combat.h"
#include "CombatAnimPicker.h"
#include "CombatAnimTable.h"
#include "Command.h"
#include "ClampedUnitFloat.h"
#include "EffectsHolder.h"
#include "SEffectsHolder.h"
#include "MovementPath.h"
#include "MovementParameters.h"
#include "MovementController.h"
#include "MoveUpdateFrame.h"
#include "ObjectTimer.h"
#include "ArrivalPoint.h"
#include "GameModeLoadingData.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "GameModeDialog.h"
#include "ItemMove.h"
#include "ItemPossessor.h"
#include "AnimationPlacement.h"
#include "DeathblowParams.h"
#include "GdaTables.h"
#include "Angle.h"
#include "NameRegistry.h"
#include "AnimBase.h"
#define DAO_ANIMBASE_CLASS_DECLARED
#include "AnimBase/ClipEventsEntry.h"
#undef DAO_ANIMBASE_CLASS_DECLARED
#include "Pathfinding/World.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "Game/ScriptConstants.h"

#ifdef GetObject
#undef GetObject
#endif

#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](
    unsigned int); // out of line in the exe (0x0062F560)
template __declspec(noinline) std::vector<unsigned int>::vector(size_type);
template __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &value);

int __cdecl RandomSymmetric(int n);
unsigned int __cdecl RandomBelow(unsigned int param_1);
int __fastcall ControlledCreatureId(CCParty *party);

extern CRules *g_rules;
extern const float DAT_00B21168;

inline CSubActionController::~CSubActionController()
{
}

// Local stack-frame and vector layout helpers (not game classes)
struct __declspec(align(16)) JumpVectors
{
    Math::Vector4f facing, pos, outPos, d;
    Math::Vector4f scaleDefault, normalPlaceable, scaleCreature, nearest;
    Math::Vector4f normalCreature, normalDefault;
};

struct __declspec(align(16)) AlignedVec4
{
    float x, y, z, w;
};

struct PlainVec3
{
    float x, y, z;
};

struct __declspec(align(16)) JumpLocals
{
    PlainVec3 out;
    int padding[4];
    int flag;
    AlignedVec4 a0, a1, d;
};

struct EffectBuf
{
    int pad[9];
    float f24;
    unsigned char b28;
};

struct ClipRequest
{
    float f00;
    float f04;
    float f08;
    int pad0c;
    float f10;
    float f14;
    unsigned char b18;
    unsigned char p19;
    unsigned char p1a;
    unsigned char p1b;
    int u1c;
    int a20;
    unsigned char b24;
    unsigned char p25;
    unsigned char p26;
    unsigned char p27;
    int c28;
    int d2c;
    unsigned char e30;
    unsigned char p31;
    unsigned char p32;
    unsigned char p33;
    float f34;
    float f38;
    int pad3c;
    float f40;
    float f44;
    float f48;
    int pad4c;
    unsigned char b50;
    unsigned char b51;
    unsigned char p52;
    unsigned char p53;
    int i54;
    float f58;
};

__declspec(align(16)) struct ClipPlacement
{
    unsigned char b00;
    unsigned char b01;
    unsigned short pad02;
    int i04;
    int i08;
    int i0c;
    float f10;
    float f14;
    float f18;
    int i1c;
    float f20;
    float f24;
    unsigned char b28;
};

struct ClipArgs
{
    int partner;          // 0x00
    unsigned char holder; // 0x04
    unsigned char p5, p6, p7;
    int tableId;         // 0x08
    int rowId;           // 0x0c
    unsigned char zeroB; // 0x10
    unsigned char p11, p12, p13;
    float f2;                                 // 0x14
    float f0;                                 // 0x18
    int pad1C;                                // 0x1c
    __declspec(align(16)) Math::Vector4f vec; // 0x20
    unsigned char b1;                         // 0x30
    unsigned char b2;                         // 0x31
    unsigned char p32, p33;
    int reserved34; // 0x34
    float zf;       // 0x38
};

struct __declspec(align(16)) FlyLocation
{
    Math::Vector4f pos, dir;
    int area;
    __forceinline void Set(const Math::Vector4f &p, const Math::Vector4f &d, int a)
    {
        *(__m128 *)&pos = *(__m128 *)&p;
        *(__m128 *)&dir = *(__m128 *)&d;
        area = a;
    }
};

struct __declspec(align(16)) BandState
{
    float outerRange;
    float innerRange;
    CCCreature *creature;
    CSSubActionHandler *self;
};

struct __declspec(align(16)) ZeroVec4
{
    float x, y, z, w;
    ZeroVec4() : x(0), y(0), z(0)
    {
    }
};

struct RawItemMove
{
    int p0, p1, p2, p3, p4, p5, p6, p7;
    int q0, q1, q2, q3, q4, q5, q6, q7;
    int r0, r1, r2, r3, r4, r5, r6, r7;
};

typedef unsigned int ColumnId;
typedef std::vector<unsigned int> CombatColumns;

class ColumnInsertion : public CombatColumns
{
  public:
    static __forceinline void Append(CombatColumns &columns, const ColumnId &value)
    {
        ColumnInsertion &c = static_cast<ColumnInsertion &>(columns);
        unsigned int size = c._Myfirst ? (unsigned int)(c._Mylast - c._Myfirst) : 0u;
        unsigned int capacity = c._Myfirst ? (unsigned int)(c._Myend - c._Myfirst) : 0u;
        if (size < capacity)
        {
            ColumnId *next = c._Mylast;
            *next++ = value;
            c._Mylast = next;
        }
        else
        {
            c.insert(c.end(), value);
        }
    }
};

struct MoveUpdateSnap
{
    Math::Vector4f position;
    Math::Vector4f orientation;
    Math::Vector4f velocity;
    int delta;
    CCArea *area;
    CCObject *target;
};

static __forceinline void InitializeCombatProgress(CSSubActionHandler *self, ColumnId value)
{
    int idx = self->progressTypes.IndexOf(value);
    if (idx == -1)
    {
        self->progressTypes.push_back(value);
    }

    CombatColumns thirdColumns(0);
    CombatColumns firstColumns(0);
    CombatColumns secondColumns(0);
    value = 0xe4d64bce;
    ColumnInsertion::Append(secondColumns, value);
    value = 0x1de44006;
    ColumnInsertion::Append(firstColumns, value);
    self->combatAnimPicker.Load(0x68, &firstColumns, &secondColumns, &thirdColumns);
}

// Same original TU (0x007A1AE0, matched in src/Game/SubAction.cpp):
// InteractWithObject relies on VC8 seeing that RemainingMs preserves EDX.
__declspec(noinline) int __stdcall SubAction::RemainingMs(SubAction *self)
{
    if (self != 0 && self->durationMs > 0)
    {
        return self->durationMs - self->elapsedMs;
    }
    return 0;
}

struct __declspec(align(16)) SwingVec4
{
    float x, y, z, w;
    SwingVec4()
    {
    }
};

static __forceinline SwingVec4 operator-(const SwingVec4 &a, const SwingVec4 &b)
{
    SwingVec4 r;
    *(__m128 *)&r = _mm_sub_ps(*(__m128 *)&a, *(__m128 *)&b);
    return r;
}

// Callee body (matched elsewhere at 0x00451A30): VC8's alias analysis sees
// Normalized does not escape v, allowing Swing (0x007A87C0) to reuse the stack
// slot across Normalized calls.
inline __declspec(noinline) Vector3 *Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = ((Vector3 *)&Vector3f::UnitX());
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

static __forceinline SwingVec4 NormalizeSwingVec4(const SwingVec4 &v)
{
    SwingVec4 r;
    Vector3::Normalized((Vector3 *)&r, (const Vector3 *)&v);
    return r;
}

static __forceinline SwingVec4 SubtractPoint(const SwingVec4 &from, const SwingVec4 &point)
{
    __m128 rhs = _mm_load_ps(&point.x);
    __m128 lhs = _mm_load_ps(&from.x);
    _ReadWriteBarrier();
    SwingVec4 r;
    *(__m128 *)&r = _mm_sub_ps(lhs, rhs);
    return r;
}

static __forceinline SwingVec4 StrikeOffset(const SwingVec4 &from, const SwingVec4 &spot)
{
    __m128 lhs = _mm_load_ps(&from.x);
    _ReadWriteBarrier();
    SwingVec4 r;
    *(__m128 *)&r = _mm_sub_ps(lhs, _mm_load_ps(&spot.x));
    return r;
}

static __forceinline float MagnitudeSwingVec4(const SwingVec4 &v)
{
    return Vector3::Magnitude(*(const Vector3 *)&v);
}

static __forceinline float AngleBetweenSwingVec4(const Vector3 *a, const SwingVec4 &b)
{
    return Vector3::AngleBetween(a, (const Vector3 *)&b);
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
    typedef int(__thiscall * Add41Fn)(void *, CCObject *, unsigned int, float, int, int);
    typedef int(__thiscall * AddWaitFn)(void *, void *, int, int);
    typedef int(__thiscall * AddApproachFn)(void *, void *, unsigned int, int, float, float, int, int);
    reinterpret_cast<Add41Fn>(&CCObject::AddSubAction41)(this, owner, targetId, fVal, value, 1);
    reinterpret_cast<AddWaitFn>(&CCObject::AddWaitSubAction)(this, owner, delayMs, 1);
    reinterpret_cast<AddApproachFn>(&CCObject::AddApproachRangedSubAction)(this, owner, targetId, 1, 0.0f, 0.0f, 0, 0);
    return 0;
}

// FUNCTION: 0x007A1FC0
int CSSubActionHandler::SpeakString(SubAction *subAction, CCObject *owner)
{
    ECBase::ECString text;
    CDataArrays *arrays = subAction->data;
    text = *(ECBase::ECString *)arrays->GetString(0);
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
            int remaining =
                reinterpret_cast<int(__thiscall *)(void *, SubAction *)>(&SubAction::RemainingMs)(this, subAction);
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
    ECBase::ECString name(*(ECBase::ECString *)subAction->data->GetString(0));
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
    float local_4 = data->GetFloat(0);
    float fVar1 = data->GetFloat(1);
    if (local_4 < 0.0f)
    {
        local_4 = 0.0f;
        data->SetFloat(0, 0.0f);
    }
    if (fVar1 < 0.0f)
    {
        fVar1 = 0.0f;
        data->SetFloat(1, fVar1);
    }
    if (fVar1 > local_4)
    {
        data->SetFloat(0, fVar1);
    }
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
    typedef int(__thiscall * RemainingMsWithContext)(void *, SubAction *);
    if (reinterpret_cast<RemainingMsWithContext>(&SubAction::RemainingMs)(this, subAction) <= 0)
    {
        return 1;
    }
    AlignedVec4 pt, delta, out, result;
    AlignedVec4 facing;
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
        _mm_store_ps((float *)&pt,
                     _mm_sub_ps(_mm_load_ps((float *)&target->position), _mm_load_ps((float *)&obj->position)));
        _mm_store_ps((float *)&result,
                     _mm_load_ps((float *)Vector3::Normalized((Vector3 *)&delta, (const Vector3 *)&pt)));
    }
    else
    {
        CDataArrays *arrays = subAction->data;
        Math::Vector4f *p = arrays->GetVector(0);
        pt.x = p->x;
        pt.y = p->y;
        pt.z = p->z;
        if (!Combat::LineOfSightToPoint(obj, &pt.x, 0xffffffff))
            return -1;
        _mm_store_ps((float *)&delta, _mm_sub_ps(_mm_load_ps((float *)&pt), _mm_load_ps((float *)&obj->position)));
        _mm_store_ps((float *)&result,
                     _mm_load_ps((float *)Vector3::Normalized((Vector3 *)&out, (const Vector3 *)&delta)));
    }

    facing.x = obj->orientation.x;
    facing.y = obj->orientation.y;
    facing.z = obj->orientation.z;
    float ang = Vector3::AngleBetweenUnitDegrees(&facing, &result);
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
                __declspec(align(16)) int raw[0x18];
                ItemPossessor *p = (ItemPossessor *)go->GetItemContainer();
                if (p != 0)
                {
                    typedef void *(ItemPossessor::*MoveIntoBuffer)(void *, void *);
                    (p->*reinterpret_cast<MoveIntoBuffer>(&ItemPossessor::MoveItemIn))(raw, item);
                    ((ItemMove *)raw)->~ItemMove();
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
            ItemPossessor *p = (ItemPossessor *)owner->GetItemContainer();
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
bool CSSubActionHandler::MoveBlockedByHoldPosition(void *creature)
{
    CCCreature *c = (CCCreature *)creature;
    unsigned int flags = ((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags();
    if ((flags & 1) != 0)
    {
        return true;
    }
    if (c->GetCurrentCommand() != 0)
    {
        Command *cmd = (Command *)c->GetCurrentCommand();
        if (cmd->playerIssued == 0)
        {
            if (c->isInParty.Get())
            {
                if (c->GetParty() != 0)
                {
                    if (c->GetParty()->holdPositions.Get())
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
        struct
        {
            Math::Vector4f goal, facing;
        } vectors;
        Math::Vector4f work;
        Math::Vector4f *v = subAction->data->GetVector(0);
        vectors.goal.x = v->x;
        vectors.goal.y = v->y;
        vectors.goal.z = v->z;
        v = subAction->data->GetVector(1);
        vectors.facing.x = v->x;
        vectors.facing.y = v->y;
        vectors.facing.z = v->z;
        float angle = Vector3::ToAngle(*(Vector3 *)&vectors.facing);
        _mm_store_ps(&work.x, _mm_sub_ps(_mm_load_ps(&creature->position.x), _mm_load_ps(&vectors.goal.x)));
        float zero = 0;
        float distance = (float)sqrt((work.x * work.x + work.y * work.y) + zero * zero);
        union {
            float *cosOut;
            int length;
        } calculation;
        float sine;
        float cosine;
        float radians = (float)(-angle * 0.017453279346227646);
        calculation.cosOut = &cosine;
        DAO_SinCos(radians, &sine, calculation.cosOut);
        work.x = sine;
        work.y = cosine;
        work.z = 0;
        cosine = Vector3::SignedAngleBetween(&work, &creature->orientation);
        if (distance < 0.000001f && fabs(cosine) < 0.000001f)
            return 1;
        if (distance > s_flyMaxDistance)
            return -4;
        CDataArrays *arrays = subAction->data;
        const int walkOverride = arrays->GetFlag(0);
        if (!walkOverride)
        {
            CClientExoApp *app = g_clientExoApp;
            struct
            {
                FlyLocation b, a;
            } locations;
            locations.a.Set(creature->position, creature->orientation, creature->areaId);
            locations.b.Set(vectors.goal, vectors.facing, creature->areaId);
            if (!app->pathfindingWorld->CanWalkStraight(&locations.a, &locations.b, 1, 1))
                return -4;
        }
        int anim = 0xfc;
        if (distance < s_flyTurnMaxDistance)
        {
            anim = 0xfb;
            if (distance < creature->PersonalSpace())
            {
                if (cosine > 0)
                {
                    if (cosine < s_flySmallTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x171))
                        {
                            anim = 0x171;
                            angle = (float)(angle + 30.0);
                        }
                    }
                    else if (cosine >= s_flySmallTurnMaxDegrees && cosine <= s_flyMediumTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x120))
                        {
                            anim = 0x120;
                            angle = (float)(angle + 90.0);
                        }
                    }
                    else if (cosine > s_flyMediumTurnMaxDegrees && creature->HasAnimation(0x16f))
                    {
                        anim = 0x16f;
                        angle = (float)(angle + 180.0);
                    }
                }
                else
                {
                    if (cosine > -s_flySmallTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x172))
                        {
                            anim = 0x172;
                            angle = (float)(angle - 30.0);
                        }
                    }
                    else if (cosine <= -s_flySmallTurnMaxDegrees && cosine >= -s_flyMediumTurnMaxDegrees)
                    {
                        if (creature->HasAnimation(0x121))
                        {
                            anim = 0x121;
                            angle = (float)(angle - 90.0);
                        }
                    }
                    else if (cosine < -s_flyMediumTurnMaxDegrees && creature->HasAnimation(0x170))
                    {
                        anim = 0x170;
                        angle = (float)(angle - 180.0);
                    }
                }
            }
        }
        AnimBase::ClipEventsEntry *entry =
            reinterpret_cast<AnimBase *>(((SEffectsHolder *)((char *)creature + 0x70))->GetAnimation())
                ->FindNodeByAnimationId(anim);
        if (!entry || entry->GetEventTimeMs(0x23) == -1)
            creature->DisableControllerCollision();
        float fraction = s_flyDefaultEventFraction;
        if (entry)
        {
            int event = entry->GetEventTimeMs(0x24);
            calculation.length = creature->AnimationLength(anim);
            if (event != -1 && calculation.length > 0)
                fraction = (float)event / (float)calculation.length;
        }
        CDataArrays *data = new CDataArrays;
        data->SetInteger(0, anim);
        data->SetFlag(1, 1);
        data->SetFlag(2, 1);
        data->SetVector(1, &vectors.goal);
        data->SetFloat(2, angle);
        data->SetFloat(1, fraction);
        creature->AddSubAction(0x25, (int)data, 0, 1, 0);
        return 1;
    }
    return -1;
}

// FUNCTION: 0x007A3130
void CSSubActionHandler::StoreProgress(SubActionProgress *progress, SubAction *subAction, int result)
{
    if (progress != 0 && subAction != 0)
    {
        if (result == 0)
        {
            ((ClampedUnitFloat *)progress)->SetValue(subAction->GetProgress());
            return;
        }
        if (result == 1)
        {
            ((ClampedUnitFloat *)progress)->SetValue(1.0f);
            return;
        }
        ((ClampedUnitFloat *)progress)->SetValue(0.0f);
    }
}

// FUNCTION: 0x007A3190
int CSSubActionHandler::FilterMoveResult(void *creature, int result)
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
Vector3 *CSSubActionHandler::PlainApproachGoal(Vector3 *out, CCArea *area, CCCreature *creature, const Vector3 *place,
                                               float distance, float minimum)
{
    const AlignedVec4 *pl = (const AlignedVec4 *)place;
    CCArea *a = area;
    struct
    {
        AlignedVec4 n;
        struct
        {
            float x, y, z;
        } neg;
    } vectors;
    AlignedVec4 d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&creature->position, *(__m128 *)pl);
    CCCreature *c = creature;
    d.z = 0.0;
    Vector3::Normalized((Vector3 *)&vectors.n, (const Vector3 *)&d);
    float zero = 0.0f;
    float lenSq = d.x * d.x + d.y * d.y + zero * zero;
    float len = sqrtf(lenSq);
    __m128 base = *(__m128 *)pl;
    d.x = vectors.n.x * distance;
    d.y = vectors.n.y * distance;
    d.z = vectors.n.z * distance;
    __m128 scaled = *(__m128 *)&d;
    _ReadWriteBarrier();
    *(__m128 *)&d = _mm_add_ps(scaled, base);
    ((float *)out)[0] = d.x;
    ((float *)out)[1] = d.y;
    ((float *)out)[2] = d.z;
    double maxRadius = (double)minimum - distance;
    if (maxRadius < 0.5)
    {
        maxRadius = 0.5;
    }
    float minRadius = 0.0f;
    int iVar3 = a->GetSafeLocation((const Math::Vector4f *)&d, (float)maxRadius, c->Movement(), 0,
                                   (Math::Vector4f *)out, true, 0, minRadius);
    if (iVar3 == 0)
    {
        if (len < distance)
        {
            a->NearestFree((const Math::Vector4f *)&d, (const Math::Vector4f *)&vectors.n, (float)maxRadius,
                           c->Movement(), 0, (Math::Vector4f *)out);
            return out;
        }
        if (minimum < len)
        {
            vectors.neg.x = -vectors.n.x;
            vectors.neg.y = -vectors.n.y;
            vectors.neg.z = -vectors.n.z;
            a->NearestFree((const Math::Vector4f *)&d, (const Math::Vector4f *)&vectors.neg, (float)maxRadius,
                           c->Movement(), 0, (Math::Vector4f *)out);
        }
    }
    return out;
}

// FUNCTION: 0x007A3370
void __cdecl CSSubActionHandler::ApplyAnimationPlacement(CCCreature *creature, int ms, void *placement)
{
    char *pl = (char *)placement;
    if (pl[1] != 0)
    {
        creature->SetRootMotionTargetPosition((__m128 *)(pl + 0x10));
    }
    if (pl[0] != 0)
    {
        creature->SetRootMotionTargetYaw(*(float *)(pl + 0x20));
        CCCreature *iVar = creature->GetCreature();
        if (iVar != 0)
        {
            __declspec(align(16)) PlainVec3 v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            iVar->movementController.SetDesiredFacing(&v.x);
        }
    }
    int t = (int)(*(float *)(pl + 0x24) * (float)ms);
    if (t < 0x65)
    {
        t = 0x65;
    }
    creature->SetRootMotionEndTime(t);
}

// FUNCTION: 0x007A3440
int CSSubActionHandler::AttackPendingTurn(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }
    if (((EffectsHolder *)(SEffectsHolder *)creature)->GetEffectsFlags() & 4)
    {
        return -8;
    }
    if (((EffectsHolder *)(SEffectsHolder *)creature)->GetEffectsFlags() & 2)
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
    CScriptEvent *created = new CScriptEvent();
    CScriptEvent *ev = created;
    unsigned int creatorId = creature->CGameObject_data.Get();
    created->creator = creatorId;
    ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
    ev->SetInteger(0, 1);
    ev->SetInteger(1, 1);
    int selfId = (int)creature->CGameObject_data.Get();
    ev->SetObject(0, selfId);
    int targetId = (int)target->CGameObject_data.Get();
    ev->SetObject(1, targetId);
    creature->RunEventScript(ev);
    if (creature->commandResult != 1)
    {
        return -1;
    }
    Math::Vector4f strike;
    target->GetStrikePoint(&strike, (int)&creature->position);
    Math::Vector4f side;
    Vector3::Cross((Vector3 *)&side, (const Vector3 *)&creature->orientation, (Vector3 *)&Vector3f::UnitZ());
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(strike.v, creature->position.v);
    Math::Vector4f dir;
    Vector3::Normalized(&dir, &diff);
    float dot = Vector3::Dot3(&dir.x, &side.x);
    int anim;
    float angle;
    if (dot > 0.0f)
    {
        anim = 0xb3;
        angle =
            Vector3::ToAngle(*Vector3::Cross((Vector3 *)&side, (Vector3 *)&Vector3f::UnitZ(), (const Vector3 *)&dir));
    }
    else
    {
        anim = 0xb4;
        angle =
            Vector3::ToAngle(*Vector3::Cross((Vector3 *)&diff, (const Vector3 *)&dir, (Vector3 *)&Vector3f::UnitZ()));
    }
    CDataArrays *arrays = new CDataArrays();
    arrays->SetInteger(0, anim);
    arrays->SetFlag(2, 1);
    arrays->SetFloat(2, angle);
    arrays->SetFloat(1, 0.25f);
    creature->AddSubAction(0x25, (int)arrays, 0, 1, 0);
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

#include "CSSubActionHandler.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "CAppearance.h"
#include "AppearanceCache.h"
#include "Geometry.h"
#include "CDataArrays.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
extern const float DAT_00B596AC;

extern AppearanceCache g_appearanceCache;

typedef ECBase::ECDynArray<CCCreature *> CreatureList;

static __forceinline int BlockingPriority(CCCreature *creature)
{
    const unsigned appearanceType = creature->appearance->appearanceType;
    return static_cast<AppearanceCache::AppearanceEntry *>(g_appearanceCache.GetEntry(appearanceType))->iA4.v;
}

static __forceinline int ResolveBlockers(CCCreature *creature, CreatureList *blockers, Math::Vector4f &goal,
                                         CDataArrays *data, CCArea *area, bool &blocked)
{
    area->CreaturesInTheWay(creature, &goal, false, blockers);
    unsigned int count = blockers->size();
    bool inParty = creature->InPartyByte();
    int priority = BlockingPriority(creature);
    for (unsigned int i = 0; i < count; ++i)
    {
        CCCreature *other = static_cast<const CreatureList &>(*blockers)[i];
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
                if (!creature->PushAside(other, reinterpret_cast<Vector3 *>(&projection)))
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
int __cdecl CSSubActionHandler::HandleCreaturesInTheWay(CDataArrays *data, CCCreature *creature, Vector3 *direction,
                                                        CreatureList *blockers)
{
    if (creature->ghost != 0)
        return 0;
    bool blocked = false;
    CCArea *area = creature->Area();
    if (area == 0)
        return 0;
    Math::Vector4f goal;
    {
        float length = Vector3::Length2D(&direction->x);
        __declspec(align(16)) Vector3 unit;
        Vector3::Normalized(&unit, direction);

        float step;
        goal.x = unit.x * (step = (s_blockerProbeStepMax < length ? s_blockerProbeStepMax : length));
        goal.y = unit.y * step;
        goal.z = step * unit.z;
        goal.v = _mm_add_ps(creature->position.v, goal.v);
    }
    return ResolveBlockers(creature, blockers, goal, data, area, blocked);
}

// FUNCTION: 0x007A3A20
void __cdecl CSSubActionHandler::ReactToCreatureInTheWay(CCCreature *creature, ECBase::ECDynArray<CCCreature *> *list)
{
    static int s_reactBaseChance = 50;
    static int s_reactChancePerCreature = 20;
    MovementPath *mp = creature->Movement();
    if (creature->ghost == 0 && mp != 0 && mp->inTheWayState != 3)
    {
        if (list->RawFirst() != 0)
        {
            int count = ((int)list->RawLast() - (int)list->RawFirst()) >> 2;
            if (count >= 1)
            {
                CCCreature *other = list->operator[](0);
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
                            unsigned int r = RandomBelow(100);
                            if ((int)r <= s_reactBaseChance - (count - 1) * s_reactChancePerCreature)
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
void __cdecl CSSubActionHandler::KeepWalkerOutOfConversation(CCCreature *__restrict creature, float *param)
{
    if (g_clientExoApp->GetGameMode() != 4)
        return;
    MovementPath *mp;
    // Preserve the stack spill across the virtual call and the two bounds checks.
    (MovementPath *volatile &)mp = creature->Movement();
    if (mp == 0 || mp->inTheWayState == 4)
        return;
    GameModeDialog *dlg =
        static_cast<GameModeDialog *>(((GameMode *volatile *)g_clientExoApp->gameModeController->modes)[4]);

    float v = creature->PersonalSpace() * 2.0f;
    AlignedVec4 off;
    off.x = param[0] * v;
    off.y = param[1] * v;
    off.z = param[2] * v;
    AlignedVec4 sum;
    __m128 pos = _mm_load_ps(&creature->position.x);
    *(__m128 *)&sum = _mm_add_ps(pos, *(__m128 *)&off);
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
        JumpVectors v;
        __m128 lhs, rhs, fv, posValue;
        void *normalOut;
        v.pos.x = 0.0f;
        v.pos.y = 0.0f;
        v.pos.z = 0.0f;
        v.facing.x = 0.0f;
        v.facing.y = 0.0f;
        v.facing.z = 0.0f;
        _ReadWriteBarrier();
        int ty = target->objectType;
        switch (ty)
        {
        default:
            rhs = *(__m128 *)Vector3::Scale3(&v.scaleDefault, (float *)&target->orientation, creature->PersonalSpace());
            lhs = *(__m128 *)&target->position;
            normalOut = &v.normalDefault;
            _ReadWriteBarrier();
            posValue = _mm_add_ps(lhs, rhs);
            v.pos.v = posValue;
            v.d.v = _mm_sub_ps(_mm_load_ps((float *)&target->position), posValue);
            fv = *(__m128 *)Vector3::Normalized((Vector3 *)normalOut, (const Vector3 *)&v.d);
            goto StoreLocation;
        case 13:
            *(__m128 *)&v.pos = *(__m128 *)&target->position;
            fv = *(__m128 *)&target->orientation;
            goto StoreLocation;
        case 10: {
            CCPlaceable *pl = target->AsPlaceable();
            *(__m128 *)&v.pos = *(__m128 *)pl->GetNearestPointInList(&v.nearest, &pl->position);
            *(__m128 *)&v.d = _mm_sub_ps(*(__m128 *)&pl->position, *(__m128 *)&v.pos);
            void *normalized = Vector3::Normalized((Vector3 *)&v.normalPlaceable, (const Vector3 *)&v.d);
            _ReadWriteBarrier();
            fv = *(__m128 *)normalized;
        }
            goto StoreLocation;
        case 6: {
            CCCreature *pc = target->GetCreature();
            if (pc && pc->IsControlled() && creature->InPartyByte())
            {
                creature->PlaceInPartyFormation(pc, (float *)&v.pos);
                fv = *(__m128 *)&creature->orientation;
                goto StoreLocation;
            }
            float angle = (float)RandomSymmetric(0x168) * 0.017453279346227646;
            Vector3::RotateAboutAxis((Vector3 *)&v.d, ((Vector3 *)&Vector3f::UnitX()), (Vector3 *)&Vector3f::UnitZ(),
                                     angle);
            float ts = target->PersonalSpace();
            float s = creature->PersonalSpace() + ts;
            lhs = *(__m128 *)Vector3::Scale3(&v.scaleCreature, &v.d.x, s);
            rhs = *(__m128 *)&target->position;
            normalOut = &v.normalCreature;
        }
        }
        _ReadWriteBarrier();
        posValue = _mm_add_ps(lhs, rhs);
        v.pos.v = posValue;
        v.d.v = _mm_sub_ps(_mm_load_ps((float *)&target->position), posValue);
        fv = *(__m128 *)Vector3::Normalized((Vector3 *)normalOut, (const Vector3 *)&v.d);
    StoreLocation:
        *(__m128 *)&v.facing = fv;
        CCArea *area = target->Area();
        if (area == 0)
            return -1;
        creature->Movement()->Clear();
        v.outPos.x = 0.0f;
        v.outPos.y = 0.0f;
        v.outPos.z = 0.0f;
        int ok = area->GetSafeLocation(&v.pos, 5.0f, creature->Movement(), 0, &v.outPos, true, 1, 0.0f);
        if (ok != 1)
            return -1;
        ((EffectsHolder *)(SEffectsHolder *)creature)->RemoveSyncEffects();
        creature->syncAlign.SetRate(0.0f);
        creature->syncAlign.StopPartnerRate();
        if (area == creature->GetArea())
        {
            creature->SetPosition(&v.outPos, false);
            creature->SetOrientation((const __m128 *)&v.facing);
            creature->ReattachAreasOfEffect(&v.outPos, area->CGameObject_data.Get());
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
                        *(__m128 *)&ap.position = *(__m128 *)&v.outPos;
                        *(__m128 *)&ap.facing = *(__m128 *)&v.facing;
                        g_clientExoApp->SetGameMode(9, 1, new GameModeLoadingData(5, &ap));
                        return 1;
                    }
                }
                return -1;
            }
        }
        creature->SetLocation(area, &v.outPos, 0);
        return 1;
    }
    return -3;
}

// FUNCTION: 0x007A4100
int CSSubActionHandler::JumpToLocation(SubAction *subAction, CCObject *owner)
{
    JumpLocals v;
    v.a0.x = 0;
    v.a0.y = 0;
    v.a0.z = 0;
    v.a1.x = 0;
    v.a1.y = 0;
    v.a1.z = 0;
    v.out.x = 0;
    v.out.y = 0;
    v.out.z = 0;
    CDataArrays *arrays = subAction->data;
    *(__m128 *)&v.a0 = *(__m128 *)arrays->GetVector(0);
    *(__m128 *)&v.a1 = *(__m128 *)arrays->GetVector(1);
    int obj = arrays->GetObject(0);
    v.flag = arrays->GetFlag(0);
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
                *(__m128 *)&v.d = _mm_sub_ps(*(__m128 *)&v.a0, *(__m128 *)&controlled->position);
                if (Vector3::LengthSquared2D((float *)&v.d) < 0.01f)
                {
                    c->PlaceInPartyFormation(controlled, (float *)&v.a0);
                }
            }
        }
        int r = area->GetSafeLocation((Math::Vector4f *)&v.a0, 20.0f, c->Movement(), v.flag, (Math::Vector4f *)&v.out,
                                      true, 1, 0.0f);
        if (r == 1)
        {
            ((EffectsHolder *)(SEffectsHolder *)c)->RemoveSyncEffects();
            c->syncAlign.SetRate(0.0f);
            c->syncAlign.StopPartnerRate();
            c->Movement()->Clear();
            CCPlayer *player = g_clientExoApp->player;
            CCArea *cur = c->GetArea();
            if (area == cur)
            {
                c->SetPosition((Math::Vector4f *)&v.out, false);
                c->ReattachAreasOfEffect((Math::Vector4f *)&v.out, area->CGameObject_data.Get());
            }
            else
            {
                if (player != 0)
                {
                    c->ReattachAreasOfEffect((Math::Vector4f *)&v.out, -1);
                }
                c->SetLocation(area, &v.out, 0);
                if (player == 0)
                    c->ReattachAreasOfEffect((Math::Vector4f *)&v.out, area->CGameObject_data.Get());
            }
            c->SetOrientation((__m128 *)&v.a1);
            return 1;
        }
        c->Movement()->Clear();
    }
    return -1;
}

// FUNCTION: 0x007A4390
int CSSubActionHandler::PlayAnimation(SubAction *action, CCObject *owner)
{
    CSSubActionHandler *volatile self = this;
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
    bool transition;
    if (data->GetFlag(4) == 1 || (transition = false, next != 0))
        transition = true;
    int length;
    if (!started)
    {
        if (!transition)
            length = ((CCCreature *)owner)->AnimationStepLength(anim);
        else
            length = owner->AnimationLength(anim);
        float speed = 1.0f;
        if (data->GetFloat(3) > 0.0f)
        {
            speed = data->GetFloat(3);
            length = (int)(length / speed);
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
            __declspec(align(16)) AnimationPlacement placement;
            placement.rootMotionDurationFraction = data->GetFloat(1);
            placement.hasTargetPosition = data->GetFlag(1) == 1;
            placement.hasTargetYaw = data->GetFlag(2) == 1;
            *(__m128 *)&placement.pos = *(__m128 *)data->GetVector(1);
            placement.targetYaw = data->GetFloat(2);
            ApplyAnimationPlacement((CCCreature *)owner, length, &placement);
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
    int remaining = ((int(__thiscall *)(CSSubActionHandler *, SubAction *))SubAction::RemainingMs)(self, action);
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
            (volatile int &)length = 1;
            return 1;
        }
        case 1:
            if (count >= 0)
            {
                data->SetInteger(5, 0);
                if (transition)
                {
                    int target = GdaTables::GetAnimTransitionTo(anim);
                    int length = ((CCCreature *)owner)->AnimationStepLength(target);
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
                (volatile int &)length = 2;
                return (volatile int &)length;
            }
        case 0:
            if (!owner->deactivationPending)
            {
                int target = GdaTables::GetAnimTransitionTo(anim);
                if (!next)
                    next = target;
                if (transition && (delay > 0 || next != target))
                    owner->Play(next, 1.0f, (float)(1000.0 / delay), true);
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
                CCObject *c = (CCObject *)b->AsObject();
                if (c->areaId != a->areaId)
                {
                    return -1;
                }
                float range = arrays->GetFloat(0);
                Math::Vector4f unusedPos;
                unusedPos.x = 0.0f;
                if (!SubActions::WithinBand(&a->position, &c->position, range, 0.0f))
                {
                    typedef int(__thiscall * AddApproachFn)(void *, void *, unsigned int, int, float, float, int, int);
                    reinterpret_cast<AddApproachFn>(&CCObject::AddApproachRangedSubAction)(
                        this, owner, targetId, arrays->GetFlag(1), range, 0.0f, 0, 1);
                    return 0;
                }
                return 1;
            }
        }
    }
    return -7;
}

// FUNCTION: 0x007A49E0
int CSSubActionHandler::StayNearObjectBand(SubAction *__restrict subAction, CCObject *__restrict owner)
{
    SubAction *__restrict sa = (SubAction *volatile &)subAction;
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
        const Math::Vector4f *a = &((CCCreature *volatile &)s.creature)->position;
        const Math::Vector4f *b = &target->position;
        if (!SubActions::WithinBand(a, b, s.outerRange, s.innerRange))
        {
            typedef int(__thiscall * AddApproachFn)(void *, void *, unsigned int, int, float, float, int, int);
            reinterpret_cast<AddApproachFn>(&CCObject::AddApproachRangedSubAction)(
                (CSSubActionHandler *volatile &)s.self, owner, id, flag, s.outerRange, s.innerRange, 0, 1);
            return 0;
        }
        return 1;
    }
    return -7;
}

// FUNCTION: 0x007A4AF0
int CSSubActionHandler::StayNearLocation(SubAction *subAction, CCObject *owner)
{
    ZeroVec4 v;
    CCCreature *creature = owner->GetCreature();
    if (creature != 0)
    {
        int r = creature->IsDead();
        if (r != 1)
        {
            *(__m128 *)&v = *(__m128 *)subAction->data->GetVector(0);
            if (!SubActions::WithinBand(&creature->position, (const Math::Vector4f *)&v, 0.0f, 0.0f))
            {
                typedef int(__thiscall * AddMoveFn)(void *, void *, void *, unsigned char, float, int, int);
                typedef int(__thiscall * AddWaitFn)(void *, void *, int, int);
                reinterpret_cast<AddMoveFn>(&CCObject::AddMoveToLocationSubAction)(this, owner, &v, 0, 0.0f, 0, 1);
                reinterpret_cast<AddWaitFn>(&CCObject::AddWaitSubAction)(this, owner, 300, 1);
                return 0;
            }
            return 1;
        }
    }
    return -3;
}

// FUNCTION: 0x007A4BC0
int __cdecl CSSubActionHandler::GetInteractionAnimation(unsigned int param1, char param2, int param3, int param4,
                                                        int param5)
{
    int result = 0;
    unsigned int columnHash;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(param1);
    if (table != 0)
    {
        columnHash = 0;
        switch (param3)
        {
        case 0:
            columnHash = (param2 != 0 ? 0x38ab293e + 0x57bc1d1b : 0x57bc1d1b);
            break;
        case 1: {
            ECBase::ECString name;
            if (param2 == 0)
            {
                name = "sync";
            }
            ECBase::ECString ecs;
            ECBase::ECString::Format(&ecs, L"pose%s%d", name.c_str(), param5);
            columnHash = ecs.Crc32();
            break;
        }
        case 2:
            columnHash = (param2 != 0 ? 0x700e427f + 0xa717b7e2 : 0xa717b7e2);
            break;
        }
        table->GetIntByRowId(param4, columnHash, &result);
    }
    return result;
}

// FUNCTION: 0x007A4D50
void __cdecl CSSubActionHandler::PlayClipTimed(CCCreature *creature, int p2, unsigned int value, void *out)
{
    int ms = creature->AnimationStepLength(value);
    ApplyAnimationPlacement(creature, ms, out);
    EffectBuf *e = (EffectBuf *)out;
    float f;
    if (e->f24 < 0.01)
    {
        f = -1.0f;
    }
    else
    {
        f = 3.0f;
    }
    creature->Play(value, 1.0f, f, e->b28);
    SubAction *p = (SubAction *)p2;
    if (p != 0)
    {
        p->durationMs = p->elapsedMs + ms;
    }
}

// FUNCTION: 0x007A4DD0
void CSSubActionHandler::QueueAimFireIfSeen(CCCreature *param_1, CCObject *param_2, float *param_3)
{
    if (param_1 == 0)
    {
        return;
    }
    bool los;
    if (param_2 != 0)
    {
        unsigned int attr = param_2->CGameObject_data.Get();
        los = Combat::LineOfSight(param_1, param_2, attr, 0);
    }
    else
    {
        los = Combat::LineOfSightToPoint(param_1, param_3, 0xffffffff);
    }
    if (!los)
    {
        return;
    }
    CDataArrays *p = new CDataArrays();
    p->SetInteger(0, 0xf9);
    int iVar1 = param_1->combatData->attackDuration;
    if (iVar1 > 0)
    {
        int len = param_1->AnimationLength(0xf9);
        p->SetFloat(3, (float)len / (float)iVar1);
    }
    param_1->AddSubAction(0x25, (int)p, 0, 1, 0);

    p = new CDataArrays();
    p->SetFlag(0, 0);
    int obj;
    if (param_2 != 0)
    {
        obj = param_2->CGameObject_data.Get();
    }
    else
    {
        obj = -1;
    }
    p->SetObject(0, obj);
    p->SetVector(0, (Math::Vector4f *)param_3);
    param_1->AddSubAction(6, (int)p, 0, 1, 0);

    p = new CDataArrays();
    p->SetInteger(0, 0xf3);
    param_1->AddSubAction(0x25, (int)p, 0, 1, 0);
}

// FUNCTION: 0x007A4F90
void CSSubActionHandler::SetWeaponState(CCCreature *creature, int mode, unsigned char overlay)
{
    if (mode == 0)
        return;
    bool bVar5 = true;
    if (mode == 2)
        bVar5 = false;
    int local48[15];
    unsigned char drawn = creature->combatData->WeaponsDrawn();
    if (drawn != bVar5)
    {
        if (overlay != 0)
        {
            int id = 0x6c;
            if (!bVar5)
                id = 0x6d;
            if (creature->HasAnimation(id))
            {
                creature->PlayOverlayAnimation(id, 0, 3.0f);
            }
            else
            {
                creature->SetCombatTrees(bVar5);
            }
            if (creature->IsInCombat() || !bVar5)
                return;
            creature->SetCombatTrees(true);
            return;
        }
        else
        {
            int v = 1;
            if (!bVar5)
                v = 0;
            CDataArrays *pCVar3 = new CDataArrays();
            pCVar3->SetInteger(0, v);
            creature->AddSubAction(0x30, (int)pCVar3, 1, 1, 0);
            return;
        }
    }
    if (creature->movementController.combatSpeed == bVar5)
        return;
    typedef int *(CCCombatData::*GetRecordRawFn)(void *);
    int *piVar4 =
        (creature->combatData->*reinterpret_cast<GetRecordRawFn>(&CCCombatData::GetCombatTreeSetRecord))(local48);
    bool bVar2 = *piVar4 == CCCombatData::s_weaponSetNone.styleId;
    ((NameRegistry::Entry40 *)local48)->~Entry40();
    if (!bVar2)
        return;
    creature->SetCombatTrees(bVar5);
}

// FUNCTION: 0x007A50F0
bool CSSubActionHandler::ApproachGoalMoved(CCCreature *creature, CDataArrays *subAction, MovementController *controller)
{
    Math::Vector4f *v = subAction->GetVector(3);
    Math::Vector4f local;
    __m128 cur = _mm_load_ps(&creature->position.x);
    local.x = v->x;
    local.y = v->y;
    local.z = v->z;
    Math::Vector4f d;
    _mm_store_ps(&d.x, _mm_sub_ps(cur, _mm_load_ps(&local.x)));
    float zero = 0.0f;
    float sum = d.x * d.x + d.y * d.y + zero * zero;
    float dist = (float)sqrt((double)sum);
    float stop = controller->StopClipTravelLeft();
    float diff = dist - stop;
    if (DAT_00B21168 < diff)
    {
        static float s_approachRepathNearRange = 4.0f;
        static float s_approachRepathFarTolerance = 1.5f;
        float tol = 0.0f;
        if (s_approachRepathNearRange < diff)
        {
            tol = s_approachRepathFarTolerance;
        }
        bool ok = SubActions::WithinBand(&local, subAction->GetVector(0), tol, 0.0f) != 0;
        if (!ok)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007A51F0
int CSSubActionHandler::TurnToward(CCObject *owner, CDataArrays *arrays, float *dir, int target, bool flag)
{
    float lenSq = dir[1] * dir[1] + dir[0] * dir[0] + dir[2] * dir[2];
    if (!(lenSq < 1e-06f))
    {
        Math::Vector4f in;
        in.x = dir[0];
        in.y = dir[1];
        in.z = 0.0f;

        {
            Math::Vector4f tmp;
            in.v = ((Math::Vector4f *)Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&in))->v;
        }
        double ang = Vector3::ToAngle(*(const Vector3 *)&in);
        float w = Angle::Wrap((float)(ang - Vector3::ToAngle(*(const Vector3 *)&owner->orientation)), -180.0f, 180.0f);
        float deg = fabsf(w);
        if (arrays->GetFlag(0) == 0)
        {
            if (deg <= DAT_00B596AC)
            {
                return 1;
            }
            arrays->SetFlag(0, 1);
        }
        if (deg > DAT_00B596AC && (((EffectsHolder *)((char *)owner + 0x70))->GetEffectsFlags() & 2) != 0)
        {
            return -8;
        }
        CCCreature *ctl = owner->GetCreature();
        if (ctl != 0)
        {
            CCCreature *obj = owner->GetCreature();
            MovementController *mc = &obj->movementController;
            mc->SetDesiredFacing(dir);
            mc->SetMoveTarget(target, flag);
            if (mc->visible == 0)
            {
                MoveUpdateSnap snap;
                snap.position.x = 0.0f;
                snap.position.y = 0.0f;
                snap.position.z = 0.0f;
                snap.orientation.x = 0.0f;
                snap.orientation.y = 0.0f;
                snap.orientation.z = 0.0f;
                snap.velocity.x = 0.0f;
                snap.velocity.y = 0.0f;
                snap.velocity.z = 0.0f;
                snap.area = 0;
                snap.target = 0;
                snap.delta = obj->objectTimer->deltaMilliseconds;
                snap.area = obj->GetArea();
                snap.position.v = obj->position.v;
                snap.orientation.v = obj->orientation.v;
                CClientExoApp *app = g_clientExoApp;
                unsigned id = mc->moveTargetId;
                snap.target = app->GetObjectById(id);
                mc->Update((MovementUpdate *)&snap);
                obj->SetOrientation(&snap.orientation.v);
            }
            if (deg <= DAT_00B596AC)
            {
                mc->ClearMoveTarget();
                mc->RequestStop();
                return 1;
            }
        }
        else
        {
            owner->SetFacingAngle(Vector3::ToAngle(*(const Vector3 *)&in));
            if (deg <= DAT_00B596AC)
                return 1;
        }
    }
    else
    {
        return 1;
    }
    return 0;
}

static __forceinline float VecToAngle(const Vector3f &v)
{
    return Vector3::ToAngle(reinterpret_cast<const Vector3 &>(v));
}

// A min macro: the step's clamp below calls PersonalSpace() once per use.
#define AWAY_MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: 0x007A5450
bool CSSubActionHandler::ChooseAwayGoal(CCArea *area, CCCreature *creature, Math::Vector4f *place, float distance,
                                        Math::Vector4f *out)
{
    static unsigned int s_randomSeed;
    const Math::Vector4f &position = creature->position;
    int rightAngle;
    Math::Vector4f direction;
    {
        // Flat direction from the place to the creature; standing on the place,
        // start from a random angle instead.
        Vector3f away = Vector3f(position.v) - Vector3f(place->v);
        away.z = 0.0f;
        float lengthSq = away.x * away.x + away.y * away.y + away.z * away.z;
        if (lengthSq > 0.000001f)
        {
            rightAngle = 0;
        }
        else
        {
            s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
            int random = (int)(s_randomSeed >> 16 & 0x7fff);
            rightAngle = random - random / 720 * 720 - 360;
        }
        Vector3::Normalized(&direction, reinterpret_cast<const Math::Vector4f *>(&away));
    }

    MovementPath *path = creature->Movement();
    int areaId = area->CGameObject_data.Get();
    path->LiftObstacle();
    path->SetStart(areaId, position, *reinterpret_cast<const Math::Vector4f *>(((Vector3 *)&Vector3f::UnitX())));

    // Angular step: the creature's personal space as degrees of the circle,
    // clamped to 10..90.
    double circumference = distance * 1.2599999904632568;
    bool result = false;
    bool found = false;
    int step = 10 > AWAY_MIN(90, (int)(creature->PersonalSpace() * 360.0 / circumference))
                   ? 10
                   : AWAY_MIN(90, (int)(creature->PersonalSpace() * 360.0 / circumference));

    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    bool relaxed = false;
    int leftAngle = rightAngle;
    int random = (int)(s_randomSeed >> 16 & 0x7fff);
    // Fan out from the away direction, trying both sides; the first free point
    // the path reaches directly wins, else the first reachable one.
    for (int angle = random - random / 20 * 20 - 10; angle <= 170; angle += step)
    {
        {
            __declspec(align(16)) float rotatedBuf[4];
            Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(rotatedBuf),
                                     reinterpret_cast<const Vector3 *>(&direction),
                                     reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ()),
                                     (float)((rightAngle + angle) * 0.017453279346227646));
            const Vector3f &rotated = *reinterpret_cast<const Vector3f *>(rotatedBuf);
            Math::Vector4f point;
            point.v = (Vector3f(place->v) + rotated * distance).simd;
            if (path->IsFree(&point, areaId, 0, relaxed))
            {
                path->SetGoal(areaId, &point,
                              reinterpret_cast<const Math::Vector4f *>(((Vector3 *)&Vector3f::UnitX())));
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
            __declspec(align(16)) float rotatedBuf[4];
            Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(rotatedBuf),
                                     reinterpret_cast<const Vector3 *>(&direction),
                                     reinterpret_cast<const Vector3 *>(&Vector3f::UnitZ()),
                                     (float)((leftAngle - angle) * 0.017453279346227646));
            const Vector3f &rotated = *reinterpret_cast<const Vector3f *>(rotatedBuf);
            Math::Vector4f point;
            point.v = (Vector3f(place->v) + rotated * distance).simd;
            if (path->IsFree(&point, areaId, 0, relaxed))
            {
                path->SetGoal(areaId, &point,
                              reinterpret_cast<const Math::Vector4f *>(((Vector3 *)&Vector3f::UnitX())));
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
#undef AWAY_MIN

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

// Fills the AnimationPlacement of a clip played against clip->partner: the sync table row gives
// the angles and distance that place the actor around the partner; then the clip's fixed yaw (f0)
// or target point (vec), its distance f2 (negative: to that distance from the point; positive:
// back along the yaw) and, with zeroB, the ground height at the result.
// FUNCTION: 0x007A5A30
void __cdecl CSSubActionHandler::ComputeClipPlacement(void *actor, void *clipRequest, void *outPlacement)
{
    CCObject *const self = (CCObject *)actor;
    ClipArgs *clip = (ClipArgs *)clipRequest;
    AnimationPlacement *out = (AnimationPlacement *)outPlacement;
    Vector3f &outPos = (Vector3f &)out->pos; // pos and positionW: one 16-aligned vector, moved with movaps

    { // its own scope: the duration shares its slot with angleAttack
        float duration = clip->zf > 0.0f ? clip->zf : 0.25f;
        out->hasTargetPosition = false;
        out->hasTargetYaw = false;
        out->rootMotionDurationFraction = duration;
    }
    outPos = *(Vector3f *)&self->position;
    out->targetYaw = Vector3::ToAngle(reinterpret_cast<const Vector3 &>(self->orientation));

    CCObject *partner = g_clientExoApp->GetObjectById(clip->partner);
    if (partner != 0)
    {
        int a = self->CGameObject_data.Get();
        int b = partner->CGameObject_data.Get();
        if (b != a && clip->b2 == 0)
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
                if (clip->holder == 0)
                {
                    q = Quaternion::FromYawPitchRoll(angleAttack, 0.0f, 0.0f);
                    turn = angleTarget;
                }
                else
                {
                    q = Quaternion::FromYawPitchRoll(-angleTarget, 0.0f, 0.0f);
                    turn = angleAttack;
                }
                Math::Vector4f rotated;
                Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotated), &q, (const Vector3 *)&facing);
                Vector3f scaled(rotated.x * distance, rotated.y * distance, rotated.z * distance);
                outPos = Vector3f(_mm_add_ps(pos.simd, scaled.simd));
                out->hasTargetPosition = true;
                out->targetYaw = VecToAngle(-facing) + turn;
            }
            else
            {
                out->targetYaw = VecToAngle(Vector3f(_mm_sub_ps(pos.simd, outPos.simd)));
            }
            out->hasTargetYaw = true;
            if (clip->f2 < -0.000001f)
            {
                Vector3f dir(_mm_sub_ps(pos.simd, outPos.simd));
                float d = clip->f2;
                Math::Vector4f nrm; // 16-aligned out buffer; read back through the returned pointer
                Vector3 *n = Vector3::Normalized((Vector3 *)&nrm, (const Vector3 *)&dir);
                outPos = Vector3f(d * n->x, n->y * d, d * n->z) + pos;
                out->hasTargetPosition = true;
            }
        }
    }
    if (clip->b1 != 0)
    {
        out->targetYaw = clip->f0;
        out->hasTargetYaw = true;
    }
    else if (clip->b2 != 0)
    {
        if (clip->f2 < -0.000001f)
        {
            out->targetYaw = VecToAngle(outPos - Vector3f(clip->vec.v));
            Vector3f dir = Vector3f(clip->vec.v) - outPos;
            float d = clip->f2;
            outPos = Vector3f(clip->vec.v) + Vector3::Normalized(dir).ScaledDirection(d);
            out->hasTargetPosition = true;
        }
        else
        {
            out->targetYaw = VecToAngle(Vector3f(clip->vec.v) - outPos);
        }
        out->hasTargetYaw = true;
    }
    if (clip->f2 > 0.000001f)
    {
        Quaternion tmp;
        Math::Vector4f r;
        Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&r),
                                 Quaternion::FromYawPitchRoll(&tmp, out->targetYaw, 0.0f, 0.0f), Vector3::UnitY());
        float d = clip->f2;
        outPos = outPos - Vector3f(r.x * d, r.y * d, d * r.z);
        out->hasTargetPosition = true;
    }
    if (clip->zeroB != 0)
    {
        out->pos.z = self->GetArea()->GetGroundHeight(&out->pos.x);
        out->hasTargetPosition = true;
    }
}

// FUNCTION: 0x007A5E80
int CSSubActionHandler::PlayClipOnce(void *subAction, void *creature, int value, int p4, unsigned char p5,
                                     unsigned char p6, unsigned char p7)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    int result = 0;
    if (arrays != 0)
    {
        if (arrays->GetFlag(0) == 0)
        {
            arrays->SetFlag(0, 1);
            ClipPlacement placement;
            ClipArgs req;
            req.f2 = 0.0f;
            req.f0 = 0.0f;
            req.vec.x = 0.0f;
            req.vec.y = 0.0f;
            req.vec.z = 0.0f;
            req.zf = 0.0f;
            req.holder = p5;
            placement.f10 = 0.0f;
            req.partner = p4;
            placement.f14 = 0.0f;
            placement.f18 = 0.0f;
            placement.f20 = 0.0f;
            placement.f24 = 1.0f;
            req.tableId = 0;
            req.rowId = 0;
            req.b1 = 0;
            req.b2 = 0;
            req.reserved34 = 0;
            req.zeroB = p6;
            placement.b00 = 0;
            placement.b01 = 0;
            placement.b28 = 0;
            CSSubActionHandler::ComputeClipPlacement(creature, &req, &placement);
            placement.b28 = p7;
            CSSubActionHandler::PlayClipTimed((CCCreature *)(creature), (int)subAction, value, &placement);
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

// FUNCTION: 0x007A6490
int CSSubActionHandler::ShotPending(SubAction *subAction, CCObject *owner)
{
    CScriptEvent *ev;
    CCCreature *creature = owner->GetCreature();
    int id = subAction->data->GetObject(0);
    CCObject *target = g_clientExoApp->GetObjectById(id);
    if (creature == 0 || creature->IsDead() == 1)
    {
        return -3;
    }
    if (((EffectsHolder *)(SEffectsHolder *)creature)->GetEffectsFlags() & 4)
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
        CScriptEvent *created = new CScriptEvent();
        ev = created;
        created->creator = creature->CGameObject_data.Get();
        ev->type = ScriptConst::EVENT_TYPE_COMMAND_PENDING;
        ev->SetInteger(0, 1);
        ev->SetInteger(1, 1);
        ev->SetObject(0, (int)creature->CGameObject_data.Get());
        ev->SetObject(1, (int)((CCObject *volatile &)target)->CGameObject_data.Get());
        creature->RunEventScript(ev);
        ready = creature->commandResult == 1;
    }
    else
    {
        *(int *)creature->GetMainHandAttackRecord() = mode;
    }
    if (ready)
    {
        CCObject *queueTarget = mode ? target : (CCObject *volatile &)target;
        AlignedVec4 aim;
        aim.x = 0.0f;
        aim.y = 0.0f;
        aim.z = 0.0f;
        QueueAimFireIfSeen(creature, queueTarget, (float *)&aim);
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
    unsigned int eff = ((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags();
    if ((flags & (int)eff) != 0)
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
                ((SEffectsHolder *)((char *)creature + 0x70))->StartHeldVisualEffect(h);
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
    typedef int(__thiscall * RemainingFn)(void *, SubAction *);
    return ((RemainingFn)&SubAction::RemainingMs)(this, subAction) <= 0;
}

// FUNCTION: 0x007A67C0
int CSSubActionHandler::DropItem(SubAction *subAction, CCObject *owner)
{
    ZeroVec4 vec;
    CDataArrays *arrays = subAction->data;
    unsigned int id = arrays->GetObject(0);
    *(__m128 *)&vec = *(__m128 *)arrays->GetVector(0);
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
                ItemPossessor *loc = (ItemPossessor *)((char *)obj + 0x440);
                char c = loc->RemoveItemFromItsLocation(item, -1).success;
                if (c != 0)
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
    CCCreature *piVar3 = owner->GetCreature();
    if (piVar3 != 0)
    {
        int r = piVar3->IsDead();
        if (r != 1 && item != 0 && item->ownerId == (unsigned int)-1)
        {
            if (flag == 0)
            {
                CCObject::AddPlayAnimationSubAction(owner, 0xffff, 1, 0, 0, -1, 0);
                arrays->SetFlag(0, 1);
                return 0;
            }
            ItemPossessor *poss = (ItemPossessor *)((char *)piVar3 + 0x440);
            __declspec(align(16)) int moveBuf[0x18];
            ItemMove *move = (ItemMove *)moveBuf;
            typedef char *(ItemPossessor::*MoveItemInABI)(ItemMove *, void *);
            char c = *(poss->*reinterpret_cast<MoveItemInABI>(&ItemPossessor::MoveItemIn))(move, item);
            move->~ItemMove();
            return (int)(c != 0) * 2 - 1;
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
                AlignedVec4 tmp;
                tmp.x = target->position.x;
                tmp.y = target->position.y;
                tmp.z = target->position.z;
                AlignedVec4 dir;
                bool flag = false;
                if (!creature->HasRangedWeapon())
                {
                    Math::Vector4f *r = target->GetStrikePoint((Math::Vector4f *)&tmp, (int)&creature->position);
                    s = _mm_load_ps(&r->x);
                    flag = true;
                }
                else
                {
                    s = _mm_load_ps(&tmp.x);
                }
                _mm_store_ps(&tmp.x, _mm_sub_ps(s, _mm_load_ps(&creature->position.x)));
                Vector3::Normalized((Vector3 *)&dir, (const Vector3 *)&tmp);
                return TurnToward(creature, arr, &dir.x, id, flag);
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
                Math::Vector4f *v = arrays->GetVector(0);
                __m128 p = c->position.v;
                AlignedVec4 d;
                d.x = v->x;
                d.y = v->y;
                d.z = v->z;
                *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&d, p);
                AlignedVec4 out;
                Vector3::Normalized((Vector3 *)&out, (const Vector3 *)&d);
                return TurnToward(c, arrays, &out.x, -1, 1);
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
                Math::Vector4f *src = arr->GetVector(0);
                __declspec(align(16)) Vector3 local;
                local.x = src->x;
                local.y = src->y;
                local.z = src->z;
                return TurnToward(owner, arr, &local.x, -1, 1);
            }
        }
    }
    return -1;
}

// FUNCTION: 0x007A6C10
void CSSubActionHandler::PlayClipWithPlacement(CCObject *self, int value, bool flag, void *clipRequest)
{
    if (flag)
    {
        ClipPlacement cp;
        cp.f10 = 0.0f;
        cp.f14 = 0.0f;
        cp.f18 = 0.0f;
        cp.f20 = 0.0f;
        cp.f24 = 1.0f;
        cp.b00 = 0;
        cp.b01 = 0;
        cp.b28 = 0;
        ComputeClipPlacement(self, clipRequest, &cp);
        PlayClipTimed((CCCreature *)(self), 0, value, &cp);
        return;
    }
    self->Play(value, 1.0f, -2.0f, 1);
}

// FUNCTION: 0x007A6CA0
bool CSSubActionHandler::SetApproachGoal(CCCreature *creature, CDataArrays *arrays, CCArea *area)
{
    float fVar4;
    float minimum;
    float distance;
    Math::Vector4f local_40;
    Math::Vector4f local_30;
    Math::Vector4f local_20;
    bool cVar1;

    Math::Vector4f *pv = arrays->GetVector(1);
    local_30.x = pv->x;
    local_30.y = pv->y;
    local_30.z = pv->z;
    minimum = arrays->GetFloat(0);
    distance = arrays->GetFloat(1);
    fVar4 = arrays->GetFloat(4);
    cVar1 = true;
    local_40.x = 0.0f;
    local_40.y = 0.0f;
    local_40.z = 0.0f;
    if (fVar4 == 0.0f)
    {
        Vector3 *p =
            PlainApproachGoal((Vector3 *)&local_20, area, creature, (const Vector3 *)&local_30, distance, minimum);
        *(__m128 *)&local_40 = *(__m128 *)p;
    }
    else
    {
        cVar1 = ChooseAwayGoal(area, creature, &local_30, fVar4, &local_40);
    }
    if (cVar1)
    {
        arrays->SetVector(1, &local_40);
        arrays->SetFlag(3, 1);
    }
    return cVar1;
}

// FUNCTION: 0x007A6DA0
void __cdecl CSSubActionHandler::SyncEffectPlacement(CCObject *self, CGameEffect *effect, void *out)
{
    ClipArgs a;
    a.zf = 0.0f;
    a.zeroB = 0;
    a.reserved34 = 0;
    a.holder = self->IsHolderCreator(effect);
    int partner = self->SyncPartner(effect);
    a.partner = partner;
    a.rowId = effect->abilityId;
    a.tableId = 0x65;
    if (a.holder)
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
            al->SetDwarfOffsetFromTable(0x65, a.rowId, partner);
        }
    }
    CDataArrays *arr = &effect->engineParams;
    a.f2 = arr->GetFloat(2);
    a.b1 = arr->GetInteger(1) == 1;
    a.f0 = arr->GetFloat(0);
    a.b2 = arr->GetInteger(1) == 2;
    *(__m128 *)&a.vec = *(__m128 *)arr->GetVector(2);
    ComputeClipPlacement(self, &a, out);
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
            typedef int(__thiscall * RemainingMsWithContext)(CSSubActionHandler *, SubAction *);
            if (reinterpret_cast<RemainingMsWithContext>(&SubAction::RemainingMs)(this, subAction) <= 0)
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
                    length = ((CCCreature *)owner)->AnimationStepLength(anim);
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
                __declspec(align(16)) DeathblowParams params;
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
void __cdecl CSSubActionHandler::PlayEffectOneShotPlaced(CCObject *self, int p2, CGameEffect *effect)
{
    ClipPlacement buf;
    buf.f10 = 0.0f;
    buf.f14 = 0.0f;
    buf.f18 = 0.0f;
    buf.f20 = 0.0f;
    buf.f24 = 1.0f;
    buf.b00 = 0;
    buf.b01 = 0;
    buf.b28 = 0;
    SyncEffectPlacement(self, effect, &buf);
    PlayClipTimed((CCCreature *)self, p2, effect->GetAnimation(), &buf);
}

// FUNCTION: 0x007A7300
int CSSubActionHandler::Execute(void *owner, SubAction *subAction)
{
    int result = -1;
    if (subAction != 0 && owner != 0)
    {
        int id = subAction->type;
        if (handlers[id] != 0)
        {
            SubActionProgress *st = ((CCObject *)owner)->GetOrCreateSubActionProgress();
            if (st != 0 && subAction->elapsedMs == 0)
            {
                if (st->subActionType == 0 || st->progress.Get() == 0.0f || st->progress.Get() == 1.0f ||
                    progressTypes.VectorContains(id))
                {
                    st->subActionType = id;
                    ((ClampedUnitFloat *)st)->SetValue(0.0f);
                }
                else
                {
                    st->interrupted = 1;
                }
            }
            result = (this->*handlers[id])(subAction, (CCObject *)owner);
            if (st != 0 && progressTypes.VectorContains(id) == true)
            {
                StoreProgress(st, subAction, result);
            }
        }
    }
    return result;
}

int __cdecl GetAbilityType(unsigned int ability, int hint);
template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

static __forceinline void DeliverNamedEvent(CCObject *owner, CScriptEvent *&event, const ECBase::ECString &name)
{
    owner->DeliverEventScript(event, const_cast<ECBase::ECString *>(&name));
}

typedef bool(__thiscall *SetItemObjectForAbilityCall)(Abilities *, void *, int, int, int);

// FUNCTION: 0x007A7440
int CSSubActionHandler::UseAbility(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    if (creature == 0)
    {
        return -3;
    }
    unsigned int ability = subAction->data->GetInteger(1);
    int out = 0;
    if (!g_rules->GetInt(1, ability, 0xf95409f5, &out))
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
    ((SetItemObjectForAbilityCall)&Abilities::SetItemObjectForAbility)((Abilities *)creature, ev, ability, itemId, 1);
    ev->SetObject(2, subAction->data->GetObject(0));
    ev->SetInteger(0, ability);
    DeliverNamedEvent(creature, ev, L"ability_core");
    CastRecord *castRecord = creature->GetCastRecord();
    int delay = out;
    int mode = subAction->data->GetInteger(6);
    this->SetWeaponState(creature, mode, 0);
    if (delay != 0)
    {
        CDataArrays *c2 = new CDataArrays();
        c2->SetInteger(0, delay);
        c2->SetFlag(3, 1);
        creature->AddSubAction(0x25, (int)c2, 0, 1, 0);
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
    ((SetItemObjectForAbilityCall)&Abilities::SetItemObjectForAbility)((Abilities *)creature, e3, castRecord->ability,
                                                                       castRecord->itemId, 1);
    e3->SetObject(2, castRecord->targetId);
    e3->SetInteger(0, castRecord->ability);
    e3->SetInteger(1, castRecord->result);
    e3->SetVector(0, &castRecord->location);
    e3->ownScript = L"ability_core";
    if (GetAbilityType(castRecord->ability, 0) == 4)
    {
        if (creature->IsActivePartyMember())
        {
            creature->EventHandler(10, creature->CGameObject_data.Get(), e3, 0, 0);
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
                                                creature->CGameObject_data.Get(), 10, (int)e3);
    return 1;
}

// FUNCTION: 0x007A78F0
int CSSubActionHandler::UseObject(SubAction *subAction, CCObject *owner)
{
    CScriptEvent *event;
    CCObject *actor = owner;
    CDataArrays *data = subAction->data;
    unsigned id = data->GetObject(0);
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (!obj || !reinterpret_cast<CCObject *>(obj->AsObject()) || !actor)
        return -3;

    CCObject *target = reinterpret_cast<CCObject *>(obj->AsObject());
    CCPlaceable *placeable = target->AsPlaceable();
    if (reinterpret_cast<CCObject *>(obj->AsObject())->ForScript_IsDead() == 1 &&
        (!placeable || placeable->IsInventoryEmpty()))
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

        unsigned short action = (unsigned short)data->GetInteger(0);
        _ReadWriteBarrier();
        if (action != (unsigned short)placeable->GetAction(0) && action != (unsigned short)placeable->GetAction(1))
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
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, creator->CGameObject_data.Get(), id, 10, (int)event);
            }
            return 1;
        }

        if (placeable->IsEventEnabled(ScriptConst::EVENT_TYPE_USE) == 1)
        {
            Math::Vector4f delta, direction;
            __m128 actorPosition = _mm_load_ps(&actor->position.x);
            __m128 targetPosition = _mm_load_ps(&placeable->position.x);
            *(__m128 *)&delta = _mm_sub_ps(actorPosition, targetPosition);
            Vector3::Normalized((Vector3 *)&direction, (const Vector3 *)&delta);
            int side = Vector3::Dot3(&placeable->orientation.x, &direction.x) >= 0.0f;
            event = new CScriptEvent;
            event->type = ScriptConst::EVENT_TYPE_USE;
            event->creator = actor->CGameObject_data.Get();
            event->SetInteger(0, side);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, actor->CGameObject_data.Get(), id, 10, (int)event);
        }
    }
    return 1;
}

// FUNCTION: 0x007A87C0
int CSSubActionHandler::Swing(SubAction *sa, CCObject *command)
{
    CCCreature *c = command->GetCreature();
    if (c != 0 && c->IsDead() != 1)
    {
        if (((EffectsHolder *)((char *)c + 0x70))->GetEffectsFlags() & 4)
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
            SwingVec4 n = NormalizeSwingVec4(*(const SwingVec4 *)&t->position - *(const SwingVec4 *)&c->position);
            if (fabs(Vector3::Elevation((const Vector3 *)&n)) > 60.0)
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
                    cc->SignalAttackPending((void *)targetId);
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
                    std::vector<int> v1(0);
                    std::vector<int> v2(0);
                    std::vector<int> v3(0);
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
                if (tc != 0 &&
                    (tc->combatData == 0 || (unsigned int)c->CGameObject_data.Get() != tc->combatData->attackTargetId ||
                     !tc->IsRootMotionLunging()))
                {
                    SwingVec4 spot;
                    spot.x = 0.0f;
                    spot.y = 0.0f;
                    spot.z = 0.0f;
                    int id = c->CGameObject_data.Get();
                    if (t->MeleeRingSpot(id, (Math::Vector4f *)&spot, 0.0f, true, 0))
                    {
                        if (MagnitudeSwingVec4(SubtractPoint(*(const SwingVec4 *)&c->position, spot)) > 0.25f)
                        {
                            SwingVec4 strike;
                            Math::Vector4f *p = t->GetStrikePoint((Math::Vector4f *)&strike, (int)&c->position);
                            if (AngleBetweenSwingVec4((const Vector3 *)&c->orientation,
                                                      NormalizeSwingVec4(StrikeOffset(*(const SwingVec4 *)p, spot))) <
                                30.0)
                                cc->StartRootMotionLunge((__m128 *)&spot);
                        }
                    }
                    else
                        return -5;
                }
            }
        }
        return ((int(__thiscall *)(void *, SubAction *))SubAction::RemainingMs)(this, sa) <= 0;
    }
    return -1;
}

template <> __forceinline ECBase::ECDynArray<CCCreature *>::~ECDynArray()
{
}
template __declspec(noinline) __declspec(nothrow) void std::vector<CCCreature *>::_Tidy();

// v *= s, through three named products
static __forceinline void ScaleInPlace(AlignedVec4 &v, float s)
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
    CCCreature *c = owner->GetCreature();
    if (c != 0)
    {
        if (!c->IsDead())
        {
            if (this->MoveBlockedByHoldPosition(c))
            {
                return -8;
            }
            if (c->Area() != 0)
            {
                MovementPath *path = c->Movement();
                if (path != 0 && subAction->data != 0)
                {
                    Math::Vector4f direction;
                    Math::Vector4f pos;
                    __declspec(align(16)) Vector3 facing; // 16-aligned slot (0x44), 12 bytes used
                    CDataArrays *arrays = subAction->data;
                    arrays->GetVector(0);
                    float angle = arrays->GetFloat(0);
                    float angle2 = arrays->GetFloat(1);
                    bool started = arrays->GetFlag(0) != 0;
                    bool moving = arrays->GetFlag(1) != 0;
                    bool restart = arrays->GetFlag(2) != 0;
                    pos.x = owner->position.x;
                    pos.y = owner->position.y;
                    pos.z = owner->position.z;
                    MovementController *mc = &c->movementController;
                    bool steer;
                    if (restart || !started || mc->state == 1)
                    {
                        steer = true;
                    }
                    else
                    {
                        steer = false;
                        if (mc->state == 2)
                        {
                            steer = true;
                        }
                    }
                    arrays->SetFlag(2, 0);
                    if (c->GetParty() != 0)
                    {
                        if (steer)
                        {
                            id = c->CGameObject_data.Get();
                            int controlledId = ControlledCreatureId(c->GetParty());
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
                        this->SetWeaponState(c, mode, 1);
                        c->stats.Get()->CheckModalAbilities(1, 0, 0);
                        if (c->GetParty() != 0)
                        {
                            c->GetParty()->ForceReplan();
                        }
                    }
                    if (steer)
                    {
                        Vector3::FromAngle(&direction.x, angle);
                        Vector3::FromAngle(&facing.x, angle2);
                        mc->SetDesiredDirection(&direction);
                        mc->SetDesiredFacing(&facing.x);
                        mc->driven = true;
                        mc->SetMoving(moving);
                        float fx = (float)(facing.x * (double)0.1f);
                        float fy = (float)(facing.y * (double)0.1f);
                        float fz = (float)(facing.z * (double)0.1f);
                        direction.x = fx;
                        direction.y = fy;
                        direction.z = fz;
                        direction.v = _mm_add_ps(pos.v, direction.v);
                        id = -1;
                        if (c->IsWithinCombatApproachRange(&id, &direction, true))
                        {
                            mc->SetMoveTarget(id, true);
                        }
                        else
                        {
                            mc->ClearMoveTarget();
                        }
                    }
                    ECBase::ECDynArray<CCCreature *> list(0);
                    Math::Vector4f dir;
                    HandleCreaturesInTheWay(arrays, c, reinterpret_cast<Vector3 *>(Vector3::FromAngle(&dir.x, angle)),
                                            &list);
                    arrays->SetVector(0, &pos);
                    if (mc->state == 0)
                    {
                        if (c->GetParty() != 0)
                        {
                            c->GetParty()->ForceReplan();
                        }
                        c->PlaceObstacle();
                        mc->ClearMoveTarget();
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
void __cdecl CSSubActionHandler::CreaturesInTheWayInCombat(CCCreature *creature, const Vector3 *dir)
{
    Math::Vector4f pos;
    {
        float x = dir->x;
        float y = dir->y;
        float zero = 0.0f;
        float len = sqrtf(y * y + x * x + zero * zero);
        AlignedVec4 n;
        Vector3::Normalized((Vector3 *)&n, dir);
        ScaleInPlace(n, s_blockerProbeStepMax < len ? s_blockerProbeStepMax : len);
        _mm_store_ps(&pos.x, _mm_add_ps(creature->position.v, _mm_load_ps(&n.x)));
    }
    {
        ECBase::ECDynArray<CCCreature *> blockers(0);
        CCArea *area = creature->Area();
        if (area != 0)
        {
            area->CreaturesInTheWay(creature, &pos, 0, &blockers);
            ReactToCreatureInTheWay(creature, &blockers);
        }
    }
}

// FUNCTION: 0x007A99B0
int CSSubActionHandler::MoveToLocation(SubAction *subAction, CCObject *owner)
{
    float dist;
    CCArea *area;
    double d0;
    int mode;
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
    area = creature->Area();
    if (area == 0)
    {
        return -3;
    }
    if (arrays->GetFlag(0) == 0)
    {
        AlignedVec4 g;
        Math::Vector4f pos(creature->position.x, creature->position.y, creature->position.z);
        arrays->SetVector(2, &pos);

        Math::Vector4f *gv = arrays->GetVector(0);
        g.x = gv->x;
        g.y = gv->y;
        g.z = gv->z;
        g.z = area->GroundHeight(&g, 0, 0);
        arrays->SetVector(0, (Math::Vector4f *)&g);
        arrays->SetVector(1, (Math::Vector4f *)&g);
        ClampRangeFloats(arrays);

        d0 = arrays->GetFloat(0);
        double diff = d0 - arrays->GetFloat(1);
        dist = (float)(0.0 > diff ? 0.0 : (arrays->GetFloat(0) - arrays->GetFloat(1)));
        arrays->SetFloat(2, dist);
        mode = arrays->GetInteger(2);

        int los = 1;
        if (arrays->GetFlag(7) != 0)
        {
            los = Combat::LineOfSightToPoint(creature, &g.x, 0xffffffff);
        }

        char cVar2 = (char)SubActions::WithinBand(&pos, arrays->GetVector(0), arrays->GetFloat(0), arrays->GetFloat(1));
        if (cVar2 != 0 && los != 0)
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

extern const float DAT_00AE7538;
extern const double DAT_00B03BE8;

// FUNCTION: 0x007A9BD0
int CSSubActionHandler::MoveToMultiLocations(SubAction *subAction, CCObject *owner)
{
    struct
    {
        Math::Vector4f pos, point, goal;
    } vectors;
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
        vectors.pos.x = creature->position.x;
        vectors.pos.y = creature->position.y;
        vectors.pos.z = creature->position.z;
        data->SetVector(2, &vectors.pos);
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
                Math::Vector4f *v = data->GetVector(i);
                vectors.point.x = v->x;
                vectors.point.y = v->y;
                vectors.point.z = v->z;
                PlainApproachGoal((Vector3 *)&vectors.goal, area, creature, (const Vector3 *)&vectors.point, minimum,
                                  maximum);
                data->SetVector(i, &vectors.goal);
                ++i;
            } while (--remaining);
        }
        ClampRangeFloats(data);
        double d0 = data->GetFloat(0);
        double diff = d0 - data->GetFloat(1);
        data->SetFloat(2, (float)(0.0 > diff ? 0.0 : ((double)data->GetFloat(0) - data->GetFloat(1))));
        ClearAlternate(creature->movementController);
    }

    int current = data->GetInteger(5);
    bool loop = data->GetFlag(15) != 0;
    bool last = !loop && current == count - 1;
    int index = current + 5;
    data->SetVector(1, data->GetVector(index));
    int result = MoveUpdate(creature, data, 0.05f, 7);
    bool flag = data->GetFlag(4) != 0;

    if (last || flag)
        goto done;
    {
        Math::Vector4f *v = data->GetVector(index);
        vectors.point.x = v->x;
        vectors.point.y = v->y;
        vectors.point.z = v->z;
        float distance = data->GetFloat(2);
        if ((loop || current < count - 1) && distance < DAT_00B03BE8)
            distance = DAT_00AE7538;
        bool reached = result != 0;
        if (reached || SubActions::WithinBand(&creature->position, &vectors.point, distance, 0.0f))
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
                if (!reached && (unsigned char)creature->movementController.HasAlternatePath())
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
            done:
                if (result)
                    ClearAlternate(creature->movementController);
                return result;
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
        data->SetVector(4, data->GetVector(index));
        data->SetVector(1, data->GetVector(next + 5));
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
}

// FUNCTION: 0x007AA200
int CSSubActionHandler::ApproachRanged(SubAction *subAction, CCObject *owner)
{
    float zero = 0.0f;
    CCCreature *c = owner->GetCreature();
    if (!HasCreatureAndSubAction(c, subAction))
    {
        return -3;
    }
    CDataArrays *d = subAction->data;
    if (!HasData(d, c))
    {
        return -3;
    }
    CCObject *t = g_clientExoApp->GetObjectById(d->GetObject(0));
    float dist = d->GetFloat(4);
    int dead = d->GetFlag(0xd);
    if (!ApproachTargetValid(t, c, dist, dead))
    {
        return -7;
    }
    CCArea *area = c->Area();
    if (!area)
    {
        return -3;
    }
    Math::Vector4f tp;
    float *tpos = &t->position.x;
    tp.x = tpos[0];
    tp.y = tpos[1];
    tp.z = tpos[2];
    d->SetVector(0, &tp);
    if (d->GetFlag(0) == 0)
    {
        float tm = d->GetFloat(5);
        if (tm > zero)
        {
            int v = (int)(tm * 1000.0);
            c->approachTimer = v;
            c->approachTimerActive = v > 0;
        }
        Math::Vector4f cp;
        cp.x = c->position.x;
        cp.y = c->position.y;
        cp.z = c->position.z;
        d->SetVector(2, &cp);
        d->SetVector(1, &tp);
        d->SetVector(3, &tp);
        ClampRangeFloats(d);
        double rd = (zero > ((double)d->GetFloat(0) - d->GetFloat(1))) ? (double)zero
                                                                       : ((double)d->GetFloat(0) - d->GetFloat(1));
        float r = (float)rd;
        d->SetFloat(2, r);
        int mode = d->GetInteger(2);
        int los = 1;
        if (d->GetFlag(7))
        {
            unsigned int ts = t->CGameObject_data.Get();
            los = Combat::LineOfSight(c, t, ts, 0);
        }
        bool z4 = d->GetFloat(4) == 0.0f;
        unsigned char band = (unsigned char)SubActions::WithinBand(&cp, &t->position, d->GetFloat(0), d->GetFloat(1));
        if ((z4 & band) && los)
        {
            return 1;
        }
        SetWeaponState(c, mode, 1);
        c->stats.Get()->CheckModalAbilities(1, 0, 0);
        if (!SetApproachGoal(c, d, area))
        {
            return -4;
        }
    }
    else
    {
        if (d->GetFlag(5) == 0 && ApproachGoalMoved(c, d, &c->movementController))
        {
            d->SetVector(3, &tp);
            d->SetVector(1, &tp);
            if (!SetApproachGoal(c, d, area))
            {
                return -4;
            }
        }
        if (ApproachTimedOut(c, d))
        {
            return -10;
        }
    }
    return MoveUpdate(c, d, 0.05f, 7);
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
            int ms = (int)(seconds * 1000.0);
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
        if ((unsigned char)target->InMeleeReach(creature, &spot))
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
        if (((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags() & 1)
            return -8;
        bool refresh = false;
        if (!isCreature)
        {
            if (target->AsPlaceable() && target->AsPlaceable()->baseType != 1)
            {
                *(__m128 *)&spot = *(__m128 *)data->GetVector(1);
                if ((unsigned char)target->InMeleeReach(creature, &spot))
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
                Math::Vector4f *old = data->GetVector(1);
                unsigned int targetId = creature->CGameObject_data.Get();
                if (!target->MeleeRingSpot(targetId, &spot, distance, true, 0))
                    return -5;
                AlignedVec4 delta;
                *(__m128 *)&delta = _mm_sub_ps(*(__m128 *)old, *(__m128 *)&spot);
                moved = Vector3::LengthSquared2D(&delta.x) > 0.01f;
            }
            if (moved)
            {
                data->SetVector(1, &spot);
                SetApproachGoal(creature, data, area);
                if (isCreature)
                {
                    data->SetVector(3, data->GetVector(1));
                    if (creature->Movement()->LookAheadApproach(&creature->position, &spot,
                                                                s_pathShortcutBudgetSeconds))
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
    if (result == -9 && creature->PathBlocker() == (int)id && !isCreature)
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

// FUNCTION: 0x007AAB60
CSSubActionHandler::~CSSubActionHandler()
{
    if (handlers != 0)
    {
        operator delete(handlers);
        handlers = 0;
    }
    if (commandSteps != 0)
    {
        operator delete(commandSteps);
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
        CGameEffect *effect = owner->effectList->GetDword_0x0();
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
                anim = ((CCCreature *)owner)->SkipToStateLoop(owner->GetNextAnimation(), anim);
            bool first = data->GetFlag(0) == 1;
            bool sync = data->GetFlag(3) == 1;
            int next = owner->GetNextAnimation();
            _ReadWriteBarrier();
            int newType = effect->effectType;
            _ReadWriteBarrier();
            if (type != newType || first)
            {
                if (sync)
                {
                    int creator = data->GetObject(3);
                    int partner = data->GetObject(2);
                    int ability = data->GetInteger(5);
                    EffectMatcherVector matchers((EffectMatcher::Fn)EffectMatcher::AbilityIs, ability, false);
                    matchers.push_back(EffectMatcher(EffectMatcher::CreatorIs, creator, false));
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
                        EffectMatcherVector ownMatchers((EffectMatcher::Fn)EffectMatcher::AbilityIs, ability, false);
                        ownMatchers.push_back(EffectMatcher(EffectMatcher::CreatorIs, creator, false));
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
                    static_cast<SEffectsHolder *>(owner)->SetAnimationPaused(false);
                type = effect->effectType;
                data->SetInteger(0, type);
                if (type == 8)
                {
                    static_cast<SEffectsHolder *>(owner)->SetAnimationPaused(true);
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
                                PlayEffectOneShotPlaced(owner, reinterpret_cast<int>(action), effect);
                            else
                            {
                                int length = ((CCCreature *)owner)->AnimationStepLength(anim);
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
                            int length = ((CCCreature *)owner)->AnimationStepLength(anim);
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
                int anim = static_cast<SEffectsHolder *>(owner)->GetAnimation()->currentAnimId;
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
                typedef int(__thiscall * RemainingMsWithContext)(CSSubActionHandler *, SubAction *);
                int remaining = reinterpret_cast<RemainingMsWithContext>(&SubAction::RemainingMs)(this, action);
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
                                    g_clientExoApp->GetModule()->CurrentArea()->GetResRef().GetBuffer(), (double)x,
                                    (double)y, (double)z);
                                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4348524b,
                                                                                             &telemetry, 0);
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
                static_cast<SEffectsHolder *>(owner)->SetAnimationPaused(false);
            CCCreature *creature = owner->GetCreature();
            int anim = 0;
            if (!data->GetFlag(0))
            {
                if (type == 8)
                    anim = static_cast<SEffectsHolder *>(owner)->GetAnimation()->currentAnimId;
                else
                {
                    if (data->GetFlag(3) == 1 && creature &&
                        static_cast<unsigned char>(creature->syncAlign.AreBothRatesStopped()))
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
                     static_cast<unsigned char>(creature->syncAlign.AreBothRatesStopped()))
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
    handlers = static_cast<ActionHandler *>(::operator new(54 * sizeof(ActionHandler)));
    for (int i = 0; i < 54; ++i)
        handlers[i] = 0;
    commandSteps = static_cast<ActionHandler *>(::operator new(43 * sizeof(ActionHandler)));
    for (int i = 0; i < 43; ++i)
        commandSteps[i] = 0;

    handlers[1] = &CSSubActionHandler::Swing;
    handlers[0xd] = &CSSubActionHandler::AttackPendingTurn;
    handlers[2] = &CSSubActionHandler::ShotPending;
    handlers[3] = &CSSubActionHandler::WaitForAnimationLength;
    handlers[6] = &CSSubActionHandler::AimWait;
    handlers[7] = &CSSubActionHandler::Conjure;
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

    InitializeCombatProgress(this, 7u);
}

// From src/Game/0x007A26E0_CSSubActionHandler_DrawOrSheathe.cpp
#include "CSSubActionHandler.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "AnimBase.h"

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
            creature->AddSubAction(0x25, (int)data, 1, 1, 0);

            data = new CDataArrays;
            data->SetFlag(0, 1);
            owner->AddSubAction(5, (int)data, 0, 1, 0);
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
                creature->AddSubAction(0x25, (int)data, 1, 1, 0);
            }
            else
            {
                creature->SetCombatTrees(draw);
            }
        }
    }
    return 1;
}

// From src/Game/0x007A83C0_CCItem_AddReservationIfAbsent.cpp
// FUNCTION: 0x007A83C0
void CCItem::AddReservationIfAbsent(unsigned int id)
{
    if (reservations.IndexOf(id) == -1)
        // the exe pushes through the folded pointer-element push_back (0x006F1340, as CCObject::AddAttachedObject
        // does); this unit's own std::vector<unsigned int>::push_back is 0x007A8330
        reinterpret_cast<std::vector<void *> *>(&reservations)->push_back(reinterpret_cast<void *const &>(id));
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
        creature->AddSubAction(0x27, reinterpret_cast<int>(prepare), 0, 0, 0);
        CDataArrays *attack = new CDataArrays;
        attack->SetObject(0, id);
        attack->SetInteger(2, subAction->data->GetInteger(2));
        creature->AddSubAction(2, reinterpret_cast<int>(attack), 0, 0, 0);
        return 1;
    }

    bool turnAttack = false;
    if (creature->GetAppearanceHasTurnAttacks())
    {
        struct
        {
            Math::Vector4f strike;
            Math::Vector4f offset;
            __declspec(align(16)) Vector3 direction;
        } vectors;
        target->GetStrikePoint(&vectors.strike, reinterpret_cast<int>(&creature->position));
        vectors.offset.v = _mm_sub_ps(vectors.strike.v, creature->position.v);
        Vector3::Normalized(&vectors.direction, reinterpret_cast<const Vector3 *>(&vectors.offset));
        float angle = Vector3::AngleBetweenUnitDegrees(&creature->orientation, &vectors.direction);
        float delta = static_cast<float>(angle - 90.0);
        volatile float magnitude = static_cast<float>(fabs(static_cast<double>(delta)));
        turnAttack = magnitude <= 45.0f;
    }
    if (!turnAttack)
    {
        CDataArrays *prepare = new CDataArrays;
        prepare->SetObject(0, id);
        creature->AddSubAction(0x27, reinterpret_cast<int>(prepare), 0, 0, 0);
        CDataArrays *attack = new CDataArrays;
        attack->SetObject(0, id);
        attack->SetInteger(2, subAction->data->GetInteger(2));
        creature->AddSubAction(1, reinterpret_cast<int>(attack), 0, 1, 0);
        return 1;
    }

    CDataArrays *turn = new CDataArrays;
    turn->SetObject(0, id);
    creature->AddSubAction(0x0d, reinterpret_cast<int>(turn), 0, 1, 0);
    return 1;
}

static __forceinline bool HasCombatState(const int &state)
{
    return state != 0;
}

static __forceinline const ObjectTimer &Timer(const CCCreature &creature)
{
    return *creature.objectTimer;
}

static __forceinline void UpdateApproach(CCCreature *creature, CDataArrays *data, Math::Vector4f &goal,
                                         unsigned &target)
{
    MovementController &controller = creature->movementController;
    bool combatApproach = data->GetFlag(2) != 0;
    target = -1;
    if (!combatApproach && creature->IsWithinCombatApproachRange(&target, &goal, false))
        controller.SetMoveTarget(target, true);
    else
        controller.ClearMoveTarget();
}

static __forceinline void UpdateIfHidden(MovementController &controller, MoveUpdateFrame &frame, CCCreature *creature)
{
    if (!controller.visible)
    {
        controller.Update(reinterpret_cast<MovementUpdate *>(&frame));
        creature->SetPosition(&frame.position, false);
        creature->SetOrientation(&frame.facing.v);
    }
}

static __forceinline int GetMoveTargetId(const MovementController &controller)
{
    return controller.moveTargetId;
}

static __forceinline void StartMoving(MovementController &controller, CCCreature *creature, CDataArrays *data,
                                      MovementPath *path)
{
    controller.driven = false;
    bool run = false;
    bool walking = data->GetFlag(1) != 0;
    if ((walking || HasCombatState(creature->combatData->combatState)) && !controller.suppressRun &&
        path->IsLongPath(2.0f))
        run = true;
    controller.SetMoving(run);
}

// FUNCTION: 0x007A9130
int CSSubActionHandler::MoveUpdate(CCCreature *__restrict creature, CDataArrays *__restrict data, float radius,
                                   int flags)
{
    static bool s_reactToBlockersInCombat = true;
    static const double s_stalledMoveDistanceSquared = 0.00039999998989515007;
    MovementPath *path = creature->Movement();
    CCArea *area = creature->Area();
    if (!path || !area)
        return FilterMoveResult(creature, -3);
    if (path->inTheWayState == 4)
        return FilterMoveResult(creature, 0);
    bool moving = data->GetFlag(0) != 0;
    bool repath = data->GetFlag(3) != 0;
    bool failed = data->GetFlag(4) != 0;
    struct MovementVectors
    {
        __declspec(align(16)) Math::Vector4f goal, previous, delta, direction;
    } vectors;
    unsigned approachTarget;
    Math::Vector4f *v = data->GetVector(1);
    vectors.goal.x = v->x;
    vectors.goal.y = v->y;
    vectors.goal.z = v->z;
    v = data->GetVector(4);
    vectors.direction.x = v->x;
    vectors.direction.y = v->y;
    vectors.direction.z = v->z;
    Math::Vector4f *dir = 0;
    if (flags & 8)
        dir = &vectors.direction;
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
        int result = reinterpret_cast<CCObject *>(area)->RequestPath(creature, &vectors.goal, dir);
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
            StartMoving(creature->movementController, creature, data, path);
        }
    }
    if (flags & 2)
    {
        data->SetFlag(0, 1);
        int result = 0;
        UpdateApproach(creature, data, vectors.goal, approachTarget);
        __declspec(align(16)) MoveUpdateFrame frame;
        frame.dtMs = Timer(*creature).deltaMilliseconds;
        CCArea *frameArea = creature->GetArea();
        CClientExoApp *app = g_clientExoApp;
        frame.area = frameArea;
        frame.position.v = creature->position.v;
        frame.facing.v = creature->orientation.v;
        frame.targetObject = app->GetObjectById(GetMoveTargetId(creature->movementController));
        UpdateIfHidden(creature->movementController, frame, creature);
        v = data->GetVector(2);
        vectors.previous.x = v->x;
        vectors.previous.y = v->y;
        vectors.previous.z = v->z;
        int waypoint = path->NextWaypoint();
        data->SetVector(2, &frame.position);
        data->SetInteger(0, waypoint);
        Math::Vector4f *point = static_cast<Math::Vector4f *>(path->GetWaypoint(&vectors.delta, waypoint));
        vectors.delta.v = _mm_sub_ps(point->v, creature->position.v);
        if (creature->IsInCombat())
        {
            if (s_reactToBlockersInCombat)
                CreaturesInTheWayInCombat(creature, reinterpret_cast<Vector3 *>(&vectors.delta));
        }
        else
        {
            ECBase::ECDynArray<CCCreature *> list(0);
            int r = HandleCreaturesInTheWay(data, creature, reinterpret_cast<Vector3 *>(&vectors.delta), &list);
            if (r == 1)
                ReactToCreatureInTheWay(creature, &list);
            else if (r == 2)
                return FilterMoveResult(creature, 1);
        }
        KeepWalkerOutOfConversation(creature, &creature->orientation.x);
        float band = data->GetFloat(2);
        unsigned char within = (unsigned char)SubActions::WithinBand(&frame.position, &vectors.goal, band, 0.0f);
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
                sight = Combat::LineOfSightToPoint(creature, &data->GetVector(0)->x, -1);
            if (!sight)
            {
                if ((band -= 1.0) >
                    CCObject::PersonalSpaces(reinterpret_cast<int *>(creature), reinterpret_cast<int *>(object)))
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
                __declspec(align(16)) Math::Vector4f pos;
                pos.x = creature->position.x;
                pos.y = creature->position.y;
                pos.z = creature->position.z;
                if (Math::Vector4f::DistanceSquaredXY(&pos.x, &vectors.previous.x) < s_stalledMoveDistanceSquared)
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

static __forceinline CDataArrays *ActionData(SubAction *subAction)
{
    return subAction->data;
}

int __cdecl GetAbilityType(unsigned int ability, int hint);

static __forceinline void SetPendingItem(CCCreature *creature, CScriptEvent *event, int ability, int itemId)
{
    typedef bool(__thiscall * SetItemWithContext)(CCCreature *, void *, int, int, int);
    reinterpret_cast<SetItemWithContext>(&Abilities::SetItemObjectForAbility)(creature, event, ability, itemId, 2);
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
    Math::Vector4f *position = ActionData(subAction)->GetVector(0);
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
    SetPendingItem(creature, event, ability, itemId);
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
        creature->AddSubAction(7, reinterpret_cast<int>(preparation), 0, 1, 0);
        CDataArrays *useAbility = new CDataArrays(*ActionData(subAction));
        useAbility->SetFlag(0, 0);
        useAbility->SetFlag(1, (~flags) & 1);
        creature->AddSubAction(8, reinterpret_cast<int>(useAbility), 0, 1, 0);
        SubActionProgress *progress = owner->GetOrCreateSubActionProgress();
        if (progress != 0)
        {
            progress->subActionType = 0;
            reinterpret_cast<ClampedUnitFloat *>(progress)->SetValue(0.0f);
            progress->interrupted = 0;
        }
        if (flags & 1)
        {
            CCObject *target = g_clientExoApp->GetObjectById(targetId);
            QueueAimFireIfSeen(creature, target, &targetPosition.x);
        }
        FormPackage::AcquireForAbility(ability);
        return 1;
    }

    return -1;
}

float CSSubActionHandler::s_blockerProbeStepMax = 0.25f;
float CSSubActionHandler::s_flyMaxDistance = 30.0f;
int CSSubActionHandler::s_standingLimitMs = 1000;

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
