namespace std {
template<class T> struct vector {
    T* first; T* last; T* end; int unk0C;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class LocString {
public:
    unsigned char EnsureResolved();
};

class PopupSubObject {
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
    virtual void vf54(int arg);
};

namespace GUI {
class GUIPopupLayer {
public:
    void SetPopupData(void* popupData);
    int pad0[0x4c];
    PopupSubObject sub130;
};
}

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
    virtual int SceneIdByName(void* name);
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
    virtual GUIPopupLayer* Scene(int key);
    char pad0[0x1e0];
    std::vector<void*> fullScreens;
    unsigned int followerForGui;
    bool mainInterfaceOn;
    bool popupPending;
    bool dialogBoxUp;

    bool ShowPopup(void* popupData);
};
}

// FUNCTION: 0x00606BD0
bool GUI::DragonAgeGUISystem::ShowPopup(void* popupData)
{
    bool result = false;
    if (!popupPending && !dialogBoxUp) {
        LocString* s = (LocString*)((char*)popupData + 0x28);
        if (s->EnsureResolved()) {
            result = true;
            popupPending = true;
            GUIPopupLayer* layer = Scene(0x1e);
            if (layer != 0) {
                layer->SetPopupData(popupData);
                layer->sub130.vf54(1);
            }
        }
    }
    return result;
}
