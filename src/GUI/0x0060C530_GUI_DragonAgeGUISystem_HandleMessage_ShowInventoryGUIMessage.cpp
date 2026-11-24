#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

__forceinline void ConstructLocal(ECBase::ECString* p, const wchar_t* s) { p->ECBase::ECString::ECString(s); }
// Preserve the original integer-aligned local storage without VC8 treating
// the verified string header's character array as a new /GS buffer.
template<class T> class LocalObject {
    int storage[sizeof(T) / sizeof(int)];
public:
    template<class A> __forceinline LocalObject(const A& arg) { ConstructLocal((T*)storage, arg); }
    __forceinline ~LocalObject() { ((T*)storage)->T::~T(); }
    __forceinline T* get() { return (T*)storage; }
};
namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void RegisterToken(void* name, void* value);
};
}

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

struct ShowInventoryGUIMessage {
    int unk0;
    bool flag4;
    char pad5[3];
    unsigned int objectId;
    unsigned char unkC;
};

namespace GUI {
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
    virtual void vf54(int arg);
};

class GUIScene {
public:
    char pad0[0x22c];
    GUIChild child22C;
    char pad1[0x1c];
    GUIChild child24C;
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
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual int Scene(int key);
    bool HandleMessage_ShowInventoryGUIMessage(ShowInventoryGUIMessage* message);
    bool HandleMessage_SetFullScreenGUIMessage(void* message);
};
}

// FUNCTION: 0x0060C530
bool GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage(ShowInventoryGUIMessage* message)
{
    GUIScene* scene = (GUIScene*)Scene(8);
    if (scene != 0) {
        if (message->flag4) {
            char* obj = (char*)g_clientExoApp->GetObjectById(message->objectId);
            if (obj != 0) {
                LocalObject<ECBase::ECString> name(L"Container");
                SmartData::TokenManager::Get()->RegisterToken(name.get(), obj + 0x18);
            }
            scene->child22C.vf54(1);
            scene->child24C.vf54(message->unkC);
        } else {
            scene->child22C.vf54(0);
        }
    }
    LocalObject<ECBase::ECString> inv(L"Inventory");
    HandleMessage_SetFullScreenGUIMessage(&SetFullScreenGUIMessage(*inv.get()));
    return true;
}

