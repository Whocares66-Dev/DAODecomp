#include <windows.h>

namespace std {
    class wstring {
    public:
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };
}

namespace Messages {
    class Message {
    public:
        Message();
        virtual void* GetType();
        virtual void* Clone() = 0;
        virtual void* InitType();
        virtual void vf0C();
        virtual ~Message();
        virtual void Read_UInt(void* stream);
    };
}

class EnableObjectGlowMessage : public Messages::Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};

class TutorialControl {
public:
    char pad0[0x88];
    int unk88;
    void SetEnabled(unsigned char enabled);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial;
};

class CCArea {
public:
    void SetFocusObject(void* object);
};

class CCObject {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual CCArea* GetArea();
    char pad0[0x41c - 4];
    void* room;
    void UpdateRoom();
};

namespace GUI {
    class DragonAgeGUISystem {
    public:
        void SelectDefaultCharacter();
    };
}

class GameModeController {
public:
    char pad0[0x88];
    int previousMode;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    GUI::DragonAgeGUISystem* guiSystem;
    CCModule* GetModule();
    void SetPaused(int paused, unsigned char flag);
};

class InputModes {
public:
    static InputModes* Get();
    void Activate(int* slot, void* name);
    void Push(std::wstring* name);
};

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

extern CClientExoApp* g_clientExoApp;
CCObject* GetControlledCreature();

class GameMode {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5();
    virtual void Enter();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18();
    virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22();
    virtual void vf23();
    virtual void RetargetCamera();
    char pad0[0x58];
    int modeNumber;
    char pad1[0x84 - 0x60];
    void Enter_base();
};

class GameModeExplore : public GameMode {
public:
    char pad2[0x90 - 0x84];
    int unk90;
    int unk94;
    char pad3[0xbc - 0x98];
    int controlledAttackTarget;
    float unkC0;
    unsigned char unkC4;

    virtual void Enter();
    void ClearCursorLookTarget();
    void AutoLevelUpParty();
    bool HandleMessage_EnableObjectGlowMessage(void* message);

    static float s_postCutsceneInputFilterTimer;
    static unsigned char s_movePressed;
};

__forceinline bool IsGlowKeyDown()
{
    int key = 0x2c;
    return Input::Get()->IsDown(&key);
}

// FUNCTION: 0x0070E820
void GameModeExplore::Enter()
{
    GameMode::Enter();
    unk90 = 0;
    unk94 = 0;
    RetargetCamera();
    if (g_clientExoApp->GetModule() != 0) {
        if (g_clientExoApp->GetModule()->tutorial != 0) {
            CCModule* m = g_clientExoApp->GetModule();
            TutorialControl* t = m->tutorial;
            t->SetEnabled(1);
        }
    }
    {
        std::wstring name(L"GameModeExplore");
        int slot = 0;

        InputModes::Get()->Activate(&slot, &name);
    }
    unkC0 = 0.0f;
    unkC4 = 0;
    CCObject* obj = GetControlledCreature();
    if (obj != 0) {
        obj->UpdateRoom();
        CCArea* area = obj->GetArea();
        if (area != 0) {
            void* room = obj->room;
            area->SetFocusObject(room);
        }
    }
    GameModeController* gmc = g_clientExoApp->gameModeController;
    int prev = gmc->previousMode;
    controlledAttackTarget = -1;
    if (prev != 0 && prev != 1) {
        ClearCursorLookTarget();
        s_movePressed = 0;
    }
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->SelectDefaultCharacter();
    }
    if (modeNumber != 1) {
        AutoLevelUpParty();
    }
    if (prev == 4 || prev == 5) {
        s_postCutsceneInputFilterTimer = 2.0f;
    }
    if (s_postCutsceneInputFilterTimer > 0.0f) {
        std::wstring name(L"PostCutsceneInputFilter");
        InputModes::Get()->Push(&name);
    }
    {
        int key = 0x2c;
        if (IsGlowKeyDown()) {
            EnableObjectGlowMessage msg;
            HandleMessage_EnableObjectGlowMessage(&msg);
        }
    }

    if (g_clientExoApp->GetModule() != 0) {
        TutorialControl* t = g_clientExoApp->GetModule()->tutorial;
        if (t->unk88 != 0) {
            g_clientExoApp->SetPaused(1, 0);
            std::wstring name(L"TrainingTutorialMode");
            InputModes::Get()->Push(&name);
        }
    }
}
