#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class GUIJournal {
public:
    void GoToCodex(void* codex);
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
    virtual void* Scene(int key);
    bool HandleMessage_GoToCodexMessage(void* message);
};
}

// FUNCTION: 0x00606910
bool GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage(void* message)
{
    GUIJournal* journal = (GUIJournal*)Scene(9);
    if (journal != 0) {
        journal->GoToCodex((char*)message + 4);
    }
    struct JournalName {
        int storage[7];
        __forceinline JournalName() { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(L"Journal"); }
        __forceinline ~JournalName() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
        __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    } name;
    {
        Messages::Send(&SetFullScreenGUIMessage(name.value()), this);
    }
    return true;
}







