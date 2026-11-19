namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read();
};
bool Send(void* param_1, void* param_2);
}

class HideFullScreenGUIMessage : public Messages::Message {
public:
    virtual void* GetType();
};

class GUISystem {
public:
    char pad0[0x15c];
    SmartData::Attribute<unsigned int> attr;
};

class CCParty {
public:
    void Select(unsigned int id, bool add);
};

class GameMode {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void* IsInTargetingMode();
};

class GameModeController {
public:
    char pad0[0x58];
    GameMode** modes;
    char pad1[0x74 - 0x5c];
    GameMode* currentModeObject;
    char pad2[0x8c - 0x78];
    unsigned int mode;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameModeGUI {
public:
    bool HandleMessage_PerformAbilityMessage(void* message);
};

// FUNCTION: 0x00718110
bool GameModeGUI::HandleMessage_PerformAbilityMessage(void* message)
{
    unsigned int mode = g_clientExoApp->gameModeController->mode;
    GameMode* cur = g_clientExoApp->gameModeController->currentModeObject;
    if (cur != 0) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        GameMode* target = gmc->modes[mode];
        Messages::Send(message, target);
        GameModeController* gmc2 = g_clientExoApp->gameModeController;
        GameMode* m = gmc2->modes[mode];
        if (m->IsInTargetingMode() == (void*)1) {
            CClientExoApp* app = g_clientExoApp;
            GUISystem* gui = app->guiSystem;
            if (gui != 0) {
                app->GetParty()->Select(gui->attr.Get(), false);
            }
            HideFullScreenGUIMessage msg;
            GameModeController* gmc3 = g_clientExoApp->gameModeController;
            Messages::Send(&msg, gmc3);
        }
    }
    return true;
}
