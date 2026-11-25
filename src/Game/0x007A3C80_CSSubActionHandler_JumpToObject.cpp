#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <xmmintrin.h>
#include <intrin.h>
#include "CSSubActionHandler.h"
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "EffectsHolder.h"
#include "SubAction.h"
#include "CDataArrays.h"
#include "MovementPath.h"
#include "ArrivalPoint.h"
#include "GameModeLoadingData.h"
#undef GetObject

// CSAreaList.h and CCArea.h cannot share a unit yet (each pulls in its own CResGFF); only this lookup is used.
class CSAreaList {
public:
    int FindAreaIndexById(unsigned);
};

class CCPlayer {
public:
    CCObject* GetControlledCreature();
};

int __cdecl RandomSymmetric(int n);

struct __declspec(align(16)) JumpVectors {
    Math::Vector4f facing, pos, outPos, d;
    Math::Vector4f scaleDefault, normalPlaceable, scaleCreature, nearest;
    Math::Vector4f normalCreature, normalDefault;
};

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

