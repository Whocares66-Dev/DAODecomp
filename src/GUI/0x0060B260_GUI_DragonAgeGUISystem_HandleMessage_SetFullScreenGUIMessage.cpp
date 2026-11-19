namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class WorldMap {
public:
    int GetGuiStatus();
};

class GameModeGUI {
public:
    void SetScreen(int screenId);
};

struct GameModeLevel2 {
    char pad0[0xc];
    GameModeGUI* mode3;
};

struct GameModeLevel1 {
    char pad0[0x58];
    GameModeLevel2* inner;
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
    void SetGameMode(int mode, int force, void* data);
    char pad0[0x114];
    GameModeLevel1* gameModeController;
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
    virtual int SceneIdByName(void* name);
    virtual void ShowScene(unsigned int sceneId);
    virtual bool CloseScene(int sceneId);
    virtual void HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual void Scene();
    virtual void SetShowBookBack(bool show);
    virtual bool GetShowBookBack();
    virtual void ShowHud();
    virtual void CloseHud();
    virtual void HideHud();
    virtual void ShowStartMenu();
    virtual void CloseStartMenu();
    virtual void ShowLoading();
    virtual void CloseLoading();
    virtual void ShowConversation();
    virtual void CloseConversation();
    virtual void ShowSlideshow();
    virtual void CloseSlideshow();
    virtual void ShowCutscene();
    virtual void CloseCutscene();
    virtual void ShowContextMenu();
    virtual void CloseContextMenu();
    virtual void ShowSceneId2();
    virtual void CloseSceneId2();
    virtual void ShowInventory();
    virtual void CloseInventory();
    virtual void ShowJournal();
    virtual void CloseJournal();
    virtual void ShowSpellsTalents();
    virtual void CloseSpellsTalents();
    virtual void ShowSkills();
    virtual void CloseSkills();
    virtual void ShowOptions();
    virtual void CloseOptions();
    virtual void ShowMap();
    virtual void CloseMap();
    virtual void ShowWorldMap();
    virtual void CloseWorldMap();
    virtual void ShowCharacterRecord();
    virtual void CloseCharacterRecord();
    virtual void ShowCharGen();
    virtual void CloseCharGen();
    virtual void ShowChanters();
    virtual void CloseChanters();
    virtual void ShowDeathScreen();
    virtual bool CloseDeathScreen();
    virtual bool ShowTactics();
    virtual bool CloseTactics();
    virtual void SetCursor();
    virtual void SetDefaultCursorName(void* name);
    virtual void ShowAchievementUnlocked();
    virtual void MouseOverInterface();
    virtual void GetSelectionBox();
    virtual void PlayGUISound(int row, void* column);
    virtual void PlaySound(void* eventName);
    virtual void vf12C();
    virtual void vf130();
    virtual void OnGameModeChanged();
    virtual void PrintMovieHierarchy();
    virtual void IsMovieOnStage();
    virtual void CallFunctionOnMovie();
    virtual void PlayOutroByName();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void ShowFadeMap();
    virtual void CloseFadeMap();
    virtual void ShowLevelUp();
    virtual void CloseLevelUp();
    char pad0[0x1e0];
    std::vector<void*> fullScreens;

    bool HandleMessage_SetFullScreenGUIMessage(void* message);
};
}

// FUNCTION: 0x0060B260
bool GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage(void* message)
{
    int screenId = SceneIdByName((char*)message + 4);
    if (screenId != -1) {
        WorldMap* worldMap = g_clientExoApp->GetWorldMap();
        if (screenId == 0x10 && worldMap != 0) {
            if (worldMap->GetGuiStatus() == 0) {
                return true;
            }
        }
        g_clientExoApp->SetGameMode(3, 0, 0);
        GameModeGUI* gm = g_clientExoApp->gameModeController->inner->mode3;
        if (gm != 0) {
            gm->SetScreen(screenId);
        }
    } else {
        PopAllFullScreens();
    }
    return true;
}
