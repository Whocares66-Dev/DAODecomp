// Candidate for 0x0070C9A0 GameModeExplore::HandleMessage_MoveCharacterToLocationMessage.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class TutorialControl;
class CScriptEvent;

class TutorialControl {
public:
    void SendEvent(int type, CScriptEvent* ev);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial;
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();

class Creature {
public:
    char pad0[4];
    SmartData::Attribute attr;
};

class GameModeExplore {
public:
    char pad0[0xd0];
    void* cursorHit;
    bool groundWalkable;
    bool HandleMessage_MoveCharacterToLocationMessage(void* message);
    void MoveTo(void* a, void* b, int c);
    static bool s_movePressed;
};

typedef void (__thiscall *GuiFn)(void*, int, std::wstring*);
typedef int (__thiscall *VFn)(void*);

// FUNCTION: 0x0070C9A0
bool GameModeExplore::HandleMessage_MoveCharacterToLocationMessage(void* message)
{
    if (!s_movePressed) {
        std::wstring s(L"Click");
        void* gui = g_clientExoApp->guiSystem;
        ((GuiFn)((*(void***)gui)[0x124 / 4]))(gui, 3, &s);
        return true;
    }
    s_movePressed = false;
    Creature* creature = (Creature*)GetControlledCreature();
    if (creature == 0)
        return false;
    int r = ((VFn)((*(void***)creature)[0x1d0 / 4]))(creature);
    if (r == 0 && groundWalkable) {
        if (cursorHit != 0) {
            MoveTo(creature->attr.Get(), cursorHit, -1);
            if (g_clientExoApp->GetModule() != 0) {
                if (g_clientExoApp->GetModule()->tutorial != 0) {
                    CCModule* m = g_clientExoApp->GetModule();
                    m->tutorial->SendEvent(0x431, 0);
                }
            }
        }
    }
    return true;
}
