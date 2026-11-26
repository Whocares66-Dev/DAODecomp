#include "ScriptCommand.h"
#include "ScriptVariableTable.h"
#include "CVirtualMachine.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "ScriptVariableKey.h" // verified class header (tools/adopt.py)
#include "Stub.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#pragma comment(linker, "/alternatename:?FUN_004C0D90@LocalWideString@@QAEXXZ=??0wstring@std@@QAE@XZ")
#include "ECBase/ECString.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "EC/WorldTimer.h" // verified class header (tools/adopt.py)
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "GdaTables.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CAppearance.h"
#include <CCPlaceable.h>
#include "OpenStoreMessage.h"
#include "Store.h"
#include "SetFullScreenGUIMessage.h" // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "CScriptLocation.h" // verified class header (tools/adopt.py)
#pragma comment(linker, "/alternatename:_FUN_004EAE30=?FromAngle@Vector3@@SAXPAMM@Z")
#include "CCSoundObject.h"
#include "CGameEffect.h"
#include "ItemPossessor.h" // verified class header (tools/adopt.py)
#include "Equipment.h"
#include "SoundManager.h"
#include "CCItem.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "CRules.h" // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "GameModeController.h"
#include "GameModeMovie.h"
#include "CCWayPoint.h"
#include "CCPlaceable.h"
#include "LocString.h"
#include "Math/Vector4f.h"
#include "ArrivalPoint.h" // verified class header (tools/adopt.py)
#include "PlotManager.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CGameObjectArray.h"
#include "GroupHostility.h"
#include "MusicController.h"

class CGameEffect;

class EngineStructure
{
public:
    virtual void vf0(int flags);
};

class LocalWideString
{
public:
    void FUN_004C0D90();
    __forceinline LocalWideString() { FUN_004C0D90(); }
    __forceinline ~LocalWideString() { value().~ECString(); }
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }

private:
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
};

extern CClientExoApp* g_clientExoApp;

class EngineObj
{
public:
    virtual void vf0(int flag);
    char pad0[0x20];
    int unk24;
};

class EngineStruct
{
public:
    virtual void Release(int flag);
    int pad[7];
    int unk20;
};

class Opaque
{
public:
    void FUN_00681750(int, int);
};

extern ECBase::ECString g_emptyString;

namespace ECResMan
{
bool IsValidResourceName(ECBase::ECString* name, bool strictSingleDot);
}

class CCCreature;

class GameObjectBase
{
public:
    virtual int slot0();
    virtual int slot1();
    virtual int slot2();
    virtual int slot3();
    virtual CCCreature* GetCreature();
};

class GameObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual CCCreature* GetCreature();
};

class CCCreatureStats;

class CRoom;

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

__forceinline void* GuiSystemOf(CClientExoApp* app)
{
    return app->guiSystem;
}

void* operator new(unsigned int size);

void operator delete(void* p);

extern "C" void __cdecl FUN_004EAE30(float* out, float angle);

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class ClientExoApp
{
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
};

extern bool g_flag59409;

class CCreature
{
public:
    char pad0[0xbe0];
    SmartData::Attribute<Equipment*, SmartData::NoMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        equipAttr;
};

struct AppearInfo {
    char pad[0x58];
    unsigned short appearance;
};

struct ActorX {
    char pad[0x7b0];
    AppearInfo* info;
};

struct ObjY {
    char pad[0x4f0];
    unsigned short v;
};

extern "C" void _ReadWriteBarrier(void);

namespace Items
{
unsigned int MaskToSlot(unsigned int mask);
}

class ScriptEffect
{
public:
    virtual void Release(int flags);
};

extern CRules* g_rules;

class ArrivalPoint;

using Math::Vector4f;

__declspec(align(16))

// From src/Scripting/0x00657800_ScriptCommand_SETLOCALEFFECT.cpp
// FUNCTION: 0x00657800
int ScriptCommand::SETLOCALEFFECT(int, int)
{
    ECBase::ECString name;
    int objId;
    EngineStructure* st;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&st) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            int base = obj->vf08();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->objectType == 3) {
            int base = obj->vf1C();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf18() == 0) {
                backend = 0;
            } else {
                int base = obj->vf18();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
        if (backend != 0) {
            unsigned int keyStorage[2];
            ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEffect(&key, (CGameEffect*)st, 0, true);
        }
    }
    if (st != 0) {
        st->vf0(1);
    }
    return 0;
}

// From src/Scripting/0x00657980_ScriptCommand_GETLOCALRESOURCE.cpp
// FUNCTION: 0x00657980
int ScriptCommand::GETLOCALRESOURCE(int, int)
{
    int id;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    ECBase::ECString name;
    ECBase::ECString result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable* sb;
    if (obj == 0) {
        sb = 0;
    } else if (obj->typeId == 4) {
        int base = obj->vf08();
        sb = (ScriptVariableTable*)(base + 0x260);
    } else if (obj->typeId == 3) {
        int base = obj->vf1C();
        sb = (ScriptVariableTable*)(base + 0x394);
    } else if (obj->vf18() == 0) {
        sb = 0;
    } else {
        int base = obj->vf18();
        sb = (ScriptVariableTable*)(base + 0x2e0);
    }
    if (sb) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        result = sb->ForScript_GetLocalResource(&key);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00657B40_ScriptCommand_SETLOCALRESOURCE.cpp
// FUNCTION: 0x00657B40
int ScriptCommand::SETLOCALRESOURCE(int, int)
{
    int id;
    LocalWideString name;
    LocalWideString res;
    unsigned int keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned int)];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name.value()) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&res.value()) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            int r = (int)obj->vf08();
            backend = (ScriptVariableTable*)(r + 0x260);
        } else if (obj->objectType == 3) {
            int r = (int)obj->vf1C();
            backend = (ScriptVariableTable*)(r + 0x394);
        } else {
            backend = 0;
            if (obj->vf18() != 0) {
                int r = (int)obj->vf18();
                backend = (ScriptVariableTable*)(r + 0x2e0);
            }
        }
        if (backend != 0) {
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name.value(), 1);
            backend->ForScript_SetLocalResource(&key, &res.value(), 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00657CC0_ScriptCommand_GETSTRINGLENGTH.cpp
// FUNCTION: 0x00657CC0
int ScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(s.size()) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00657D80_ScriptCommand_ISSTRINGEMPTY.cpp
// FUNCTION: 0x00657D80
int ScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CVirtualMachine* vm = g_pVirtualMachine;
    int empty = (s.size() == 0);
    if (vm->StackPushInteger(empty) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00657E40_ScriptCommand_SIGNALEVENT.cpp
// FUNCTION: 0x00657E40
int ScriptCommand::SIGNALEVENT(int, int argc)
{
    int id;
    CScriptEvent* st;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&st) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (g_clientExoApp->GetGameObjectById(id) != 0) {
        AIMaster* ai = g_clientExoApp->aiMaster;
        if (ai != 0) {
            if (flag == 0) {
                ai->AddEventDeltaTime(0, 0, this->selfId, id, 10, (int)st);
                return 0;
            }
            ai->DeliverNow(this->selfId, id, 10, st);
            return 0;
        }
    }
    if (st != 0)
        delete st;
    return 0;
}

// From src/Scripting/0x00657F30_ScriptCommand_DELAYEVENT.cpp
// FUNCTION: 0x00657F30
int ScriptCommand::DELAYEVENT(int, int argc)
{
    float seconds;
    int objId;
    CScriptEvent* obj;
    if (g_pVirtualMachine->StackPopFloat(&seconds) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&obj) == 0)
        return -639;
    ECBase::ECString name;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    CGameObject* id = g_clientExoApp->GetGameObjectById(objId);
    AIMaster* ai = 0;
    if (id != 0)
        ai = g_clientExoApp->aiMaster;
    if (id == 0 || ai == 0) {
        if (obj != 0) {
            delete obj;
            obj = 0;
        }
    } else {
        if (name.size() != 0 && obj != 0)
            obj->ownScript = name;
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(seconds);
        wt = g_clientExoApp->worldTimer;
        int ms = wt->SecondsToDayMilliseconds(seconds);
        ai->AddEventDeltaTime(days, ms, this->selfId, objId, 10, (int)obj);
        obj = 0;
    }
    return 0;
}

