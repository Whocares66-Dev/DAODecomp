namespace std {
template <class T>
class vector {
public:
    bool empty();
    int pad[4];
};
}

class GameModeGUI {
public:
    void SetFinished();
};

struct GameModeContainer {
    char pad0[0xc];
    GameModeGUI* gui;
};

struct GameModeController {
    char pad0[0x58];
    GameModeContainer* container;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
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
    virtual void CloseScene(int sceneId);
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

    void HideAndUnstack(int sceneId);
    bool HandleMessage_HideGUIScreenMessage(void* message);
};
}

// FUNCTION: 0x0060FAF0
bool GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage(void* message)
{
    int id = SceneIdByName((char*)message + 4);
    if (id != -1) {
        HideAndUnstack(id);
        if (fullScreens.empty()) {
            GameModeGUI* gui = g_clientExoApp->gameModeController->container->gui;
            if (gui != 0) {
                gui->SetFinished();
                return true;
            }
        }
    }
    return false;
}
