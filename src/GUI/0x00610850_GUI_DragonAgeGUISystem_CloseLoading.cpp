namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual ~DragonAgeGUISystem();
    virtual bool Initialize(void* arg);
    virtual void vf6();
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
    virtual void ShowLoading();
    virtual void CloseLoading();
};
}

// FUNCTION: 0x00610850
void GUI::DragonAgeGUISystem::CloseLoading()
{
    CloseScene(0xe);
}
