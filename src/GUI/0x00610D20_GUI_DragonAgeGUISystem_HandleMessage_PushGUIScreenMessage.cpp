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
    virtual unsigned int SceneIdByName(void* name);
    virtual void ShowScene(unsigned int sceneId);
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
    bool HandleMessage_PushGUIScreenMessage(void* message);
    void ShowAndPushScene(unsigned int sceneId);
};
}

// FUNCTION: 0x00610D20
bool GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage(void* message)
{
    unsigned int sceneId = SceneIdByName((char*)message + 4);
    if (sceneId != 0xffffffff) {
        ShowAndPushScene(sceneId);
        return true;
    }
    return false;
}
