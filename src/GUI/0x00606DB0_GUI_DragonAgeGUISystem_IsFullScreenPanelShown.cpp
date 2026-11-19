namespace GUI {
class GUIScene {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    char pad0[0xb8];
    bool unkBC;
    bool unkBD;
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
    virtual void* Scene(int sceneId);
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
    virtual bool ShowAchievementUnlocked(void* a, void* b, void* icon, float d);
    int IsFullScreenPanelShown();
};
}

// FUNCTION: 0x00606DB0
int GUI::DragonAgeGUISystem::IsFullScreenPanelShown()
{
    if (((GUIScene*)Scene(0))->unkBC == false &&
        ((GUIScene*)Scene(0x2e))->unkBC == false &&
        ((GUIScene*)Scene(8))->unkBC == false &&
        ((GUIScene*)Scene(9))->unkBC == false &&
        ((GUIScene*)Scene(10))->unkBC == false &&
        ((GUIScene*)Scene(0xd))->unkBC == false &&
        ((GUIScene*)Scene(0xf))->unkBC == false &&
        ((GUIScene*)Scene(0x10))->unkBC == false &&
        ((GUIScene*)Scene(0x16))->unkBC == false &&
        ((GUIScene*)Scene(0x17))->unkBC == false &&
        ((GUIScene*)Scene(0x20))->unkBC == false &&
        ((GUIScene*)Scene(0x26))->unkBC == false) return 0;
    return 1;
}
