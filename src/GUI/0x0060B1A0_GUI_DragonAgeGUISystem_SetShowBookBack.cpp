#include <windows.h>

namespace GUI {
class GUIScene;

class GUIBookback {
public:
    void SetShowContents(bool show);
};

class DragonAgeGUISystem;
}

class ScreenFade {
public:
    void SetBlurState(int mode);
};

class CClientExoApp {
public:
    char pad0[0x154];
    ScreenFade* screenFade;
};

extern CClientExoApp* g_clientExoApp;

// stand-in for the object at DragonAgeGUISystem+0x268
class Sub268 {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(bool show);
};

namespace GUI {
class GUIScene {
public:
    virtual void vf0();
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
    virtual void CacheScene(int sceneId);
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual GUIScene* Scene(int sceneId);
    virtual void SetShowBookBack(bool show);
    virtual bool GetShowBookBack();

    char pad0[0x264];
    Sub268 field268;
};
}

// FUNCTION: 0x0060B1A0
void GUI::DragonAgeGUISystem::SetShowBookBack(bool show)
{
    field268.vf54(show);
    if (!show) {
        GUIBookback* b = (GUIBookback*)Scene(0x3b);
        if (b != 0) {
            b->SetShowContents(false);
        }
    }
    g_clientExoApp->screenFade->SetBlurState(!show);
}
