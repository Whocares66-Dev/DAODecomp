#include <windows.h>
#include "ObjectTimer.h"
// Isolate ancillary declarations that conflict with the adopted headers.
#define vector WorldTimerVector
#define RootedFile WorldTimerRootedFile
#include "EC/WorldTimer.h"
#undef RootedFile
#undef vector
#define CClientExoApp ProjectileClientExoApp
#define g_clientExoApp g_projectileClientExoApp
#include "CProjectileManager.h"  // verified class header (tools/adopt.py)
#undef g_clientExoApp
#undef CClientExoApp
#include "CAIEvent.h"  // verified class header (tools/adopt.py)

#define V(n) virtual void vf##n() {}

class CVirtualMachine {
public:
    int RunScriptSituation(void** savedScript, int a, int b);
};
extern CVirtualMachine* g_VirtualMachine;

class CCObject {
public:
    V(00) V(01) V(02) V(03) V(04) V(05)
    virtual int vf06() { return 0; }
    V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
    V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40) V(41)
    V(42) V(43) V(44) V(45) V(46) V(47) V(48) V(49)
    virtual void vf50(int a, int b, void* c, int d, int e) {}
    V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58) V(59) V(60) V(61) V(62)
    V(63) V(64) V(65) V(66) V(67) V(68) V(69) V(70) V(71) V(72) V(73) V(74)
    V(75) V(76) V(77) V(78) V(79) V(80) V(81) V(82) V(83) V(84) V(85) V(86)
    V(87)
    virtual void AIUpdate(float dt) {}
    void UpdateFade();
};

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
    char pad1[0x100 - 0xd8];
    bool worldClocksStopped;
    char pad2[3];
    CProjectileManager* projectileManager;
    CCObject* GetGameObjectById(int id);
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static VfxManager* Get();
    void Update(float dt, bool forceWhilePaused);
};

namespace Animation {
class AnimationManager {
public:
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07)
    V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15)
    virtual void ClearEvents(bool a) {}
    static AnimationManager* Get();
};
}

class Stub {
public:
    unsigned int* ListFrontOrDefault(int* cursor);
};

class ClientAIMaster {
public:
    ECBase::ECList<unsigned int> objectIds;
    int walkCursor[3];
    char pad1[0x58 - 0x1c];
    ObjectTimer* timer;
    unsigned char walking;
    void Update();
    void UpdateObjectsPaused();
    int IsFrontEventDue(int day, int time);
    void* PopFrontEvent();
    void FlushDeferredRemovals();
    void DiscardDelayedPayload(int kind, void* payload);
};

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
    std::pair<ProjectileContainers::_Tree_iterator_stub, unsigned char>* cursor;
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
            CCObject* obj = (CCObject*)g_clientExoApp->GetGameObjectById(target);
            if (obj && obj->vf06()) {
                CCObject* p = (CCObject*)obj->vf06();
                if (p) {
                    p->vf50(kind, t, payload, a4, a8);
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
    cursor = (std::pair<ProjectileContainers::_Tree_iterator_stub, unsigned char>*)walkCursor;
    unsigned int first = *objectIds.ListFrontOrDefault(cursor);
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
