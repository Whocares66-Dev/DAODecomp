#include "CSSubActionHandler.h"
#include "CDataArrays.h"
#include <windows.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "EffectsHolder.h"
#include "SubAction.h"
#include "MovementPath.h"
#include "ArrivalPoint.h"
#include "GameModeLoadingData.h"
#include "MovementParameters.h"
#include "SmartData/Attribute.h"
#include "CCObject.h"
#include "CGameEffect.h"
#include "SEffectsHolder.h"
#include "CombatAnimPicker.h"  // verified class header (tools/adopt.py)
#include "CSubActionController.h"  // verified class header (tools/adopt.py)
#include "SubActionPool.h"  // verified class header (tools/adopt.py)
#include "CCPlayer.h"
#include "CSAreaList.h"
#include "SubAction.h"  // verified class header (tools/adopt.py)
#include "ClampedUnitFloat.h"
#include "Command.h"  // verified class header (tools/adopt.py)
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
#include "Stub.h"

// The two verified headers have unrelated auxiliary declarations with
// overlapping names. Keep EffectsHolder's auxiliary types distinct.
#define Stub EffectsHolderStub
#undef Stub
#undef vector
#undef Template


class CCParty {
public:
    char pad0[0xa4];
    Stub holdPositions;
};

#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef GetObject

int __cdecl RandomSymmetric(int n);

struct __declspec(align(16)) JumpVectors {
    Math::Vector4f facing, pos, outPos, d;
    Math::Vector4f scaleDefault, normalPlaceable, scaleCreature, nearest;
    Math::Vector4f normalCreature, normalDefault;
};

__declspec(align(16)) struct Vector4 {
    float x, y, z, w;
};

struct Vec3 {
    float x, y, z;
};

struct __declspec(align(16)) JumpLocals { Vec3 out; int padding[4]; int flag; Vector4 a0, a1, d; };

struct EffectBuf {
    int pad[9];
    float f24;
    unsigned char b28;
};

struct P2 {
    int pad[3];
    int a0c;
    int pad2;
    int a14;
};

inline bool IsClipDone(SubAction *sa) {
    return (sa->durationMs - sa->elapsedMs) <= 0;
}

