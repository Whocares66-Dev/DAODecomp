namespace GUI {
class GUISystem {
public:
    virtual void* GetClassInfo();
    void UncacheAllScenes();
};

class DragonAgeGUISystem : public GUISystem {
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
    void SetAllGuiHighlights(bool on);
};
}

// FUNCTION: 0x0060EBD0
void GUI::DragonAgeGUISystem::Unload()
{
    CloseScene(0x29);
    SetAllGuiHighlights(false);
    UncacheAllScenes();
}
