// Candidate for 0x0070BB70 GameModeExplore::BeginScriptTargeting. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    ~wstring();
    wstring& operator=(const wstring& s);
    int pad[7];
};
}

class AbilityTargeting {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(int on);
    void ResetAbilityTargeting();

    int pad0[0x14];
    int scriptRequest;
    int unk58;
    int scriptArg3;
    int scriptArg4;
    int scriptArg5;
    std::wstring scriptString;
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

// keeps its own GameModeExplore: C2660 'GameModeExplore::UpdateCursorShape' : function does not take 1 arguments
class GameModeExplore {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    void ResetAbilityTargeting();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void UpdateCursorShape(float dt);

    void BeginScriptTargeting(int a0, float a1, int a2, int a3, int a4, int a5, std::wstring a6);

    static AbilityTargeting g_abilityTargeting;
    static int g_abilityTargetShape;
    static float g_aimSize;
    static float g_aimLength;
};

// FUNCTION: 0x0070BB70
void GameModeExplore::BeginScriptTargeting(int a0, float a1, int a2, int a3, int a4, int a5, std::wstring a6)
{
    ((GameModeExplore*)&GameModeExplore::g_abilityTargeting)->ResetAbilityTargeting();
    AbilityTargeting* t = &GameModeExplore::g_abilityTargeting;
    t->vf21(1);
    GameModeExplore::g_abilityTargeting.scriptRequest = a0;
    GameModeExplore::g_abilityTargeting.scriptArg3 = a3;
    GameModeExplore::g_abilityTargeting.scriptArg4 = a4;
    GameModeExplore::g_abilityTargeting.scriptArg5 = a5;
    GameModeExplore::g_abilityTargeting.scriptString = a6;
    GameModeExplore::g_aimSize = a1;
    GameModeExplore::g_aimLength = 0.0f;
    if (a1 != 0.0f) {
        GameModeExplore::g_abilityTargetShape = 1;
    }
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 1 || mode == 0) {
        this->UpdateCursorShape(0.0f);
    }
}
