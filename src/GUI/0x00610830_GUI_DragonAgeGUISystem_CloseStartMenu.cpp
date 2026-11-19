namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    virtual bool Initialize(void* arg);
    virtual bool vf18();
    virtual void Shutdown();
    virtual void Update();
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible();
    virtual void SceneIdByName();
    virtual void ShowScene();
    virtual void CloseScene(int sceneId);
    virtual void HideScene();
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
};
}

// FUNCTION: 0x00610830
void GUI::DragonAgeGUISystem::CloseStartMenu()
{
    CloseScene(0x12);
}
