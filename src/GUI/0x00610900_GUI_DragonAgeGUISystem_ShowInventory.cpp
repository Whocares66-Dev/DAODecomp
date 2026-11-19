// Candidate for 0x00610900 GUI::DragonAgeGUISystem::ShowInventory.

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
    virtual void Update(void* arg);
    virtual void CacheInGameScenes(void* arg);
    virtual void Unload();
    virtual void SetGuiVisible(bool visible);
    virtual void SceneIdByName(void* name);
    virtual void ShowScene(int sceneId);
    void ShowInventory();
};
}

// FUNCTION: 0x00610900
void GUI::DragonAgeGUISystem::ShowInventory()
{
    ShowScene(8);
}
