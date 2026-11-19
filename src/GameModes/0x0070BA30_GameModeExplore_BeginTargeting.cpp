// Candidate for 0x0070BA30 GameModeExplore::BeginTargeting.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Stub {
public:
    bool GetByte_0xC();
};

class ClientOptions {
public:
    char pad0[0x614];
    Stub stub614;
};
extern ClientOptions* g_ClientOptions;

class GuiSystem {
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
    virtual void vf22();
    virtual void vf23(std::wstring* msg, unsigned int id);
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x40];
    GuiSystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class CRules {
public:
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};
extern CRules* g_rules;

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
    virtual void vf21(int arg);
    int pad0[15];
    int ability;
    int abilityType;
    int item;
    int targetType;
    int caster;
};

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
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void UpdateCursorShape(float dt);

    void BeginTargeting(int ability, int caster, int item);
    void ResetAbilityTargeting();

    static AbilityTargeting g_abilityTargeting;
};

// FUNCTION: 0x0070BA30
void GameModeExplore::BeginTargeting(int ability, int caster, int item)
{
    if (g_ClientOptions->stub614.GetByte_0xC())
    {
        std::wstring msg(L"Target Required");
        g_clientExoApp->guiSystem->vf23(&msg, 0xff1493);
        return;
    }
    ((GameModeExplore*)&g_abilityTargeting)->ResetAbilityTargeting();
    g_abilityTargeting.ability = ability;
    g_rules->GetInt(1, ability, 0xe1a8f4ea, &g_abilityTargeting.abilityType);
    g_rules->GetInt(1, g_abilityTargeting.ability, 0xf642429, &g_abilityTargeting.targetType);
    AbilityTargeting* t = &g_abilityTargeting;
    t->caster = caster;
    t->item = item;
    t->vf21(1);
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 1 || mode == 0)
    {
        UpdateCursorShape(0.0f);
    }
}
