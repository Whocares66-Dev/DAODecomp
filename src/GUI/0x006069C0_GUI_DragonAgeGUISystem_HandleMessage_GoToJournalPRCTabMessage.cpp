#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

__forceinline void* operator new(unsigned int, void* storage, int) { return storage; }

template<class T> class LocalObject {
    int storage[sizeof(T) / sizeof(int)];
public:
    template<class A> __forceinline LocalObject(const A& arg) { new (storage, 0) T(arg); }
    __forceinline ~LocalObject() { get().T::~T(); }
    __forceinline T& get() { return *reinterpret_cast<T*>(storage); }
};
namespace Messages {
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class GUIJournal {
public:
    void GoToJournalPRCTab(void* contentId);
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
    virtual void* Scene(int sceneId);
    virtual void SetShowBookBack(bool show);
    virtual bool GetShowBookBack();
    virtual void ShowHud();
    virtual void CloseHud();
    virtual void HideHud();
    virtual void ShowStartMenu();
    virtual void CloseStartMenu();
    virtual void ShowLoading();
    virtual void CloseLoading();
    virtual void ShowConversation();
    virtual void CloseConversation();
    virtual void ShowSlideshow();
    virtual void CloseSlideshow();
    virtual void ShowCutscene();
    virtual void CloseCutscene();
    virtual void ShowContextMenu();
    virtual void CloseContextMenu();
    virtual void ShowSceneId2();
    virtual void CloseSceneId2();
    virtual void ShowInventory();
    virtual void CloseInventory();
    virtual void ShowJournal();
    virtual void CloseJournal();
    virtual void ShowSpellsTalents();
    virtual void CloseSpellsTalents();
    virtual void ShowSkills();
    virtual void CloseSkills();
    virtual void ShowOptions();
    virtual void CloseOptions();
    virtual void ShowMap();
    virtual void CloseMap();
    virtual void ShowWorldMap();
    virtual void CloseWorldMap();
    virtual void ShowCharacterRecord();
    virtual void CloseCharacterRecord();
    virtual void ShowCharGen();
    virtual void CloseCharGen();
    virtual void ShowChanters();
    virtual void CloseChanters();
    virtual void ShowDeathScreen();
    virtual bool CloseDeathScreen();
    virtual bool ShowTactics();
    virtual bool CloseTactics();
    virtual void SetCursor();
    virtual void SetDefaultCursorName(void* name);
    virtual bool ShowAchievementUnlocked(void* a, void* b, void* icon, float d);
    bool HandleMessage_HideGUIScreenMessage(void* message);
    bool HandleMessage_HideCharGenGUIMessage(void* message);
    bool HandleMessage_GoToJournalPRCTabMessage(void* message);
};
}

// FUNCTION: 0x006069C0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage(void* message)
{
    GUI::GUIJournal* journal = (GUI::GUIJournal*)Scene(9);
    if (journal != 0) {
        journal->GoToJournalPRCTab((char*)message + 4);
    }
    LocalObject<ECBase::ECString> name(L"Journal");
    {
        Messages::Send(&SetFullScreenGUIMessage(name.get()), this);
    }
    return true;
}
