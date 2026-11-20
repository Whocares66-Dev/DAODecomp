#include <windows.h>

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class CountIngredientsMessage : public Messages::Message {
public:
    CountIngredientsMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

class Inventory {
public:
    void CraftRecipe(int recipe);
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
};

namespace SmartData {
class Attribute {
public:
    int pad[3];
    int unkC;
    int Get();
};
int Attribute::Get()
{
    return unkC;
}
}

class CCModule {
public:
    virtual void vf0();
    SmartData::Attribute field_0x4;
    int GetId() { return field_0x4.Get(); }
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, void* d);
};

class CDataArrays {
public:
    void SetObject(int index, unsigned int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad0[0x20 - 1];
    int unk20;
    int unk24;
    char pad1[0x50 - 0x28];
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

struct CraftItemMessage {
    int unk0;
    int recipe;
    unsigned int value;
};

namespace GUI {
class GUICrafting {
public:
    bool HandleMessage_CraftItemMessage(CraftItemMessage* msg);
    void HandleMessage_CountIngredientsMessage(const CountIngredientsMessage& msg);
};
}

// FUNCTION: 0x00726430
bool GUI::GUICrafting::HandleMessage_CraftItemMessage(CraftItemMessage* msg)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party->inventory != 0) {
        party->inventory->CraftRecipe(msg->recipe);
        {
        CScriptEvent* ev = new CScriptEvent;
        ev->unk20 = 0x66;
        ev->SetObject(0, msg->value);
        int attr = -1;
        if (g_clientExoApp->GetModule() != 0) {
            attr = g_clientExoApp->GetModule()->GetId();
        }
        ev->unk24 = attr;
        AIMaster* ai = g_clientExoApp->aiMaster;
        ai->DeliverNow(attr, attr, 10, ev);
        }
        HandleMessage_CountIngredientsMessage(CountIngredientsMessage());
        return true;
    }
    return false;
}
