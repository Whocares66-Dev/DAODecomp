class GuiMovie {
public:
    void Invoke(const char* method, void* a, void* b, int c);
};

namespace GUI {
class ScaleformManager {
public:
    ::GuiMovie* FindMovie(void* name);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class SceneObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    char pad0[0x74 - 4];
    Stub stub74;
    char pad1[0xbc - 0x75];
    char flagBC;
};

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
    virtual void ShowScene(unsigned int sceneId);
    virtual void CloseScene(int sceneId);
    virtual void HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual SceneObject* Scene(int sceneId);
    int pad0[0x47];
    ScaleformManager* scaleformManager;
    bool HandleMessage_ShowDialogBoxMessage(void* message);
};
}

// FUNCTION: 0x0060BB60
bool GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage(void* message)
{
    SceneObject* s = Scene(0x1e);
    if (s != 0) {
        if (!s->flagBC) {
            s->vf14();
        }
        void* addr = s->stub74.GetAddress_0xC();
        GuiMovie* movie = scaleformManager->FindMovie(addr);
        if (movie != 0) {
            movie->Invoke("PopupLayer.ShowDialogBoxFromGame", 0, 0, 0);
        }
    }
    return true;
}
