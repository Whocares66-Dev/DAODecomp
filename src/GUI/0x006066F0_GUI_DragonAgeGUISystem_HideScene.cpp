namespace GUI {
class GUIScene {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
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
    virtual bool HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual GUIScene* Scene(int sceneId);
};
}

// FUNCTION: 0x006066F0
bool GUI::DragonAgeGUISystem::HideScene(int sceneId)
{
    if (sceneId != -1) {
        GUIScene* scene = Scene(sceneId);
        if (scene != 0) {
            scene->vf1C();
            return true;
        }
    }
    return false;
}
