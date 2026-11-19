// Candidate for 0x006AFCF0 CCCreature::SendPerceptionAppear.

namespace Stub { bool ReturnFalse(); }

void* operator new(unsigned int size);

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int pad0[4];
};
}

class CDataArrays {
public:
    void SetInteger(int index, int value);
    void SetObject(int index, void* obj);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad0[0x20];
    int eventType;     // 0x20
    int pad1;          // 0x24
    unsigned int data; // 0x28
    char pad2[0x50 - 0x2c];
};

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

class CCObject {
public:
    int IsEventEnabled(unsigned int key);
};

class CCCreature : public CCObject {
public:
    char pad0[4];
    SmartData::Attribute attr4;   // 0x04
    char pad1[0x7f0 - 0x14];
    int field7F0;                 // 0x7F0
    char pad2[0xbd4 - 0x7f4];
    int combatantType;            // 0xBD4

    bool IsActivePartyMember();
    int IsHostileTo(int otherId);
    void SendPerceptionAppear(CCCreature* other, unsigned char p2, unsigned char p3);
};

// FUNCTION: 0x006AFCF0
void CCCreature::SendPerceptionAppear(CCCreature* other, unsigned char p2, unsigned char p3)
{
    Stub::ReturnFalse();
    bool bVar1;
    if (other->IsActivePartyMember() || (combatantType != 1 && other->combatantType != 1))
    {
        bVar1 = false;
    }
    else
    {
        bVar1 = true;
    }
    if (IsEventEnabled(0x19) == 1 && !bVar1)
    {
        CScriptEvent* ev = new CScriptEvent();
        ev->eventType = 0x19;
        ev->data = other->attr4.Get();
        int hostile = IsHostileTo(other->attr4.Get());
        ev->SetInteger(0, hostile);
        ev->SetInteger(1, other->field7F0);
        ev->SetInteger(2, p2);
        ev->SetInteger(3, p3);
        ev->SetObject(0, (void*)other->attr4.Get());
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr4.Get(), attr4.Get(), 10, (int)ev);
    }
}
