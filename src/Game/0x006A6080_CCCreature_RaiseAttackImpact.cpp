#include "SmartData/Attribute.h"
// Candidate for 0x006A6080 CCCreature::RaiseAttackImpact. Check: python tools/daocheck.py <this file>



class CCItem {
public:
    void QueueOnHitEvents(void* impact, unsigned int x);
};

#include "SlotItemLocation.h"


class Equipment {
public:
    char pad0[0x24];
    SlotItemLocation slots;
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int index, void* obj);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    int type20;
    void* obj24;
    void* obj28;
    char pad1[0x50 - 0x2C];
    CScriptEvent();
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;       // 0x004
    char pad1[0xBE0 - 0x14];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipment;   // 0xBE0
    bool SwingIsMainHand(void* event);
    void RaiseAttackImpact(void* swing, void* impact);
};

class CClientExoApp {
public:
    char pad0[0x1AC];
    AIMaster* aiMaster;               // 0x1AC
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x006A6080
void CCCreature::RaiseAttackImpact(void* swing, void* impact)
{
    if (swing == 0 || impact == 0 || *(int*)impact == 0)
        return;
    void* attrVal = attr4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type20 = 0x1d;
    ev->obj24 = attrVal;
    ev->SetObject(0, attrVal);
    ev->SetObject(1, *(void**)((char*)impact + 4));
    ev->obj28 = *(void**)((char*)impact + 4);
    ev->SetInteger(0, *(int*)impact);
    ev->SetInteger(1, *(int*)((char*)impact + 8));
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr4.Get(), (int)attr4.Get(), 10, (int)ev);
    if (*(int*)impact == 0 || *(int*)impact == 3)
        return;
    Equipment* eq = (Equipment*)equipment.Get();
    CCItem* pc = (CCItem*)eq->slots.ItemIn(0xd);
    if (pc == 0)
    {
        bool right = SwingIsMainHand(swing);
        eq = (Equipment*)equipment.Get();
        pc = (CCItem*)eq->slots.ItemIn(!right);
    }
    if (pc != 0)
        pc->QueueOnHitEvents(impact, (unsigned int)attr4.Get());
    CCCreature* other = g_clientExoApp->GetCreatureById(*(unsigned int*)((char*)impact + 4));
    if (other != 0)
    {
        Equipment* oq = (Equipment*)other->equipment.Get();
        CCItem* pc2 = (CCItem*)oq->slots.ItemIn(4);
        if (pc2 != 0)
            pc2->QueueOnHitEvents(impact, *(unsigned int*)((char*)impact + 4));
    }
}