// From src/Scripting/0x006582A0_ScriptCommand_GETEVENTCREATOR.cpp
// FUNCTION: 0x006582A0
int ScriptCommand::GETEVENTCREATOR(int, int)
{
    EngineObj* obj = 0;
    int id = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&obj) == 0)
        return 0xfffffd81;
    if (obj != 0)
        id = obj->unk24;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return 0xfffffd82;
    if (obj != 0)
        obj->vf0(1);
    return 0;
}

// From src/Scripting/0x00658390_ScriptCommand_GETEVENTTYPE.cpp
// FUNCTION: 0x00658390
int ScriptCommand::GETEVENTTYPE(int, int)
{
    EngineStruct* s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&s) == 0)
        return -639;
    int v = 0;
    if (s != 0)
        v = s->unk20;
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    if (s != 0)
        s->Release(1);
    return 0;
}

// From src/Scripting/0x006586D0_ScriptCommand_HANDLEEVENT.cpp
// FUNCTION: 0x006586D0
int ScriptCommand::HANDLEEVENT(int, int)
{
    ECBase::ECString name;
    int zero = 0;
    CScriptEvent* ev;
    ev = (CScriptEvent*)zero;
    if (g_pVirtualMachine->StackPopEngineStructure(zero, (void**)&ev) == zero)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&name) == zero)
        return -639;
    ECBase::ECString script(name);
    int pos = script.find(L'.', zero);
    script = script.Left(pos);
    CGameObject* obj = g_clientExoApp->GetGameObjectById(selfId);

    if (obj != (CGameObject*)zero) {
        if (obj->vf18() != zero) {
            CCObject* o = (CCObject*)obj->vf18();
            if (script.size() == zero)
                script = o->eventScriptName;
            o->DeliverEventScript(ev, &script);
            ev = 0;
        } else if (obj->typeId == 4) {
            CCArea* a = (CCArea*)obj->vf08();
            if (script.size() == zero)
                script = a->eventScriptName;
            a->RunEventScript(ev, &script);
            ev = 0;
        } else if (obj->typeId == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            if (script.size() == zero)
                script = m->eventScriptName;
            m->RunEventScript(ev, &script, true);
            ev = 0;
        }
    }
    if (ev) {
        delete ev;
        ev = 0;
    }
    return 0;
}

// From src/Scripting/0x006588E0_ScriptCommand_HANDLEEVENT_STRING.cpp
// FUNCTION: 0x006588E0
int ScriptCommand::HANDLEEVENT_STRING(int, int)
{
    CGameObject* o = 0;
    ECBase::ECString s;
    CScriptEvent* ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)(int*)&ev) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    o = (CGameObject*)g_clientExoApp->GetGameObjectById(selfId);
    if (o != 0) {
        if (o->vf18() != 0) {
            CCObject* obj = (CCObject*)o->vf18();
            if (s.size() == 0)
                s = obj->eventScriptName;
            obj->DeliverEventScript(ev, &s);
            ev = 0;
        } else if (o->objectType == 4) {
            CCArea* area = (CCArea*)o->vf08();
            if (s.size() == 0)
                s = area->eventScriptName;
            area->RunEventScript(ev, &s);
            ev = 0;
        } else if (o->objectType == 3) {
            CCModule* module = (CCModule*)o->vf1C();
            if (s.size() == 0)
                s = module->eventScriptName;
            module->RunEventScript(ev, &s, true);
            ev = 0;
        } else {
            if (ev) {
                delete ev;
                ev = 0;
            }
        }
    } else {
        if (ev) {
            delete ev;
            ev = 0;
        }
    }
    return 0;
}

// From src/Scripting/0x00658CC0_ScriptCommand_ENABLEEVENT.cpp
// FUNCTION: 0x00658CC0
int ScriptCommand::ENABLEEVENT(int, int)
{
    int objId;
    int enable;
    int event;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&enable) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&event) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* r = (CCObject*)obj->vf18();
            r->SetEventEnabled(event, enable);
            return 0;
        }
        if (obj->typeId == 4) {
            Opaque* o = (Opaque*)obj->vf08();
            o->FUN_00681750(event, enable);
            return 0;
        }
        if (obj->typeId == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            m->SetEventEnabled(event, enable);
        }
    }
    return 0;
}

// From src/Scripting/0x00658DB0_ScriptCommand_REGISTEREVENTLISTENER.cpp
// FUNCTION: 0x00658DB0
int ScriptCommand::REGISTEREVENTLISTENER(int, int)
{
    int objId;
    int listener;
    int eventType;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&listener) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&eventType) == 0)
        return -639;
    if (eventType == 0x15)
        return 0;
    if (eventType >= 0x69)
        return 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj == 0)
        return 0;
    if (obj->vf18() != 0) {
        CCObject* o = reinterpret_cast<CCObject*>(obj->vf18());
        o->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 4) {
        CCArea* a = reinterpret_cast<CCArea*>(obj->vf08());
        a->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 3) {
        CCModule* m = reinterpret_cast<CCModule*>(obj->vf1C());
        m->RegisterEventListener(listener, eventType);
    }
    return 0;
}

// From src/Scripting/0x00658F20_ScriptCommand_UNREGISTEREVENTLISTENER.cpp
// FUNCTION: 0x00658F20
int ScriptCommand::UNREGISTEREVENTLISTENER(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(a);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* o = (CCObject*)obj->vf18();
            o->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 4) {
            CCArea* ar = (CCArea*)obj->vf08();
            ar->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            m->UnregisterEventListener((void*)b, c);
        }
    }
    return 0;
}

