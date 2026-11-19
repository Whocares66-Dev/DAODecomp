namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SetFullScreenGUIMessage {
public:
    int pad0[8];
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
};

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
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
    std::wstring name(L"Journal");
    {
        Messages::Send(&SetFullScreenGUIMessage(name), this);
    }
    return true;
}
