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
};
}

// FUNCTION: 0x00606D50
void GUI::DragonAgeGUISystem::HideHud()
{
    CloseContextMenu();
    HideScene(0x2f);
    HideScene(0x28);
    HideScene(0x1c);
    HideScene(0x2a);
    HideScene(0x2b);
    HideScene(0x29);
    HideScene(0x2c);
}
