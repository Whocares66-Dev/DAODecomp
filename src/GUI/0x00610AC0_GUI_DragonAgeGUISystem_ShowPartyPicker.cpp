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
    virtual bool ShowScene(int sceneId);
    virtual void CloseScene(int sceneId);
    virtual bool ShowPartyPicker();
    virtual bool ClosePartyPicker();
};
}

// FUNCTION: 0x00610AC0
bool GUI::DragonAgeGUISystem::ShowPartyPicker()
{
    return ShowScene(0x1b);
}
