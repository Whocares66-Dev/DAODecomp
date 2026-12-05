// The original translation unit of the object 0x007E96B0..0x007E9860 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#include "CPhysicsTriggerReport.h"
#include "CCPlaceable.h"
#include "VisualEffectParams.h"
#include "CClientExoApp.h"

struct PhysicsCtrlUser
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C(void *p, int n);
};

class NxActor;

namespace Physics
{
unsigned int __cdecl GetActorObjectId(NxActor *actor);

void *__cdecl GetControllerUser(NxActor *actor);

} // namespace Physics

#include "SoundManager.h"
#include "SoundPlayParams.h"
#include "CCVisualEffect.h"
#include "AnimBaseVFX.h"
#include "AnimModelLods.h"
#include "CRules.h"
#include "SoundEventInstance.h"
#include "VisualEffectCache.h"

extern CRules *g_rules;

extern VisualEffectCache g_visualEffectCache;

#include "AnimBase.h"
#include "FixedArray.h"
#include "Graphics/IBaseObject.h"
#include "ECBase/ECDynArray.h"

bool IsLogSuppressed();

extern ECBase::ECString g_emptyWString;

namespace
{
typedef VisualEffectCache::VisualEffectEntry VisualEffectCacheEntry;

__forceinline ECBase::ECString &ArrayElement(WStringArray &array, unsigned index)
{
    if (index >= array.count)
    {
        return g_emptyWString;
    }
    return array.items[index];
}

__forceinline float &ArrayElement(FixedArray<float> &array, unsigned index)
{
    if (index >= array.count)
    {
        return FixedArray<float>::s_default;
    }
    return static_cast<float *>(array.data)[index];
}

__forceinline const wchar_t *StringChars(const ECBase::ECString &text)
{
    return text.c_str();
}

__forceinline Graphics::IBaseObject *CurrentModel(AnimBase *anim)
{
    return anim->modelLods->currentModel;
}

} // namespace

// From src/Physics/0x007E96B0_CPhysicsTriggerReport_OnTrigger.cpp
// FUNCTION: 0x007E96B0
void CPhysicsTriggerReport::OnTrigger(TriggerObj *a, unsigned char flags, TriggerObj *b, unsigned char c,
                                      unsigned char d)
{
    unsigned char fl = flags;
    unsigned char cc = c;
    if ((fl & 0x10) != 0 && (cc & 4) != 0)
    {
        if (d & 1)
        {
            a->vf04();
            b->vf04();
            CClientExoApp *app = g_clientExoApp;
            unsigned int oid = Physics::GetActorObjectId((NxActor *)b->f10);
            CCPlaceable *pl = (CCPlaceable *)app->GetPlaceableById(oid);
            if (pl != 0)
            {
                void *pv = Physics::GetControllerUser((NxActor *)a->f10);
                if (pv != 0)
                {
                    pl->RaiseTrapTriggeredEvent(((SmartData::Attribute<unsigned int> *)((char *)pv + 4))->Get(),
                                                (char *)b + 0x20);
                }
            }
            return;
        }
        else if (d & 2)
        {
            a->vf04();
            b->vf04();
            void *pv = Physics::GetControllerUser((NxActor *)a->f10);
            if (pv != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCPlaceable *pl = (CCPlaceable *)app->GetPlaceableById(Physics::GetActorObjectId((NxActor *)b->f10));
                if (pl != 0 && pl->baseType == 1 && pl->doorMoving == 0)
                {
                    ((PhysicsCtrlUser *)pv)->vf7C((char *)pv + 0x120, 1);
                }
            }
            return;
        }
        return;
    }
    else
    {
        if ((flags & 4) == 0)
            return;
        if ((c & 0x10) == 0)
            return;
        if ((d & 1) == 0)
            return;
        a->vf04();
        b->vf04();
        CClientExoApp *app = g_clientExoApp;
        CCPlaceable *pl = (CCPlaceable *)app->GetPlaceableById(Physics::GetActorObjectId((NxActor *)a->f10));
        if (pl == 0)
            return;
        if (b->f10 == 0)
            return;
        void *pv = Physics::GetControllerUser((NxActor *)b->f10);
        if (pv == 0)
            return;
        unsigned int id = ((SmartData::Attribute<unsigned int> *)((char *)pv + 4))->Get();
        pl->RaisePlaceableCollisionEvent(id);
    }
}

CPhysicsTriggerReport g_triggerReportForVtable;

// FUNCTION: 0x007E9840
void VisualEffectParams::ReleaseTint()
{
    if (tint)
    {
        operator delete(tint);
        tint = 0;
    }
}
