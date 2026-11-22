#include <new>
#include "Abilities.h"  // verified class header (tools/adopt.py)

int GetAbilityType(unsigned int ability, int hint);

namespace SmartData {
    class Attribute {
    public:
        void* Get();
    };
}

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute attr;
};

class CDataArrays {
public:
    char pad0[0x20];
    int type;
    void* object;
    void SetObject(int index, void* obj);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    char pad0[0x28];
    CScriptEvent();
};

void* operator_new(unsigned int size);

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

class CCCreatureStats {
public:
    char pad0[0x5c];
    CCCreature* creature;
    void QueueAbilityAcquiredEvent(int ability, int a2, int a3);
};

// FUNCTION: 0x0071A450
void CCCreatureStats::QueueAbilityAcquiredEvent(int ability, int a2, int a3) {
    CDataArrays* ev = 0;
    int type = GetAbilityType(ability, 0);
    if (type == 4) {
        void* obj = creature->attr.Get();
        ev = new CScriptEvent();
        ev->type = 0x49;
        ev->object = obj;
        ev->SetObject(0, obj);
        typedef bool (__thiscall *SetItemObjectForAbilityCall)(Abilities*, void*, int, int, int);
        ((SetItemObjectForAbilityCall)&Abilities::SetItemObjectForAbility)((Abilities*)creature, ev, ability, a3, 1);
        ev->SetInteger(0, a2);
        ev->SetInteger(1, ability);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)obj, (int)obj, 10, (int)ev);
    }
}
