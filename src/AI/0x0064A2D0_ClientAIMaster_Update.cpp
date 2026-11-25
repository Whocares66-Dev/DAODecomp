#include "CCObject.h"
#include "CClientExoApp.h"
#include "ClientAIMaster.h"
#include "Animation/AnimationManager.h"
#include <windows.h>
#include "CProjectileManager.h"
#include "ObjectTimer.h"
// Isolate ancillary declarations that conflict with the adopted headers.
#define vector WorldTimerVector
#define RootedFile WorldTimerRootedFile
#include "EC/WorldTimer.h"
#undef RootedFile
#undef vector
#include "CAIEvent.h"  // verified class header (tools/adopt.py)

#include "CVirtualMachine.h"

extern CVirtualMachine* g_VirtualMachine;



extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static VfxManager* Get();
    void Update(float dt, bool forceWhilePaused);
};



#include "Stub.h"


// FUNCTION: 0x0064A2D0
void ClientAIMaster::Update()
{
    int a4, a8, target, kind, t;
    void** payload;
    timer->Update();
    float dt = (float)(unsigned int)timer->unk8 * 0.001f;
    if (g_clientExoApp->worldClocksStopped) {
        UpdateObjectsPaused();
        return;
    }
    ECBase::ECList<unsigned int>::Cursor* cursor;
    int day;
    unsigned int ms;
    g_clientExoApp->worldTimer->WorldTime(&day, &ms);
    if (IsFrontEventDue(day, ms) == 1) do {
        CAIEvent* ev = (CAIEvent*)PopFrontEvent();
        if (ev) {
            a4 = ev->dueDay;
            a8 = ev->dueMilliseconds;
            t = ev->callerId;
            kind = ev->kind;
            target = ev->targetId;
            payload = (void**)ev->data;
            delete ev;
            CGameObject* obj = g_clientExoApp->GetGameObjectById(target);
            // CGameObject slot 6: the object as a CCObject (CCObject's is the folded return-this 0x0079AF30)
            if (obj && obj->vf18()) {
                CCObject* p = (CCObject*)obj->vf18();
                if (p) {
                    p->EventHandler(kind, t, payload, a4, a8);
                    continue;
                }
            } else if (target == -1 && kind == 1 && payload != 0) {
                g_VirtualMachine->RunScriptSituation((void**)payload, -1, 0);
                continue;
            }
            DiscardDelayedPayload(kind, payload);
        }
    } while (IsFrontEventDue(day, ms) == 1);
    walking = 1;
    cursor = &walkCursor;
    unsigned int first = *objectIds.GetFirst(cursor);
    unsigned int id;
    CCObject* obj = g_clientExoApp->GetObjectById(first);
    while (obj) {
        id = *objectIds.GetNext_0xC(cursor);
        obj->UpdateFade();
        obj->AIUpdate(dt);
        obj = (CCObject*)g_clientExoApp->GetObjectById(id);
    }
    walking = 0;
    FlushDeferredRemovals();
    VfxManager::Get()->Update(dt, false);
    Animation::AnimationManager::Get()->ClearEvents(true);
    if (g_clientExoApp->projectileManager != 0) {
        float d = g_clientExoApp->worldTimer->GetDeltaSeconds();
        if (d > 0.0f)
            g_clientExoApp->projectileManager->Update(d);
    }
}
