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
    bool HandleMessage_HideInventoryGUIMessage(void* message);
};
}

// FUNCTION: 0x00606770
bool GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage(void* message)
{
    CloseScene(8);
    return true;
}
