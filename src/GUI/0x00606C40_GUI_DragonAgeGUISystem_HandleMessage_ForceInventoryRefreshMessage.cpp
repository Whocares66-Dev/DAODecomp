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
    virtual void* Scene(int kind);
    bool HandleMessage_ForceInventoryRefreshMessage(void* message);
};
}

// FUNCTION: 0x00606C40
bool GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage(void* message)
{
    void* p = Scene(8);
    if (p != 0) {
        Messages::Send(message, p);
    }
    return true;
}
