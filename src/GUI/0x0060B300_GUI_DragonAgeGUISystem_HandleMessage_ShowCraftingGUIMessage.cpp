#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SetFullScreenGUIMessage {
public:
    int pad[8];
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
};

class MsgSlot {
public:
    int pad[8];
    MsgSlot() {}
    ~MsgSlot();
};

__forceinline void* AddrOf(const SetFullScreenGUIMessage& m) { return (void*)&m; }

class GUIChild {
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
    virtual void vf54(void* x);
};

class GUIScene {
public:
    char pad0[0xbc];
    bool unkBC;
    char pad1[3];
    GUIChild child;
};

struct CraftingMessage {
    int unk0;
    void* unk4;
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
    virtual bool CloseScene(int sceneId);
    virtual void HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual void* Scene(int sceneId);
    bool HandleMessage_SetFullScreenGUIMessage(void* message);
    bool HandleMessage_ShowCraftingGUIMessage(void* message);
};
}

// FUNCTION: 0x0060B300
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage(void* message)
{
    GUIScene* scene = (GUIScene*)Scene(0x26);
    if (scene != 0) {
        void* arg = ((CraftingMessage*)message)->unk4;
        scene->child.vf54(arg);
        if (!scene->unkBC) {
            std::wstring name(L"Crafting");
            HandleMessage_SetFullScreenGUIMessage(AddrOf(SetFullScreenGUIMessage(name)));
        }
    }
    return true;
}
