class Stub {
public:
    int* GetAddress_0xC();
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
    virtual void Scene();
    virtual void SetShowBookBack(bool show);
    virtual bool GetShowBookBack();
    virtual void ShowHud();
    virtual void CloseHud();
    virtual void HideHud();

    int pad0[(0x1b4 - 4) / 4];
    ::Stub unk1B4;

    void SetGuiHighlight(unsigned int index, bool highlight, int arg);
    void SetAllGuiHighlights(bool on);
};
}

// FUNCTION: 0x0060EAE0
void GUI::DragonAgeGUISystem::SetAllGuiHighlights(bool on)
{
    int* p = unk1B4.GetAddress_0xC();
    unsigned int count;
    if (p[1] == 0) {
        count = 0;
    } else {
        count = (unsigned int)((p[2] - p[1]) >> 2);
    }
    unsigned int index = 0;
    if (count > 0) {
        do {
            SetGuiHighlight(index, on, 0);
            index = index + 1;
        } while (index < count);
    }
}
