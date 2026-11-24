// Candidate for 0x0074DAA0 CCPlaceable::RaisePlaceableCollisionEvent.

#include <CCPlaceable.h>

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    unsigned int type;
    unsigned int creator;
    char pad1[0x50 - 0x28];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CreatureObj {
public:
    char pad0[0xb20];
    int field_b20;
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    CreatureObj* GetCreatureById(unsigned int id);
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0074DAA0
void CCPlaceable::RaisePlaceableCollisionEvent(unsigned int creatureId)
{
    if (creatureId == (unsigned int)g_clientExoApp->GetControlledCreatureId() && collisionEventRaised == 0)
    {
        CreatureObj* creature = g_clientExoApp->GetCreatureById(creatureId);
        if (creature != 0 && creature->field_b20 != 0)
        {
            collisionEventRaised = 1;
            CScriptEvent* ev = new CScriptEvent();
            if (ev != 0)
            {
                ev->type = 0x4d;
                ev->creator = CGameObject_data.Get();
                ev->SetObject(0, creatureId);
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, (int)ev);
            }
        }
    }
}
