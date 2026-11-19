namespace GUI {
class ScaleformManager {
public:
    void* FindMovie(void* name);
};

class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

class Stub {
public:
    void* GetAddress_0xC();
};

class ItemSceneBase {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    char pad0[0x74 - 4];
    Stub handle;
    char pad1[0x47];
    bool flag;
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
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual ItemSceneBase* Scene(int sceneId);
    int pad0[0x47];
    ScaleformManager* scaleformManager;
    bool HandleMessage_ShowItemSplitDialogMessage(void* message);
};
}

// FUNCTION: 0x0060B960
bool GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage(void* message)
{
    ItemSceneBase* scene = Scene(0x1e);
    if (scene != 0) {
        if (!scene->flag) {
            scene->vf14();
        }
        void* name = scene->handle.GetAddress_0xC();
        void* movie = scaleformManager->FindMovie(name);
        if (movie != 0) {
            ((GuiMovie*)movie)->Invoke("PopupLayer.ShowItemSplitDialogFromGame", 0, 0, 0);
        }
    }
    return true;
}