// From src/Scripting/0x00659090_ScriptCommand_GETEVENTRESOURCE.cpp
// FUNCTION: 0x00659090
int ScriptCommand::GETEVENTRESOURCE(int, int)
{
    CScriptEvent* ev;
    int idx;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&ev) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    s = *(ECBase::ECString*)ev->GetResource(idx);
    if (s.size() > 0) {
        if (!ECResMan::IsValidResourceName(&s, false))
            s = g_emptyString;
    }
    if (g_pVirtualMachine->StackPushResource(&s) == 0)
        return -638;
    if (ev != 0) {
        delete ev;
        ev = 0;
    }
    return 0;
}

// From src/Scripting/0x00659300_ScriptCommand_PLAYOVERLAYANIMATION.cpp
// FUNCTION: 0x00659300
int ScriptCommand::PLAYOVERLAYANIMATION(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int anim = 0;
    if (g_pVirtualMachine->StackPopInteger(&anim) == 0)
        return -639;
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        int state = GdaTables::GetAnimState(o->GetPlayingAnimation());
        if (state != 1)
            o->PlayOverlayAnimation(anim, flag != 0, 5.0f);
    }
    return 0;
}

// From src/Scripting/0x00659470_ScriptCommand_GETOBJECTTYPE.cpp
// FUNCTION: 0x00659470
int ScriptCommand::GETOBJECTTYPE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int t = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        unsigned char ty = obj->typeId;
        t = 1 << (ty - 1);
    }
    if (g_pVirtualMachine->StackPushInteger(t) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x006597E0_ScriptCommand_GETOBJECTBYTAG.cpp
// FUNCTION: 0x006597E0
int ScriptCommand::GETOBJECTBYTAG(int, int)
{
    int value = -1;
    ECBase::ECString tag;
    int id;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->ForScript_GetObjectByTag(&tag, id);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00659B70_ScriptCommand_SETPLOT.cpp
// FUNCTION: 0x00659B70
int ScriptCommand::SETPLOT(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        typedef void(__thiscall * Fn)(void*, bool);
        Fn fn = (Fn)((*(void***)p)[0x164 / 4]);
        fn(p, flag != 0);
    }
    return 0;
}

// From src/Scripting/0x00659BE0_ScriptCommand_ISIMMORTAL.cpp
// FUNCTION: 0x00659BE0
int ScriptCommand::ISIMMORTAL(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        typedef int(__thiscall * Fn)(void*);
        result = ((Fn)((int*)(*p))[0x5A])(p);
    }
    return (g_pVirtualMachine->StackPushInteger(result) != 0) ? 0 : -638;
}

// From src/Scripting/0x00659C50_ScriptCommand_SETIMMORTAL.cpp
// FUNCTION: 0x00659C50
int ScriptCommand::SETIMMORTAL(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p == 0)
        return 0;
    Stub::ReturnFalse();
    typedef void(__thiscall * VFn)(void*, int);
    VFn fn = (VFn)((*(void***)p)[0x16c / 4]);
    fn(p, flag);
    return 0;
}

// From src/Scripting/0x00659CC0_ScriptCommand_ISCONJURING.cpp
// FUNCTION: 0x00659CC0
int ScriptCommand::ISCONJURING(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int result = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        if (creature->ForScript_IsConjuring() == 7)
            result = 1;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x00659D30_ScriptCommand_SetAttackOrAimLoopDuration.cpp
// FUNCTION: 0x00659D30
int ScriptCommand::SetAttackOrAimLoopDuration(int a, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    float fv = 65505.0f;
    if (g_pVirtualMachine->StackPopFloat(&fv) == 0)
        return -639;
    int v = (int)(fv * 1000.0);
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        switch (a) {
        case 0x161:
            c->combatData->attackDuration = v;
            break;
        case 0x18a:
            c->combatData->aimLoopDuration = v;
            break;
        }
    }
    return 0;
}

// From src/Scripting/0x00659DE0_ScriptCommand_GETAILEVEL.cpp
// FUNCTION: 0x00659DE0
int ScriptCommand::GETAILEVEL(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value = -1;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
        value = obj->aiLevel;
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x00659F80_ScriptCommand_CLEARENEMYTHREAT.cpp
// FUNCTION: 0x00659F80
int ScriptCommand::CLEARENEMYTHREAT(int, int)
{
    int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return 0xfffffd81;
    int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return 0xfffffd81;
    CCCreature* c = g_clientExoApp->GetCreatureById(a);
    if (c != 0)
        c->combatData->threatTable.ForScript_ClearEnemyThreat(b);
    return 0;
}

// From src/Scripting/0x0065A140_ScriptCommand_GETTHREATVALUEBYOBJECTID.cpp
// FUNCTION: 0x0065A140
int ScriptCommand::GETTHREATVALUEBYOBJECTID(int, int)
{
    int a;
    int b;
    float f;
    a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    b = -1;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    f = 0.0f;
    CCCreature* creature = g_clientExoApp->GetCreatureById(a);
    if (creature != 0) {
        CCCombatData* combat = creature->combatData;
        f = combat->threatTable.ForScript_GetThreatValueByObjectID(b);
    }
    int ok = g_pVirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A1E0_ScriptCommand_GETHEALTH.cpp
// FUNCTION: 0x0065A1E0
int ScriptCommand::GETHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int health = -1;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        health = static_cast<CCObject*>(obj)->GetHealth();
    return g_pVirtualMachine->StackPushInteger(health) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A250_ScriptCommand_SETHEALTH.cpp
// FUNCTION: 0x0065A250
int ScriptCommand::SETHEALTH(int, int)
{
    int id;
    int health;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&health) == 0)
        return -639;
    void* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        int* vt = *(int**)obj;
        typedef void(__thiscall * SetFn)(void*, int, int);
        ((SetFn)vt[0x124 / 4])(obj, (short)health, 1);
    }
    return 0;
}

// From src/Scripting/0x0065A330_ScriptCommand_SETMAXHEALTH.cpp
// FUNCTION: 0x0065A330
int ScriptCommand::SETMAXHEALTH(int, int)
{
    struct {
        int obj;
        short value;
    } s;
    if (g_pVirtualMachine->StackPopObject(&s.obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&s.value) == 0)
        return -639;
    void* target = (void*)g_clientExoApp->GetObjectById(s.obj);
    if (target != 0) {
        void** vtbl = *(void***)target;
        typedef void(__thiscall * Fn)(void*, int);
        ((Fn)vtbl[75])(target, (int)s.value);
    }
    return 0;
}

// From src/Scripting/0x0065A3A0_ScriptCommand_ISDEAD.cpp
// FUNCTION: 0x0065A3A0
int ScriptCommand::ISDEAD(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int result = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        result = obj->ForScript_IsDead();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A470_ScriptCommand_SETCREATUREGENDER.cpp
// FUNCTION: 0x0065A470
int ScriptCommand::SETCREATUREGENDER(int, int)
{
    int id;
    int gender;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&gender) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    CCCreature* creature = obj->GetCreature();
    if (creature == 0)
        return 0;
    if (gender == creature->GetGender())
        return 0;
    CAppearance* app = new CAppearance();
    app->CopyFrom(creature->appearance);
    app->SetGender((unsigned char)gender);
    creature->SetAppearance(app, 0, 0, 0);
    creature->SetGender(gender);
    return 0;
}

