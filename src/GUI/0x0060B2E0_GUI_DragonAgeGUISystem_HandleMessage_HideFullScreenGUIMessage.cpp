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
    static void FinishFullScreenGUIForMode();
    bool HandleMessage_HideFullScreenGUIMessage(void* message);
};
}

// FUNCTION: 0x0060B2E0
bool GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage(void* message)
{
    FinishFullScreenGUIForMode();
    PopAllFullScreens();
    return true;
}
