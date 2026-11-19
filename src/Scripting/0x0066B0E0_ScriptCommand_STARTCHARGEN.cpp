#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    wstring(const char* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual ~Message();
};
bool __cdecl Send(void* param_1, void* param_2);
}

class AutoLevelUpMessage : public Messages::Message {
public:
    AutoLevelUpMessage(int value);
    int value;
};

class CCCreatureStats {
public:
    unsigned int GetAutoLevelUp();
};

namespace General {
class Token {
public:
    unsigned int GetValue(unsigned int key);
};
}

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void RegisterToken(void* name, void* value);
};
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCParty {
public:
    unsigned int GetHero();
};

class SaveGame {
public:
    void RecordStorySoFarLevelUp();
};

class GameMode {
public:
    char pad0[0x84];
    bool flag84;
};

class ModeArray {
public:
    char pad0[0x2c];
    GameMode* m0b;
};

class GameModeController {
public:
    char pad0[0x58];
    ModeArray* modes;
    void SetGameMode(int mode, int a, int b);
};

class Sub {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(bool flag);
};

class UiNode {
public:
    char pad0[0xc0];
    int unkC0;
    char pad1[4];
    Sub sub;
};

class GuiSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual UiNode* Find(int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x14c - 0x118];
    SaveGame* saveGame;
    char pad2[0x158 - 0x150];
    GuiSystem* guiSystem;
};

class EclipseGame {
public:
    char pad0[0x250];
    char f250;
    char f251;
    static EclipseGame* Get();
    void* GetOnlineFeatures();
};

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* s, int c);
};

class Stub {
public:
    bool GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[1];
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

class ScriptCommand {
public:
    int STARTCHARGEN(int, int);
};

// FUNCTION: 0x0066B0E0
int ScriptCommand::STARTCHARGEN(int, int)
{
    int obj = -1;
    int a = 0;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (a != 0 || (EclipseGame::Get()->f250 == 0
                   && !((Stub*)((char*)g_ClientOptions + 0x5f4))->GetByte_0xC()
                   && EclipseGame::Get()->f251 == 0)) {
        int c = g_clientExoApp->GetCreatureById(obj);
        if (c != 0) {
            CCCreatureStats* stats = ((SmartData::Attribute*)(c + 0x7c4))->Get();
            if (stats != 0 && a == 1) {
                if (stats->GetAutoLevelUp() != 0) {
                    AutoLevelUpMessage msg(obj);
                    {
                        std::wstring s("GUILevelUp");
                        Messages::Send(&msg, (void*)((General::Token*)SmartData::TokenManager::Get())->GetValue((unsigned int)&s));
                    }
                    if (obj == g_clientExoApp->GetParty()->GetHero()) {
                        std::wstring t("1");
                        ((ScriptBackend*)EclipseGame::Get()->GetOnlineFeatures())->ForScript_SendOnlineTelemetry(0x47414d45, 0x4c415554, &t, 0);
                        SaveGame* sg = g_clientExoApp->saveGame;
                        if (sg != 0)
                            sg->RecordStorySoFarLevelUp();
                    }
                    return 0;
                }
            }
            {
                std::wstring s(L"CharGenCreature");
                SmartData::TokenManager::Get()->RegisterToken(&s, (void*)(c + 0x18));
            }
            GuiSystem* gs = g_clientExoApp->guiSystem;
            if (gs != 0) {
                UiNode* n = 0;
                if (a == 0)
                    n = gs->Find(1);
                else if (a == 1)
                    n = gs->Find(0x2e);
                if (n != 0) {
                    n->unkC0 = obj;
                    if (a == 0)
                        n->sub.v15(b != 0);
                }
            }
            if (g_clientExoApp->gameModeController->modes->m0b != 0)
                g_clientExoApp->gameModeController->modes->m0b->flag84 = (a == 1);
            g_clientExoApp->gameModeController->SetGameMode(0xb, 0, 0);
            return 0;
        }
    }
    return 0;
}