// From src/Scripting/0x0065A590_ScriptCommand_GETCREATURERACIALTYPE.cpp
// FUNCTION: 0x0065A590
int ScriptCommand::GETCREATURERACIALTYPE(int, int)
{
    int racial = -1;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    GameObjectBase* go = (GameObjectBase*)g_clientExoApp->GetGameObjectById((int)obj);
    if (go != 0) {
        CCCreature* c = go->GetCreature();
        if (c != 0)
            racial = c->GetRacialType();
    }
    return g_pVirtualMachine->StackPushInteger(racial) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A600_ScriptCommand_SETCREATURERACIALTYPE.cpp
// FUNCTION: 0x0065A600
int ScriptCommand::SETCREATURERACIALTYPE(int, int)
{
    int obj;
    int race;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&race) == 0)
        return -639;
    GameObject* o = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (o != 0) {
        CCCreature* c = o->GetCreature();
        if (c != 0) {
            if (race != c->GetRacialType()) {
                c->SetRacialType(race);
                c->SetAppearance(c->appearance, 0, 0, 0);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0065A690_ScriptCommand_ISABILITYAVAILABLE.cpp
// FUNCTION: 0x0065A690
int ScriptCommand::ISABILITYAVAILABLE(int, int)
{
    int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    int ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    CCCreatureStats* stats = 0;
    if (creature != 0)
        stats = creature->GetStats();
    if (stats != 0) {
        bool available = stats->IsAbilityAvailable(ability);
        g_pVirtualMachine->StackPushInteger(available);
    } else {
        if (g_pVirtualMachine->StackPushInteger(0) == 0)
            return -638;
    }
    return 0;
}

// From src/Scripting/0x0065A740_ScriptCommand_SETTRAPDETECTED.cpp
// FUNCTION: 0x0065A740
int ScriptCommand::SETTRAPDETECTED(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetTrapDetected(value, false);
    return 0;
}

// From src/Scripting/0x0065A7B0_ScriptCommand_TRIGGERPERCEPTION.cpp
// FUNCTION: 0x0065A7B0
int ScriptCommand::TRIGGERPERCEPTION(int, int)
{
    int id1;
    bool active;
    int id2;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id1);
    int result = 0;
    if (creature != 0) {
        active = creature->IsActivePartyMember();
        CCArea* area = creature->Area();
        if (area != 0) {
            CRoom* room = (CRoom*)(area->GetRoomById(creature->roomId));
            if (room != 0)
                result = creature->TriggerPerception(id2, active, area, room, creature->position);
        }
    }
    result = g_pVirtualMachine->StackPushInteger(result);
    return result != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A870_ScriptCommand_CLEARPERCEPTIONLIST.cpp
// FUNCTION: 0x0065A870
int ScriptCommand::CLEARPERCEPTIONLIST(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int*)&obj) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        creature->ForScript_ClearPerceptionList();
    return 0;
}

// From src/Scripting/0x0065A8B0_ScriptCommand_OPENSTORE.cpp
// FUNCTION: 0x0065A8B0
int ScriptCommand::OPENSTORE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        char* store = (char*)obj->vf50();
        if (store != 0) {
            OpenStoreMessage msg;
            Messages::Send(&msg, store + 0x18);
        }
    }
    return 0;
}

// From src/Scripting/0x0065ABC0_ScriptCommand_STORESETMARKDOWN.cpp
// FUNCTION: 0x0065ABC0
int ScriptCommand::STORESETMARKDOWN(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj == 0)
        return 0;
    Store* o = obj->vf50();
    if (o == 0)
        return 0;
    o->markDown.Set(value);
    return 0;
}

// From src/Scripting/0x0065AC40_ScriptCommand_OPENITEMUPGRADEGUI.cpp
// FUNCTION: 0x0065AC40
int ScriptCommand::OPENITEMUPGRADEGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ItemUpgrade"), GuiSystemOf(g_clientExoApp));
    return 0;
}

// From src/Scripting/0x0065ACE0_ScriptCommand_LOCATION.cpp
// FUNCTION: 0x0065ACE0
int ScriptCommand::LOCATION(int, int)
{
    int objId;
    Vec4 pos;
    float angle;
    Vec4 dir;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    CScriptLocation* p = new CScriptLocation;
    p->area = objId;
    *(__m128*)&p->position = *(__m128*)&pos;
    FUN_004EAE30(&dir.x, angle);
    dir.y = dir.y * -1.0;
    *(__m128*)&p->orientation = *(__m128*)&dir;
    if (g_pVirtualMachine->StackPushEngineStructure(1, p) == 0)
        return -638;
    ((Stub*)p)->NoOp();
    operator delete(p);
    return 0;
}

// From src/Scripting/0x0065B4D0_ScriptCommand_GETPOSITIONFROMLOCATION.cpp
// FUNCTION: 0x0065B4D0
int ScriptCommand::GETPOSITIONFROMLOCATION(int, int)
{
    float* src = 0;
    Vec4 out;
    Vec4 tmp;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)(int*)&src) == 0)
        return -639;
    tmp.x = src[0];
    tmp.y = src[1];
    tmp.z = src[2];
    *(__m128*)&out = *(__m128*)&tmp;
    if (g_pVirtualMachine->StackPushVector((float*)&out) == 0)
        return -638;
    if (src != 0) {
        Stub* s = (Stub*)src;
        s->NoOp();
        ::operator delete(s);
    }
    return 0;
}

// From src/Scripting/0x0065B580_ScriptCommand_SETLOCATIONPOSITION.cpp
// FUNCTION: 0x0065B580
int ScriptCommand::SETLOCATIONPOSITION(int, int)
{
    Vec4 v;
    float* p = 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)(int*)&p) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector((float*)&v) == 0)
        return -639;
    *(__m128*)p = *(__m128*)&v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, (void*)(int)p) == 0)
        return -638;
    if (p != 0) {
        float* q = p;
        ((Stub*)p)->NoOp();
        ::operator delete(q);
    }
    return 0;
}

