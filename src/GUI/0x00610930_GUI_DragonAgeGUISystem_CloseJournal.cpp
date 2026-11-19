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
    virtual void ShowScene(unsigned int sceneId);
    virtual void CloseScene(int sceneId);
    virtual void HideScene(unsigned int sceneId);
    void CloseJournal();
};
}

// FUNCTION: 0x00610930
void GUI::DragonAgeGUISystem::CloseJournal()
{
    CloseScene(9);
}
