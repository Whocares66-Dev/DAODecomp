// Candidate for 0x00610960 GUI::DragonAgeGUISystem::ShowSkills. Check: python tools/daocheck.py <this file>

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
    virtual void SetGuiVisible(bool visible);
    virtual void SceneIdByName(void* name);
    virtual void ShowScene(int sceneId);
    virtual void CloseScene(int sceneId);
    virtual void HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen(void* a);
    virtual void CloseScreen(void* a);
    virtual void HideScreen(void* a);
    virtual void CacheScene(void* a);
    virtual void UncacheScene(void* a);
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual void Scene(void* a);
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
};
}

// FUNCTION: 0x00610960
void GUI::DragonAgeGUISystem::ShowSkills()
{
    ShowScene(0xd);
}