// From src/Scripting/0x0065B920_ScriptCommand_GETGROUPHOSTILITY.cpp
// FUNCTION: 0x0065B920
int ScriptCommand::GETGROUPHOSTILITY(int, int)
{
    int value = 0;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_GetGroupHostility(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0065B9A0_ScriptCommand_SETGROUPHOSTILITY.cpp
// FUNCTION: 0x0065B9A0
int ScriptCommand::SETGROUPHOSTILITY(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    GroupHostility* hostility = g_clientExoApp->groupHostility;
    if (hostility != 0)
        hostility->ForScript_SetGroupHostility(a, b, c);
    return 0;
}

// From src/Scripting/0x0065BA20_ScriptCommand_ISHOSTILE.cpp
// FUNCTION: 0x0065BA20
int ScriptCommand::ISHOSTILE(int, int)
{
    int a;
    int b;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_IsObjectHostile(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0065BB00_ScriptCommand_SETGROUPID.cpp
// FUNCTION: 0x0065BB00
int ScriptCommand::SETGROUPID(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    void* p = (void*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        void** vt = *(void***)p;
        ((void(__thiscall*)(void*, int))vt[0x170 / 4])(p, id);
    }
    return 0;
}

// From src/Scripting/0x0065BD90_ScriptCommand_SOUNDOBJECTSTOP.cpp
// FUNCTION: 0x0065BD90
int ScriptCommand::SOUNDOBJECTSTOP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* o = (CGameObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        CCSoundObject* s
            = reinterpret_cast<CCSoundObject*(__thiscall*)(CGameObject*)>((*reinterpret_cast<void***>(o))[16])(o);
        if (s != 0) {
            s->Stop();
        }
    }
    return 0;
}

// From src/Scripting/0x0065BDE0_ScriptCommand_CLEARALLCOMMANDS.cpp
// FUNCTION: 0x0065BDE0
int ScriptCommand::CLEARALLCOMMANDS(int, int)
{
    int result = 0;
    int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        obj->ForScript_ClearAllCommands(flag == 1, false);
        result = 1;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065BE80_ScriptCommand_GETPREVIOUSCOMMAND.cpp
// FUNCTION: 0x0065BE80
int ScriptCommand::GETPREVIOUSCOMMAND(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int prev = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        prev = (int)obj->GetPreviousCommand();
    int r = g_pVirtualMachine->StackPushEngineStructure(2, (void*)prev);
    return r != 0 ? 0 : -638;
}

// From src/Scripting/0x0065BEF0_ScriptCommand_GETCURRENTCOMMAND.cpp
// FUNCTION: 0x0065BEF0
int ScriptCommand::GETCURRENTCOMMAND(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCObject* o = (CCObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        esi = (int)o->GetCurrentCommand();
    return g_pVirtualMachine->StackPushEngineStructure(2, (void*)esi) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065BF50_ScriptCommand_CLEARCURRENTCOMMAND.cpp
// FUNCTION: 0x0065BF50
int ScriptCommand::CLEARCURRENTCOMMAND(int, int)
{
    int id;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        obj->ClearCurrentCommand(-2, 0, 1, 0);
    return 0;
}

// From src/Scripting/0x0065BFA0_ScriptCommand_GETCOMMANDBYINDEX.cpp
// FUNCTION: 0x0065BFA0
int ScriptCommand::GETCOMMANDBYINDEX(int, int)
{
    int objId;
    int b = 0;
    int idx = 0;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(objId);
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (obj != 0)
        b = obj->GetCommandByIndex((unsigned short)idx);
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)b) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065C040_ScriptCommand_REMOVECOMMANDBYINDEX.cpp
// FUNCTION: 0x0065C040
int ScriptCommand::REMOVECOMMANDBYINDEX(int, int)
{
    int index;
    int objectId;
    index = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -638;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
        obj->ForScript_RemoveCommandByIndex((unsigned short)index);
    return 0;
}

// From src/Scripting/0x0065C110_ScriptCommand_INTERACTWITHOBJECT.cpp
// FUNCTION: 0x0065C110
int ScriptCommand::INTERACTWITHOBJECT(int, int)
{
    int a;
    int b;
    int i1;
    int i2;
    int i3;
    int i4;
    int i5;
    CCCreature* c;

    a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return 0xfffffd81;
    b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return 0xfffffd81;
    i1 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return 0xfffffd81;
    i2 = 1;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return 0xfffffd81;
    i3 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i3) == 0)
        return 0xfffffd81;
    i4 = 1;
    if (g_pVirtualMachine->StackPopInteger(&i4) == 0)
        return 0xfffffd81;
    i5 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i5) == 0)
        return 0xfffffd81;
    c = g_clientExoApp->GetCreatureById(a);
    if (c != 0) {
        c->ForScript_InteractWithObject(b, 1, i1, i2, i3, i4 != 0, i5 != 0);
        c = g_clientExoApp->GetCreatureById(b);
        if (c != 0)
            c->ForScript_InteractWithObject(a, 0, i1, i2, i3, i4 != 0, i5 != 0);
    }
    return 0;
}

// From src/Scripting/0x0065C270_ScriptCommand_GetEffectProperty.cpp
// FUNCTION: 0x0065C270
int ScriptCommand::GetEffectProperty(int prop, int)
{
    CGameEffect* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&obj) == 0)
        return 0xfffffd81;
    int result = -1;
    if (obj != 0) {
        switch (prop) {
        case 0x25c:
            result = obj->effectType;
            break;
        case 0x260:
            result = obj->durationType;
            break;
        case 0x266:
            result = obj->id;
            break;
        case 0x26c:
            result = obj->abilityId;
            break;
        case 0x25d:
            result = ((Stub*)obj)->GetDword_0x3C();
            break;
        case 0x25f:
            result = obj->GetAnimation();
            break;
        case 0x264:
            result = obj->creatorId;
            break;
        }
    }
    if (prop != 0x264) {
        if (g_pVirtualMachine->StackPushInteger(result) == 0)
            return 0xfffffd82;
    } else {
        if (g_pVirtualMachine->StackPushObject(result) == 0)
            return 0xfffffd82;
    }
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x0065C360_ScriptCommand_SetEffectProperty.cpp
// FUNCTION: 0x0065C360
int ScriptCommand::SetEffectProperty(int prop, int)
{
    CGameEffect* eff;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&eff) == 0)
        return -639;
    if (prop != 0x265) {
        if (g_pVirtualMachine->StackPopInteger(&value) == 0)
            return -638;
    } else {
        int obj;
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -638;
        value = obj;
    }
    if (eff != 0) {
        switch (prop) {
        case 0x261:
            eff->flags = value;
            break;
        case 0x263:
            eff->animation = value;
            break;
        case 0x26d:
            eff->abilityId = value;
            break;
        case 0x265:
            eff->SetCreator(value);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, eff) == 0)
        return -638;
    if (eff != 0)
        delete eff;
    return 0;
}

// From src/Scripting/0x0065C460_ScriptCommand_EFFECT.cpp
// FUNCTION: 0x0065C460
int ScriptCommand::EFFECT(int, int)
{
    int type = 0;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    CGameEffect* effect = new CGameEffect(type);
    int obj;
    CGameObjectArray* arr = g_clientExoApp->objectArray;
    bool ok = arr->GetGameObject(selfId, &obj);
    if (ok == g_flag59409 && obj != 0)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (g_pVirtualMachine->StackPushEngineStructure(3, effect) == 0)
        return -638;
    if (effect != 0)
        delete effect;
    return 0;
}

