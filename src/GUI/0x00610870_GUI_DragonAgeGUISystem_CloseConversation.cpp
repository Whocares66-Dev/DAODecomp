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
    virtual void OpenScreen(void* name);
    virtual void CloseScreen(void* name);
    virtual void HideScreen(void* name);
    virtual void CacheScene(void* name);
    virtual void UncacheScene(void* name);
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual void Scene(void* name);
    virtual void SetShowBookBack(bool show);
    virtual bool GetShowBookBack();
    virtual void ShowHud(int a);
    virtual void CloseHud(int a);
    virtual void HideHud(int a);
    virtual void ShowStartMenu(int a);
    virtual void CloseStartMenu(int a);
    virtual void ShowLoading(int a);
    virtual void CloseLoading(int a);
    virtual void ShowConversation(int a);
    virtual void CloseConversation();
};
}

// FUNCTION: 0x00610870
void GUI::DragonAgeGUISystem::CloseConversation()
{
    CloseScene(4);
}
