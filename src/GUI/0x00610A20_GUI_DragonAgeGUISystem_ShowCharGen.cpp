namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void GetClassInfo();
    virtual void Clone();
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
    virtual void ShowScene(int mode);
    void ShowCharGen();
};
}

// FUNCTION: 0x00610A20
void GUI::DragonAgeGUISystem::ShowCharGen()
{
    ShowScene(1);
}