// From src/Scripting/0x0065CBA0_ScriptCommand_GETITEMPOSSESSEDBY.cpp
// FUNCTION: 0x0065CBA0
int ScriptCommand::GETITEMPOSSESSEDBY(int, int)
{
    int id = -1;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int result = -1;
    if (selfValid == 1) {
        ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(id);
        if (p != 0) {
            void* r = p->FindItemByTag(&s);
            if (r != 0) {
                SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                    SmartData::ObserverNotification>* a = (SmartData::Attribute<void*, SmartData::NoMemberLookup,
                    SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)r + 4);
                result = (int)a->Get();
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065CCC0_ScriptCommand_SWITCHWEAPONSET.cpp
// FUNCTION: 0x0065CCC0
int ScriptCommand::SWITCHWEAPONSET(int, int)
{
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SwitchWeaponSet(idx);
    return 0;
}

// From src/Scripting/0x0065CD20_ScriptCommand_GETACTIVEWEAPONSET.cpp
// FUNCTION: 0x0065CD20
int ScriptCommand::GETACTIVEWEAPONSET(int, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCreature* c = (CCreature*)(g_clientExoApp->GetCreatureById(id));
    if (c != 0) {
        if (c->equipAttr.Get() != 0) {
            Equipment* e = c->equipAttr.Get();
            value = e->GetActiveWeaponSet();
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x0065CEB0_ScriptCommand_PLAYSOUND.cpp
// FUNCTION: 0x0065CEB0
int ScriptCommand::PLAYSOUND(int, int)
{
    ECBase::ECString name;
    int id;
    Vec4 pos;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    int* obj = (int*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        pos.x = *(float*)((char*)obj + 0x120);
        pos.y = *(float*)((char*)obj + 0x124);
        pos.z = *(float*)((char*)obj + 0x128);
        ((SoundManager*)SoundManager::Get())->PlayOneShot(&name, &pos, false, 0);
    }
    return 0;
}

// From src/Scripting/0x0065CFD0_ScriptCommand_PlayOrStopMusic.cpp
// FUNCTION: 0x0065CFD0
int ScriptCommand::PlayOrStopMusic(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    SoundManager::Get();
    return 0;
}

// From src/Scripting/0x0065D070_ScriptCommand_MUSIC_SETINTENSITY.cpp
// FUNCTION: 0x0065D070
int ScriptCommand::MUSIC_SETINTENSITY(int, int)
{
    int state;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    void* sm = SoundManager::Get();
    MusicController* mc = *(MusicController**)((char*)sm + 0x120);
    if (mc != 0)
        mc->SetIntensity((float)state, 0.0f);
    return 0;
}

// From src/Scripting/0x0065D0C0_ScriptCommand_ACTIVATE_SOUND_BY_TAG.cpp
// FUNCTION: 0x0065D0C0
int ScriptCommand::ACTIVATE_SOUND_BY_TAG(int, int)
{
    ECBase::ECString tag;
    int flag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* obj = g_clientExoApp->GetControlledCreature();
    if (obj != 0) {
        CCArea* area = obj->GetArea();
        if (area != 0)
            area->ActivateSoundByTag(tag, flag != 0);
    }
    return 0;
}

// From src/Scripting/0x0065D1B0_ScriptCommand_SET_MUSIC_VOLUME_STATE_BY_TAG.cpp
// FUNCTION: 0x0065D1B0
int ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG(int, int)
{
    int state;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetControlledCreature();
    if (c != 0) {
        CCArea* area = c->GetArea();
        if (area != 0)
            area->SetMusicVolumeStateByTag(tag, state);
    }
    return 0;
}

// From src/Scripting/0x0065D300_ScriptCommand_EFFECTVISUALEFFECT.cpp
// FUNCTION: 0x0065D300
int ScriptCommand::EFFECTVISUALEFFECT(int, int)
{
    unsigned char durBytes[4];
    int value;
    float f;
    int abilityId;
    int creator;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)durBytes) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return -639;
    CGameEffect* e = new CGameEffect(4);
    if (e != 0) {
        e->durationType = durBytes[0];
        e->SetInteger(0, value);
        unsigned int dur;
        dur = (unsigned int)(f * 1000.0);
        e->duration = (int)dur;
        CGameEffect::SetCreatorFromObjectId(e, creator);
        e->abilityId = abilityId;
        CCObject* obj = g_clientExoApp->GetObjectById(objId);
        if (obj != 0) {
            obj->AddEffect(e);
            return 0;
        }
        delete e;
    }
    return 0;
}

// From src/Scripting/0x0065D5D0_ScriptCommand_GETCREATUREGORELEVEL.cpp
// FUNCTION: 0x0065D5D0
int ScriptCommand::GETCREATUREGORELEVEL(int, int)
{
    int id;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    gore = 0.0f;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->appearance != 0)
        gore = c->appearance->ForScript_GetCreatureGoreLevel();
    return g_pVirtualMachine->StackPushFloat(gore) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065D650_ScriptCommand_SETCREATUREGORELEVEL.cpp
// FUNCTION: 0x0065D650
int ScriptCommand::SETCREATUREGORELEVEL(int, int)
{
    int obj;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&gore) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0 && c->appearance != 0) {
        c->appearance->SetGore(gore);
        c->ApplyGoreLevel(c->appearance);
    }
    return 0;
}

// From src/Scripting/0x0065D6D0_ScriptCommand_GETAPPEARANCETYPE.cpp
// FUNCTION: 0x0065D6D0
int ScriptCommand::GETAPPEARANCETYPE(int, int)
{
    int obj;
    unsigned int value = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0) {
        unsigned int t = p->objectType;
        if (t != 6) {
            if (t == 0xa) {
                ObjY* y = (ObjY*)p->AsPlaceable();
                if (y != 0)
                    value = y->v;
            }
        } else {
            ActorX* a = (ActorX*)p->GetCreature();
            if (a != 0 && a->info != 0)
                value = a->info->appearance;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065D770_ScriptCommand_GETITEMHERALDRY.cpp
// FUNCTION: 0x0065D770
int ScriptCommand::GETITEMHERALDRY(int, int)
{
    int id;
    int ok = g_pVirtualMachine->StackPopObject(&id);
    if (ok == 0)
        return -639;
    unsigned int value = 0;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = *(unsigned char*)((char*)item + 0x46c);
    ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : -638;
}

// From src/Scripting/0x0065D7D0_ScriptCommand_SETITEMHERALDRY.cpp
// FUNCTION: 0x0065D7D0
int ScriptCommand::SETITEMHERALDRY(int, int)
{
    int value;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    item->heraldry = (unsigned char)value;
    unsigned int cid = item->ownerId;
    CClientExoApp* app = g_clientExoApp;
    _ReadWriteBarrier();
    CCCreature* creature = app->GetCreatureById(cid);
    if (creature == 0 || creature->appearance == 0)
        return 0;
    unsigned int slot = CAppearance::SlotOfInventorySlot(Items::MaskToSlot(item->GetEquippableSlots()));
    creature->appearance->SetSlotHeraldry((unsigned char)slot, value);
    creature->SetAppearance(creature->appearance, 0, 1, 0);
    return 0;
}

// From src/Scripting/0x0065D8A0_ScriptCommand_LOADITEMSFROMTEMPLATE.cpp
// FUNCTION: 0x0065D8A0
int ScriptCommand::LOADITEMSFROMTEMPLATE(int, int)
{
    int flag;
    int obj;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_LoadItemsFromTemplate(&s, flag != 0);
    return 0;
}

// From src/Scripting/0x0065D9A0_ScriptCommand_BEGINCONVERSATION.cpp
// FUNCTION: 0x0065D9A0
int ScriptCommand::BEGINCONVERSATION(int, int argc)
{
    void* objs[2];
    objs[1] = (void*)-1;
    objs[0] = (void*)-1;
    int value = 0;
    ECBase::ECString resource;
    if (argc > 0) {
        if (g_pVirtualMachine->StackPopObject((int*)&objs[0]) == 0)
            return -639;
        if (g_pVirtualMachine->StackPopObject((int*)&objs[1]) == 0)
            return -639;
        if (g_pVirtualMachine->StackPopResource(&resource) == 0)
            return -639;
    }
    ECBase::ECString name(resource);
    name = name.Left(name.find(0x2e, 0));
    if (objs[0] == objs[1])
        objs[0] = (void*)g_clientExoApp->GetControlledCreatureId();
    CCObject* obj = g_clientExoApp->GetObjectById((unsigned)objs[1]);
    if (obj != 0) {
        if ((unsigned char)obj->IsActive()) {
            if (obj->ForScript_IsDead() == 0)
                value = obj->BeginConversation((int)objs[0], &name);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065DBD0_ScriptCommand_GETCONVERSATIONENTRYPARAMETER.cpp
// FUNCTION: 0x0065DBD0
int ScriptCommand::GETCONVERSATIONENTRYPARAMETER(int, int)
{
    int v = g_clientExoApp->conversationParameter;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0065DC00_ScriptCommand_DIALOGISAMBIENT.cpp
// FUNCTION: 0x0065DC00
int ScriptCommand::DIALOGISAMBIENT(int, int)
{
    unsigned char b = g_clientExoApp->conversationAmbient;
    int r = g_pVirtualMachine->StackPushInteger(b != 0);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0065DD60_ScriptCommand_SETCOMBATSTATE.cpp
// FUNCTION: 0x0065DD60
int ScriptCommand::SETCOMBATSTATE(int, int)
{
    int state = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state);
    return 0;
}

// From src/Scripting/0x0065E180_ScriptCommand_RETRIEVEATTACKIMPACTDAMAGEEFFECT.cpp
// FUNCTION: 0x0065E180
int ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int)
{
    int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    ScriptEffect* b = 0;
    CCCreature* c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0) {
        CCCombatData* cd = c->combatData;
        b = (ScriptEffect*)cd->ForScript_GetAttackImpactDamageEffect((void*)id);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, (void*)(int)b) == 0)
        return -638;
    if (b != 0)
        b->Release(1);
    return 0;
}

// From src/Scripting/0x0065E230_ScriptCommand_GETITEMATTACKRATING.cpp
// FUNCTION: 0x0065E230
int ScriptCommand::GETITEMATTACKRATING(int, int)
{
    int id = 0xffffffff;
    float value = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        g_rules->GetFloat(6, *(unsigned short*)((char*)item + 0x464), 0xa2ce7725, &value);
    int r = g_pVirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : -638;
}

// From src/Scripting/0x0065E2C0_ScriptCommand_GETBASEITEMTYPE.cpp
// FUNCTION: 0x0065E2C0
int ScriptCommand::GETBASEITEMTYPE(int, int)
{
    int id = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        result = *(unsigned short*)((char*)item + 0x464);
    int ok = g_pVirtualMachine->StackPushInteger(result);
    return ok ? 0 : -638;
}

// From src/Scripting/0x0065E330_ScriptCommand_SETITEMABILITYID.cpp
// FUNCTION: 0x0065E330
int ScriptCommand::SETITEMABILITYID(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->SetAbilityId(value);
    return 0;
}

// From src/Scripting/0x0065E3A0_ScriptCommand_SPAWNBODYBAG.cpp
// FUNCTION: 0x0065E3A0
int ScriptCommand::SPAWNBODYBAG(int, int argc)
{
    int obj = -1;
    int v = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SpawnBodyBag(v != 0);
    return 0;
}

// From src/Scripting/0x0065E420_ScriptCommand_ENABLEWEAPONTRAIL.cpp
// FUNCTION: 0x0065E420
int ScriptCommand::ENABLEWEAPONTRAIL(int, int)
{
    int obj = 0xffffffff;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_EnableWeaponTrail(flag != 0);
    return 0;
}

// From src/Scripting/0x0065E490_ScriptCommand_GETGAMEMODE.cpp
// FUNCTION: 0x0065E490
int ScriptCommand::GETGAMEMODE(int, int)
{
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 6)
        mode = g_clientExoApp->gameModeController->previousMode;
    int r = g_pVirtualMachine->StackPushInteger(mode);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0065E4E0_ScriptCommand_SETGAMEMODE.cpp
// FUNCTION: 0x0065E4E0
int ScriptCommand::SETGAMEMODE(int, int)
{
    int mode;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    g_clientExoApp->gameModeController->SetGameMode(mode, 0, 0);
    return 0;
}

// From src/Scripting/0x0065E560_ScriptCommand_ADDTOPARTY.cpp
// FUNCTION: 0x0065E560
int ScriptCommand::ADDTOPARTY(int, int)
{
    int id;
    int other;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&other) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        CCParty* party = p->party;
        if (party != 0)
            party->SetFollowerState(id, 1);
    }
    return 0;
}

// From src/Scripting/0x0065E5C0_ScriptCommand_REMOVEFROMPARTY.cpp
// FUNCTION: 0x0065E5C0
int ScriptCommand::REMOVEFROMPARTY(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        CCParty* party = p->party;
        if (party != 0)
            party->SetFollowerState(obj, 0);
    }
    return 0;
}

// From src/Scripting/0x0065E610_ScriptCommand_GETPARTYSIZE.cpp
// FUNCTION: 0x0065E610
int ScriptCommand::GETPARTYSIZE(int, int)
{
    int count = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        count = p->party->GetActiveCount();
    int r = g_pVirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x0065E670_ScriptCommand_GETFOLLOWERSTATE.cpp
// FUNCTION: 0x0065E670
int ScriptCommand::GETFOLLOWERSTATE(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0)
        result = pl->party->ForScript_GetFollowerState(obj);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065E9E0_ScriptCommand_GETFOLLOWERSUBSTATE.cpp
// FUNCTION: 0x0065E9E0
int ScriptCommand::GETFOLLOWERSUBSTATE(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        result = p->party->ForScript_GetFollowerSubState(obj);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065EA50_ScriptCommand_SETFOLLOWERSUBSTATE.cpp
// FUNCTION: 0x0065EA50
int ScriptCommand::SETFOLLOWERSUBSTATE(int, int)
{
    int obj = -1;
    int n = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        CCParty* s = p->party;
        if (s != 0)
            s->ForScript_SetFollowerSubState(obj, n);
    }
    return 0;
}

// From src/Scripting/0x0065EAD0_ScriptCommand_ISFOLLOWERLOCKED.cpp
// FUNCTION: 0x0065EAD0
int ScriptCommand::ISFOLLOWERLOCKED(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0) {
        result = p->party->ForScript_IsFollowerLocked(obj);
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}

// From src/Scripting/0x0065EB40_ScriptCommand_SETFOLLOWERLOCKED.cpp
// FUNCTION: 0x0065EB40
int ScriptCommand::SETFOLLOWERLOCKED(int, int)
{
    int obj;
    int n;
    obj = -1;
    n = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0) {
        CCParty* party = pl->party;
        if (party != 0)
            party->ForScript_SetFollowerLocked(obj, n != 0);
    }
    return 0;
}

// From src/Scripting/0x0065EBC0_ScriptCommand_GETFOLLOWPARTYLEADER.cpp
// FUNCTION: 0x0065EBC0
int ScriptCommand::GETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0 && player->party != 0) {
        result = player->party->ForScript_GetFollowPartyLeader(obj) & 0xff;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065EC30_ScriptCommand_SETFOLLOWPARTYLEADER.cpp
// FUNCTION: 0x0065EC30
int ScriptCommand::SETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        CCParty* b = p->party;
        if (b != 0)
            b->ForScript_SetFollowPartyLeader(obj, flag != 0);
    }
    return 0;
}

