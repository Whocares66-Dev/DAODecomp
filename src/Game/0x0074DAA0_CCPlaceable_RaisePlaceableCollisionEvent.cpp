// Candidate for 0x0074DAA0 CCPlaceable::RaisePlaceableCollisionEvent.

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class CDataArrays {
public:
    void SetObject(int index, unsigned int value);
    char pad0[0x20];
    void* field20;
    void* field24;
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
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

class CCPlaceable {
public:
    int unk0;
    SmartData::Attribute attr;
    char pad0[0x6CD - 8];
    unsigned char collisionEventRaised;

    void RaisePlaceableCollisionEvent(unsigned int creatureId);
};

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
                ev->field20 = (void*)0x4d;
                ev->field24 = attr.Get();
                ev->SetObject(0, creatureId);
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr.Get(), (int)attr.Get(), 10, (int)ev);
            }
        }
    }
}
