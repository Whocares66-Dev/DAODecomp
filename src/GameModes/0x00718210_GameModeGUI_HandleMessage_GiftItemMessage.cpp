// Candidate for 0x00718210 GameModeGUI::HandleMessage_GiftItemMessage.

void* operator_new(unsigned int size);

class CCParty {
public:
    unsigned int GetHero();
};

class AIMaster {
public:
    void DeliverNow(unsigned int hero, unsigned int a, int b, void* ev);
    void Update(unsigned char param_1);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    void SetObject(int index, unsigned int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int pad0[8];
    int type;      // +0x20
    unsigned int target; // +0x24
    int pad1[0x28 / 4];
};

class GameModeGUI {
public:
    bool HandleMessage_GiftItemMessage(void* message);
};

struct GiftItemMessage {
    int pad0;
    unsigned int a4;
    unsigned int a8;
};

// FUNCTION: 0x00718210
bool GameModeGUI::HandleMessage_GiftItemMessage(void* message)
{
    GiftItemMessage* msg = (GiftItemMessage*)message;
    unsigned int hero = g_clientExoApp->GetParty()->GetHero();
    CScriptEvent* ev = new CScriptEvent();
    ev->target = hero;
    ev->SetObject(0, msg->a8);
    ev->type = 0x52;
    g_clientExoApp->aiMaster->DeliverNow(hero, msg->a4, 10, ev);
    g_clientExoApp->aiMaster->Update(0);
    return true;
}