// From src/Scripting/0x0065ECB0_ScriptCommand_PLAYMOVIE.cpp
// FUNCTION: 0x0065ECB0
int ScriptCommand::PLAYMOVIE(int, int)
{
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    GameModeController* ctl = g_clientExoApp->gameModeController;
    GameModeMovie* movie = static_cast<GameModeMovie*>(ctl->modes[10]);
    movie->PlayMovie(&ECBase::ECString(name));
    return 0;
}

// From src/Scripting/0x0065ED90_ScriptCommand_SETMAPPINSTATE.cpp
// FUNCTION: 0x0065ED90
int ScriptCommand::SETMAPPINSTATE(int, int)
{
    int obj;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCWayPoint* wp = (CCWayPoint*)g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        wp->ForScript_SetMapPinState(flag != 0);
    return 0;
}

// From src/Scripting/0x0065EE60_ScriptCommand_SETPLACEABLESTATE.cpp
// FUNCTION: 0x0065EE60
int ScriptCommand::SETPLACEABLESTATE(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(value, 0);
    return 0;
}

// From src/Scripting/0x0065EEC0_ScriptCommand_SETPLACEABLEACTIONRESULT.cpp
// FUNCTION: 0x0065EEC0
int ScriptCommand::SETPLACEABLEACTIONRESULT(int, int)
{
    int obj;
    int args[3];
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableActionResult(args[2], args[1] != 0, args[0] != 0);
    return 0;
}

