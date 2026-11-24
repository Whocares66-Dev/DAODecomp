#include "SetFullScreenGUIMessage.h"

namespace Messages {
bool Send(void* param_1, void* param_2);
}

// Integer storage keeps VC8 from adding a buffer cookie for the header's opaque bytes.
class JournalName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline JournalName(const wchar_t* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~JournalName() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline const ECBase::ECString& Get() const {
        return *(const ECBase::ECString*)storage;
    }
};
namespace GUI {
class GUIJournal {
public:
    void GoToQuest(void* quest, unsigned char completed);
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
    bool HandleMessage_GoToQuestMessage(void* message);
};
}

// FUNCTION: 0x00606860
bool GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage(void* message)
{
    GUIJournal* journal = (GUIJournal*)Scene(9);
    if (journal != 0) {
        journal->GoToQuest((char*)message + 4, *((unsigned char*)message + 0x20));
    }
    JournalName name(L"Journal");
    {
        Messages::Send(&SetFullScreenGUIMessage(name.Get()), this);
    }
    return true;
}
