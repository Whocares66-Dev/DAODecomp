#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "EffectsHolder.h"
#include "RootMotion.h"
#include "AnimBase.h"

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

// FUNCTION: 0x006554B0
int ScriptCommand::SETPOSITION(int, int)
{
    Vec4 pos;
    float objF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int flag;
    Vec4 out;
    if (g_pVirtualMachine->StackPopObject((int*)&objF) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* obj = (CCObject*)g_clientExoApp->GetGameObjectById(*(int*)&objF);
    if (obj == 0)
        return 0;
    if ((CCObject*)obj->vf18() == 0)
        return 0;
    CCObject* o = (CCObject*)obj->vf18();
    if (o == 0)
        return 0;
    if ((CCObject*)o->vf18() == 0)
        return 0;
    if (flag == 0 || o->objectType != 6) {
        o->SetPosition((Math::Vector4f*)&pos, false);
        return 0;
    }
    CCCreature* c = o->GetCreature();
    CCArea* area = o->Area();
    if (area != 0 && c != 0) {
        if (c->InPartyByte()) {
            if (!c->IsControlled()) {
                CCCreature* controlled = g_clientExoApp->GetControlledCreature();
                if (controlled != 0) {
                    Vec4 diff;
                    _mm_store_ps((float*)&diff, _mm_sub_ps(_mm_load_ps((float*)&pos), _mm_load_ps((float*)&controlled->position)));
                    if (Vector3::LengthSquared2D((float*)&diff) < 0.01f)
                        c->PlaceInPartyFormation(controlled, &pos.x);
                }
            }
        }
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        int r = area->GetSafeLocation((Math::Vector4f*)&pos, 5.0f, c->Movement(), 1, (Math::Vector4f*)&out, true, 1, 0.0f);
        if (r == 1) {
            ((EffectsHolder*)(SEffectsHolder*)c)->RemoveSyncEffects();
            c->syncAlign.SetRate(0.0f);
            c->syncAlign.StopPartnerRate();
            AnimBase* anim = c->GetAnimation();
            anim->rootMotion.Reset();
            c->SetPosition((Math::Vector4f*)&out, false);
            return 0;
        }
    }
    return 0;
}