struct ClipRequest {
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

__declspec(align(16)) struct ClipPlacement {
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

struct ClipArgs {
    int partner;              // 0x00
    unsigned char holder;     // 0x04
    unsigned char p5, p6, p7;
    int tableId;              // 0x08
    int rowId;                // 0x0c
    unsigned char zeroB;      // 0x10
    unsigned char p11, p12, p13;
    float f2;                 // 0x14
    float f0;                 // 0x18
    int pad1C;                // 0x1c
    __declspec(align(16)) Math::Vector4f vec; // 0x20
    unsigned char b1;         // 0x30
    unsigned char b2;         // 0x31
    unsigned char p32, p33;
    int pad34;                // 0x34
    float zf;                 // 0x38
};

void operator delete(void *p);

inline CSubActionController::~CSubActionController() {}


// From src/Game/0x007A2210_CSSubActionHandler_ApproachTimedOut.cpp

// FUNCTION: 0x007A2210
bool __stdcall CSSubActionHandler::ApproachTimedOut(void *creature, void *data)
{
    CDataArrays *arrays = (CDataArrays *)data;
    if (arrays->GetFloat(5) > 0.0f) {
        CCCreature *c = (CCCreature *)creature;
        if (c->UpdateApproachTimeout()) {
            return true;
        }
    }
    return false;
}

// From src/Game/CSSubActionHandler.cpp
// FUNCTION: 0x007A2260
bool __stdcall CSSubActionHandler::HasData(int data, int creature)
{
    return data ? true : false;
}

// From src/Game/0x007A3C80_CSSubActionHandler_JumpToObject.cpp
// FUNCTION: 0x007A3C80
int CSSubActionHandler::JumpToObject(SubAction *subAction, CCObject *owner)
{
    CCCreature *creature = owner->GetCreature();
    CDataArrays *arrays = subAction->data;
    CCObject *target = g_clientExoApp->GetObjectById(arrays->GetObject(0));
    if (creature != 0 && creature->IsDead() != 1 && target != 0
        && target->CGameObject_data.Get() != creature->CGameObject_data.Get()) {
        JumpVectors v;
        __m128 lhs, rhs, fv, posValue;
        void* normalOut;
        v.pos.x = 0.0f; v.pos.y = 0.0f; v.pos.z = 0.0f;
        v.facing.x = 0.0f; v.facing.y = 0.0f; v.facing.z = 0.0f;
        _ReadWriteBarrier();
        int ty = target->objectType;
        switch (ty) {
        default:
            rhs = *(__m128*)Vector3::Scale3(&v.scaleDefault, (float*)&target->orientation, creature->PersonalSpace());
            lhs = *(__m128*)&target->position;
            normalOut = &v.normalDefault;
        _ReadWriteBarrier();
        posValue = _mm_add_ps(lhs, rhs);
        v.pos.v = posValue;
        v.d.v = _mm_sub_ps(_mm_load_ps((float*)&target->position), posValue);
        fv = *(__m128*)Vector3::Normalized((Vector3*)normalOut, (const Vector3*)&v.d);
            goto StoreLocation;
        case 13:
            *(__m128*)&v.pos = *(__m128*)&target->position;
            fv = *(__m128*)&target->orientation;
            goto StoreLocation;
        case 10:
            {
                CCPlaceable* pl = target->AsPlaceable();
                *(__m128*)&v.pos = *(__m128*)pl->GetNearestPointInList(&v.nearest, &pl->position);
                *(__m128*)&v.d = _mm_sub_ps(*(__m128*)&pl->position, *(__m128*)&v.pos);
                void* normalized = Vector3::Normalized((Vector3*)&v.normalPlaceable, (const Vector3*)&v.d);
                _ReadWriteBarrier();
                fv = *(__m128*)normalized;
            }
            goto StoreLocation;
        case 6:
            {
                CCCreature* pc = target->GetCreature();
                if (pc && pc->IsControlled() && creature->InPartyByte()) {
                    creature->PlaceInPartyFormation(pc, (float *)&v.pos);
                    fv = *(__m128*)&creature->orientation;
                    goto StoreLocation;
                }
                float angle = (float)RandomSymmetric(0x168) * 0.017453279346227646;
                Vector3::RotateAboutAxis((Vector3*)&v.d, Vector3::UnitX(), Vector3::UnitZ(), angle);
                float ts = target->PersonalSpace();
                float s = creature->PersonalSpace() + ts;
                lhs = *(__m128*)Vector3::Scale3(&v.scaleCreature, &v.d.x, s);
                rhs = *(__m128*)&target->position;
                normalOut = &v.normalCreature;
            }
        }
        _ReadWriteBarrier();
        posValue = _mm_add_ps(lhs, rhs);
        v.pos.v = posValue;
        v.d.v = _mm_sub_ps(_mm_load_ps((float*)&target->position), posValue);
        fv = *(__m128*)Vector3::Normalized((Vector3*)normalOut, (const Vector3*)&v.d);
    StoreLocation:
        *(__m128*)&v.facing = fv;
    Area:
        {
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
            if (area == creature->GetArea()) {
                creature->SetPosition(&v.outPos, false);
                creature->SetOrientation((const __m128 *)&v.facing);
                creature->ReattachAreasOfEffect(&v.outPos, area->CGameObject_data.Get());
                return 1;
            }
            CCPlayer *player = g_clientExoApp->player;
            if (player != 0) {
                CCObject *controlled = player->GetControlledCreature();
                if (creature == controlled->GetCreature()) {
                    CCModule *module = g_clientExoApp->GetModule();
                    CSAreaList *areas = *(CSAreaList **)((char *)module + 0x2CC);  // CCModule::areaList (CCModule.h cannot share a unit with CCArea.h yet)
                    if (areas != 0) {
                        int idx = areas->FindAreaIndexById(area->CGameObject_data.Get());
                        if (idx != -1) {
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
    }
    return -3;
}

// From src/Game/0x007A4100_CSSubActionHandler_JumpToLocation.cpp
// FUNCTION: 0x007A4100
int CSSubActionHandler::JumpToLocation(SubAction *subAction, CCObject *owner)
{
    JumpLocals v;
    v.a0.x = 0; v.a0.y = 0; v.a0.z = 0;
    v.a1.x = 0; v.a1.y = 0; v.a1.z = 0;
    v.out.x = 0; v.out.y = 0; v.out.z = 0;
    CDataArrays *arrays = subAction->data;
    *(__m128 *)&v.a0 = *(__m128 *)arrays->GetVector(0);
    *(__m128 *)&v.a1 = *(__m128 *)arrays->GetVector(1);
    int obj = arrays->GetObject(0);
    v.flag = arrays->GetFlag(0);
    CCArea *area = g_clientExoApp->GetAreaById(obj);
    CCCreature *c = owner->GetCreature();
    if (c != 0 && c->IsDead() != 1 && area != 0) {
    if (c->GetArea() == 0 && c->charType == 1) return 0;
    c->Play(1, 1.0f, -2.0f, 1);
    int mover = owner->CGameObject_data.Get();
    c->Movement()->parameters->moverId = mover;
    if (c->InPartyByte() && !c->IsControlled()) {
        CCCreature *controlled = g_clientExoApp->GetControlledCreature();
        if (controlled != 0) {
            *(__m128 *)&v.d = _mm_sub_ps(*(__m128 *)&v.a0, *(__m128 *)&controlled->position);
            if (Vector3::LengthSquared2D((float *)&v.d) < 0.01f) {
                c->PlaceInPartyFormation(controlled, (float *)&v.a0);
            }
        }
    }
    int r = area->GetSafeLocation((Math::Vector4f *)&v.a0, 20.0f, c->Movement(), v.flag, (Math::Vector4f *)&v.out, true, 1, 0.0f);
    if (r == 1) {
    ((EffectsHolder *)(SEffectsHolder *)c)->RemoveSyncEffects();
    c->syncAlign.SetRate(0.0f);
    c->syncAlign.StopPartnerRate();
    c->Movement()->Clear();
    CCPlayer *player = g_clientExoApp->player;
    CCArea *cur = c->GetArea();
    if (area == cur) {
        c->SetPosition((Math::Vector4f *)&v.out, false);
        c->ReattachAreasOfEffect((Math::Vector4f *)&v.out, area->CGameObject_data.Get());
    } else {
        if (player != 0) {
            c->ReattachAreasOfEffect((Math::Vector4f *)&v.out, -1);
        }
        c->SetLocation(area, &v.out, 0);
        if (player == 0) c->ReattachAreasOfEffect((Math::Vector4f *)&v.out, area->CGameObject_data.Get());
    }
    c->SetOrientation((__m128 *)&v.a1);
    return 1;
    }
    c->Movement()->Clear();
    }
    return -1;
}

// From src/Game/0x007A4D50_CSSubActionHandler_PlayClipTimed.cpp
// FUNCTION: 0x007A4D50
void __cdecl CSSubActionHandler::PlayClipTimed(CCCreature *creature, int p2, unsigned int value, void *out)
{
    int ms = creature->AnimationStepLength(value);
    ApplyAnimationPlacement(creature, ms, out);
    EffectBuf *e = (EffectBuf *)out;
    float f;
    if (e->f24 < 0.01) {
        f = -1.0f;
    } else {
        f = 3.0f;
    }
    creature->Play(value, 1.0f, f, e->b28);
    P2 *p = (P2 *)p2;
    if (p != 0) {
        p->a14 = p->a0c + ms;
    }
}

// From src/Game/0x007A59C0_CSSubActionHandler_ApproachTargetValid.cpp
// FUNCTION: 0x007A59C0
bool __stdcall CSSubActionHandler::ApproachTargetValid(void *target, void *creature, float distance, int allowDead)
{
    CCObject *t = (CCObject *)target;
    CCObject *c = (CCObject *)creature;
    if (t == 0) {
        return false;
    }
    if (t->ForScript_IsDead() != 0) {
        if (allowDead == 0) {
            return false;
        }
    }
    if (c->areaId != t->areaId) {
        return false;
    }
    int a = t->CGameObject_data.Get();
    int b = c->CGameObject_data.Get();
    if (b == a && distance == 0.0f) {
        return false;
    }
    return true;
}

// From src/Game/0x007A5E80_CSSubActionHandler_PlayClipOnce.cpp
// FUNCTION: 0x007A5E80
int CSSubActionHandler::PlayClipOnce(void* subAction, void* creature, int value, int p4, unsigned char p5, unsigned char p6, unsigned char p7)
{
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->data;
    int result = 0;
    if (arrays != 0) {
        if (arrays->GetFlag(0) == 0) {
            arrays->SetFlag(0, 1);
            __declspec(align(16)) int placement[4];
            ClipRequest req;
            unsigned char *pb = (unsigned char *)placement;
            req.f34 = 0.0f;
            req.f38 = 0.0f;
            req.f40 = 0.0f;
            req.f44 = 0.0f;
            req.f48 = 0.0f;
            req.f58 = 0.0f;
            req.b24 = p5;
            req.f00 = 0.0f;
            req.a20 = p4;
            req.f04 = 0.0f;
            req.f08 = 0.0f;
            req.f10 = 0.0f;
            req.f14 = 1.0f;
            req.c28 = 0;
            req.d2c = 0;
            req.b50 = 0;
            req.b51 = 0;
            req.i54 = 0;
            req.e30 = p6;
            pb[0] = 0;
            pb[1] = 0;
            req.b18 = 0;
            CSSubActionHandler::ComputeClipPlacement(creature, &req.a20, pb);
            req.b18 = p7;
            CSSubActionHandler::PlayClipTimed((CCCreature *)(creature), (int)subAction, value, placement);
        }
        if (sa->durationMs - sa->elapsedMs <= 0) {
            result = 1;
        }
    } else {
        result = -3;
    }
    return result;
}

// From src/Game/0x007A6C10_CSSubActionHandler_PlayClipWithPlacement.cpp
// FUNCTION: 0x007A6C10
void CSSubActionHandler::PlayClipWithPlacement(CSSubActionHandler* self, int value, bool flag, void* clipRequest)
{
    if (flag) {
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
    void **vt = *(void ***)self;
    ((void (__thiscall *)(void *, int, float, float, int))vt[0x2c])(self, value, 1.0f, -2.0f, 1);
}

// From src/Game/0x007A6DA0_CSSubActionHandler_SyncEffectPlacement.cpp
// FUNCTION: 0x007A6DA0
void __cdecl CSSubActionHandler::SyncEffectPlacement(CCObject* self, CGameEffect* effect, void* out)
{
    ClipArgs a;
    a.zf = 0.0f;
    a.zeroB = 0;
    a.pad34 = 0;
    SEffectsHolder& holder = *(SEffectsHolder*)((char*)self + 0x70);  // CCObject's SEffectsHolder base, taken without the null test the conversion adds
    a.holder = holder.IsHolderCreator(effect);
    int partner = holder.SyncPartner(effect);
    a.partner = partner;
    a.rowId = effect->abilityId;
    a.tableId = 0x65;
    if (a.holder) {
        CCCreature* actor = self->GetCreature();
        if (actor) {
            SyncAlign* al = &actor->syncAlign;
            SyncRecord* sub = al->record;
            if (sub) {
                sub->dwarfOffset = 1.0f;
            }
            al->SetDwarfOffsetFromTable(0x65, a.rowId, partner);
        }
    }
    CDataArrays* arr = &effect->engineParams;
    a.f2 = arr->GetFloat(2);
    a.b1 = arr->GetInteger(1) == 1;
    a.f0 = arr->GetFloat(0);
    a.b2 = arr->GetInteger(1) == 2;
    *(__m128*)&a.vec = *(__m128*)arr->GetVector(2);
    ComputeClipPlacement(self, &a, out);
}

// From src/Game/0x007AAB60_CSSubActionHandler_CSSubActionHandler.cpp
// FUNCTION: 0x007AAB60
CSSubActionHandler::~CSSubActionHandler()
{
    if (handlers != 0) {
        operator delete(handlers);
        handlers = 0;
    }
    if (commandSteps != 0) {
        operator delete(commandSteps);
        commandSteps = 0;
    }
    pool.ReleaseAll();
}

// From src/Game/0x007AB830_CSSubActionHandler_CSSubActionHandler.cpp
// FUNCTION: 0x007AB830
CSSubActionHandler::CSSubActionHandler()
    : pool(8), progressTypes(0), combatAnimPicker()
{
    handlers = 0;
    commandSteps = 0;
}

// From src/Game/0x007A2270_CSSubActionHandler_ClampRangeFloats.cpp
// FUNCTION: 0x007A2270
void __stdcall CSSubActionHandler::ClampRangeFloats(void *data)
{
    CDataArrays *arrays = (CDataArrays *)data;
    float local_4 = arrays->GetFloat(0);
    float fVar1 = arrays->GetFloat(1);
    if (local_4 < 0.0f) {
        local_4 = 0.0f;
        arrays->SetFloat(0, 0.0f);
    }
    if (fVar1 < 0.0f) {
        fVar1 = 0.0f;
        arrays->SetFloat(1, fVar1);
    }
    if (fVar1 > local_4) {
        arrays->SetFloat(0, fVar1);
    }
}

// From src/Game/0x007A3130_CSSubActionHandler_StoreProgress.cpp
// FUNCTION: 0x007A3130
void __stdcall CSSubActionHandler::StoreProgress(void *progress, void *subAction, int result)
{
    if (progress != 0 && subAction != 0) {
        if (result == 0) {
            ((ClampedUnitFloat *)progress)->SetValue(((SubAction *)subAction)->GetProgress());
            return;
        }
        if (result == 1) {
            ((ClampedUnitFloat *)progress)->SetValue(1.0f);
            return;
        }
        ((ClampedUnitFloat *)progress)->SetValue(0.0f);
    }
}

// From src/Game/0x007A3190_CSSubActionHandler_FilterMoveResult.cpp
// FUNCTION: 0x007A3190
int __stdcall CSSubActionHandler::FilterMoveResult(void *creature, int result)
{
    if (result == 0 || result == 2) {
        if (MoveBlockedByHoldPosition(creature)) {
            return -8;
        }
    }
    return result;
}

// From src/Game/0x007A2240_CSSubActionHandler_HasCreatureAndSubAction.cpp
// FUNCTION: 0x007A2240
bool __stdcall CSSubActionHandler::HasCreatureAndSubAction(void *creature, void *subAction)
{
    if (creature == 0)
        return false;
    return subAction != 0 ? true : false;
}

// From src/Game/0x007A2AE0_CSSubActionHandler_MoveBlockedByHoldPosition.cpp
// FUNCTION: 0x007A2AE0
bool __stdcall CSSubActionHandler::MoveBlockedByHoldPosition(void *creature)
{
    CCCreature *c = (CCCreature *)creature;
    unsigned int flags = ((EffectsHolder *)((char *)creature + 0x70))->GetEffectsFlags();
    if ((flags & 1) != 0) {
        return true;
    }
    if (c->GetCurrentCommand() != 0) {
        Command *cmd = (Command *)c->GetCurrentCommand();
        if (cmd->playerIssued == 0) {
            if (((Stub *)((char *)creature + 0x4f8))->GetByte_0xC()) {
                if (c->GetParty() != 0) {
                    if (c->GetParty()->holdPositions.GetByte_0xC()) {
                        if (cmd->RespectsHoldPosition()) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