// From src/Scripting/0x0065EF60_ScriptCommand_GETPLACEABLEACTION.cpp
// FUNCTION: 0x0065EF60
int ScriptCommand::GETPLACEABLEACTION(int, int)
{
    int obj;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->action;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065F0E0_ScriptCommand_GETPLACEABLEKEYTAG.cpp
// FUNCTION: 0x0065F0E0
int ScriptCommand::GETPLACEABLEKEYTAG(int, int)
{
    ECBase::ECString s;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        s = p->keyName;
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065F2E0_ScriptCommand_GETPLACEABLEPOPUPTEXT.cpp
// FUNCTION: 0x0065F2E0
int ScriptCommand::GETPLACEABLEPOPUPTEXT(int, int)
{
    ECBase::ECString text;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0)
        text = *(const ECBase::ECString*)placeable->locPopupText.GetText();
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065F3D0_ScriptCommand_GETCREATUREBODYBAG.cpp
// FUNCTION: 0x0065F3D0
int ScriptCommand::GETCREATUREBODYBAG(int, int)
{
    int objectId;
    int body = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    void* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
        body = *(int*)((char*)creature + 0x790);
    if (g_pVirtualMachine->StackPushObject(body) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065F490_ScriptCommand_SETCLASSRANK.cpp
// FUNCTION: 0x0065F490
int ScriptCommand::SETCLASSRANK(int, int)
{
    int obj;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -638;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -638;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -638;
    CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetClassRank(b, a);
    return 0;
}

// From src/Scripting/0x0065F510_ScriptCommand_GETCLASSRANK.cpp
// FUNCTION: 0x0065F510
int ScriptCommand::GETCLASSRANK(int, int)
{
    int obj;
    int rank;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -638;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return -638;
    int result = 0;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        result = c->ForScript_GetClassRank(rank);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -639;
}

// From src/Scripting/0x0065F5F0_ScriptCommand_DOAREATRANSITION.cpp
// FUNCTION: 0x0065F5F0
int ScriptCommand::DOAREATRANSITION(int, int)
{
    ECBase::ECString s1;
    ECBase::ECString s2;
    int r = 0;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return -639;
    ArrivalPoint ap;

    ap.areaTag = s1;
    ap.waypointTag = s2;
    ap.flags7C = selfId;
    if (g_clientExoApp->GetModule() != 0)
        r = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&ap);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065F7C0_ScriptCommand_LINKAREAMINIMAPS.cpp
// FUNCTION: 0x0065F7C0
int ScriptCommand::LINKAREAMINIMAPS(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    bool r = g_clientExoApp->GetModule()->ForScript_LinkAreaMiniMaps(a, b);
    int v = r;
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0065F8F0_ScriptCommand_SETSHAREDCHARAREANAME.cpp
// FUNCTION: 0x0065F8F0
int ScriptCommand::SETSHAREDCHARAREANAME(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_clientExoApp->GetModule() != 0) {
        g_clientExoApp->GetModule()->SetSharedCharAreaName(a);
        g_clientExoApp->GetModule()->SetSharedChar2DAName(b);
    }
    return 0;
}

// From src/Scripting/0x0065FB90_ScriptCommand_SetPartyPlotFlag.cpp
// FUNCTION: 0x0065FB90
int ScriptCommand::SetPartyPlotFlag(int argc, int argc2)
{
    int flag = 0;
    int value = 0;
    int callScript = 0;
    ECBase::ECString name;
    int guid;
    if (g_pVirtualMachine->StackPopObject(&guid) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (argc == 0x295) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (argc == 0x295 && argc2 >= 5) {
        if (g_pVirtualMachine->StackPopInteger(&callScript) == 0)
            return -639;
    }
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(guid);
        if (creature != 0)
            party = creature->GetParty();
    }
    if (party != 0 && party->plotManager != 0 && argc == 0x295)
        party->plotManager->SetPlotFlag(&name, flag, value != 0, callScript != 0, selfId);
    return 0;
}
