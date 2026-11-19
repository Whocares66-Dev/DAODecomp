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
    virtual bool CloseScene(int sceneId);
    virtual bool CloseDeathScreen();
};
}

// FUNCTION: 0x00610A90
bool GUI::DragonAgeGUISystem::CloseDeathScreen()
{
    return CloseScene(0x13);
}
