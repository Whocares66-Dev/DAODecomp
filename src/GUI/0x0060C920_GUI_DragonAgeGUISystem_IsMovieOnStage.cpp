struct MovieName {
    int unk0;
    const char* ptr;
    int unk8[4];
    unsigned int cap;
};

struct MovieArgs {
    int type;
    int unk4;
    int data;
    int unk12;
};

namespace GUI {
class GuiMovie;

class ScaleformManager {
public:
    GuiMovie* FindMovie(const void* name);
};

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
    virtual bool IsMovieOnStage(const void* movieName, const MovieName* name);
    int pad0[0x47];
    ScaleformManager* scaleformManager;
};

class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};
}

// FUNCTION: 0x0060C920
bool GUI::DragonAgeGUISystem::IsMovieOnStage(const void* movieName, const MovieName* name)
{
    GuiMovie* movie = scaleformManager->FindMovie(movieName);
    if (movie != 0) {
        int result[4];
        result[0] = 0;
        int data;
        if (name->cap >= 8) {
            data = (int)name->ptr;
        } else {
            data = (int)((const char*)name + 4);
        }
        MovieArgs args;
        args.data = data;
        args.type = 5;
        movie->Invoke("MovieUtils.IsMovieOnStage", result, &args, 1);
        return *(bool*)&result[2];
    }
    return false;
}
