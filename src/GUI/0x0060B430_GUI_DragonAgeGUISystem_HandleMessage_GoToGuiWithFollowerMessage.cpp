namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CCParty {
public:
    int IsInPartyPool(unsigned int value);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

class SetFullScreenGUIMessage {
public:
    SetFullScreenGUIMessage(const std::wstring& name);
    ~SetFullScreenGUIMessage();
    int pad[8];
};

namespace Messages {
bool Send(void* param_1, void* param_2);
}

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

    void SetFollowerForGui(int followerId);
    bool HandleMessage_GoToGuiWithFollowerMessage(void* message);
};
}

// FUNCTION: 0x0060B430
bool GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage(void* message)
{
    int* m = (int*)message;
    if (g_clientExoApp->GetParty()->IsInPartyPool(m[8])) {
        SetFollowerForGui(m[8]);
        Messages::Send(&SetFullScreenGUIMessage(*(std::wstring*)((char*)message + 4)), this);
    }
    return true;
}

