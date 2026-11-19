// Candidate for 0x006108D0 GUI::DragonAgeGUISystem::CloseContextMenu.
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
    virtual void ShowScene();
    virtual void CloseScene(int mode);
    void CloseContextMenu();
};
}

// FUNCTION: 0x006108D0
void GUI::DragonAgeGUISystem::CloseContextMenu()
{
    CloseScene(3);
}
