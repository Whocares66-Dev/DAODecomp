// Stand-in class: virtual slots 0..14 in order; slot 14 (+0x38) is CloseScene.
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
    virtual void Update(int dt);
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible(bool visible);
    virtual void SceneIdByName(void* name);
    virtual void ShowScene(unsigned int sceneId);
    virtual void CloseScene(int sceneId);
    void CloseSlideshow();
};
}

// FUNCTION: 0x00610890
void GUI::DragonAgeGUISystem::CloseSlideshow()
{
    CloseScene(0x30);
}
