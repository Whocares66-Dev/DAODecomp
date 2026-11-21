class IGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~IGUISystem();
    virtual bool Initialize(void* arg);
    virtual void vf18();
    virtual void Shutdown();
    virtual void Update();
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible(bool visible);
    virtual void SceneIdByName();
    virtual void ShowScene(int sceneId);
    virtual bool CloseScene(int sceneId);
    virtual bool HideScene(int sceneId);
};

class GameMode {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual short GetLoadKind();
};

class GameModeData {
public:
    char pad0[0x24];
    GameMode* modes9;
};

class GameModeController {
public:
    char pad0[0x58];
    GameModeData* data;
    int GetGameMode();
};

struct CModuleSub {
    char pad0[0x88];
    int unk88;
};

class CCModule {
public:
    char pad0[0x498];
    CModuleSub* unk498;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x40];
    IGUISystem* guiSystem;

    int GetGameMode();
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    virtual bool Initialize(void* arg);
    virtual void vf18();
    virtual void Shutdown();
    virtual void Update();
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible();
    virtual void SceneIdByName();
    virtual void ShowScene(unsigned int sceneId);
    virtual bool CloseScene(int sceneId);
    virtual bool HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual void* Scene(int sceneId);
    virtual void SetShowBookBack(bool show);
    virtual bool GetShowBookBack();
    virtual void ShowHud();
    virtual void CloseHud();
    virtual void HideHud();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void OnGameModeChanged();
    char pad0[0x1fa - 0x4];
    bool dialogBoxUp;

    int IsFullScreenPanelShown();
    void OnGameModeChanged2();
};
}

// FUNCTION: 0x0060BC60
void GUI::DragonAgeGUISystem::OnGameModeChanged()
{
    int gameMode = g_clientExoApp->GetGameMode();
    if (gameMode == 0 || gameMode == 1) {
        ShowHud();
        CCModule* module = g_clientExoApp->GetModule();
        if (module == 0) {
            return;
        }
        if (module->unk498 == 0) {
            return;
        }
        if (module->unk498->unk88 == 0) {
            return;
        }
    } else {
        bool bVar2 = (gameMode == 3 || gameMode == 0xb) && (char)IsFullScreenPanelShown();
        bool bVar1 = gameMode == 3 && dialogBoxUp;
        bool bVar7 = false;
        if (gameMode == 9) {
            GameMode* m = g_clientExoApp->gameModeController->data->modes9;
            if (m != 0) {
                bVar7 = m->GetLoadKind() == 3;
            }
        }
        if (!bVar2 && !bVar1 && !bVar7) {
            if (gameMode == 3) {
                HideHud();
            } else {
                CloseHud();
            }
            return;
        }
        g_clientExoApp->guiSystem->ShowScene(0x28);
        g_clientExoApp->guiSystem->ShowScene(0x1c);
        g_clientExoApp->guiSystem->ShowScene(0x2a);
        g_clientExoApp->guiSystem->ShowScene(0x2b);
        g_clientExoApp->guiSystem->ShowScene(0x29);
        g_clientExoApp->guiSystem->HideScene(0x2f);
    }
    g_clientExoApp->guiSystem->HideScene(0x2c);
}

