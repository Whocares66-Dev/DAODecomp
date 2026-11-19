namespace GUI {
class ScaleformManager {
public:
    void PreloadSharedAtlases();
};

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
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene(int sceneId);
    int pad0[0x47];
    ScaleformManager* scaleformManager;
};
}

// FUNCTION: 0x006065C0
void GUI::DragonAgeGUISystem::CacheInGameScenes()
{
    scaleformManager->PreloadSharedAtlases();
    CacheScene(8);
    CacheScene(0x3b);
    CacheScene(0x3c);
    CacheScene(0x2f);
    CacheScene(0x28);
    CacheScene(0x1c);
    CacheScene(0x2a);
    CacheScene(0x2b);
    CacheScene(0x29);
    CacheScene(0x2c);
    CacheScene(0x37);
}
