#include <xmmintrin.h>
#include "CSSubActionHandler.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "EffectsHolder.h"
#include "SubAction.h"
#include "CDataArrays.h"
#include "MovementPath.h"
#include "MovementParameters.h"

#undef GetObject

__declspec(align(16)) struct Vector4 {
    float x, y, z, w;
};

struct Vec3 {
    float x, y, z;
};
struct __declspec(align(16)) JumpLocals { Vec3 out; int padding[4]; int flag; Vector4 a0, a1, d; };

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
