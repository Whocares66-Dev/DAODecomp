
// best attempt, score 20 (0 = match), Claude Haiku 5.5: score 20 (0=match), 16 checks. Only diff: +0xb7..+0xc7 second branch. Original calls FromName(name) on temp at esp+0x14 with no EH state set, then push eax, then state=1 store, then HandleMessage_SetFullScreenGUIMessage. Mine stores state=1 before the FromName call because a local with a dtor gets its EH state at declaration. Tried: declaring SetFullScreenGUIMessage(wstring*) as a ctor (state after call, but register swap returns and score 94), temporary SetFullScreenGUIMessage().FromName (score 27). Suspect FromName is really a ctor-like call that leaves a pointer in eax (the library says ctor at 0x605DB0), so the source is some form we have not found. Everything else matches: frame, cookie, vftable-store Hide branch, fullScreens check (via a ECDynArray::Size() ternary, which gives the sar/je), register allocation (name in edi, id in ebx), and the Stub::DestroyMessage dtor call with ecx=esp+0x10. Note: SetFullScreenGUIMessage stand-in is {dtor; FromName; int pad0[8]} (0x20 bytes); HideFullScreenGUIMessage uses the library Message layout (GetType, Clone, InitType, vf0C, ~Message, Read_UInt).
namespace std {
template <class T>
class vector {
public:
    int pad[4];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* Back();
    int Size() { return first == 0 ? 0 : last - first; }
    int unk0;
    T* first;
    T* last;
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class HideFullScreenGUIMessage : public Messages::Message {
public:
};

class SetFullScreenGUIMessage {
public:
    SetFullScreenGUIMessage(std::wstring* name);
    ~SetFullScreenGUIMessage();
    void* SetFullScreenGUIMessage_FromName(std::wstring* name);
    int pad0[8];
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
    virtual int SceneIdByName(std::wstring* name);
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
    virtual void ShowAchievementUnlocked();
    virtual void MouseOverInterface();
    virtual void GetSelectionBox();
    virtual void PlayGUISound(int row, void* column);
    virtual void PlaySound(void* eventName);
    virtual void vf12C();
    virtual void vf130();
    virtual void OnGameModeChanged();
    virtual void PrintMovieHierarchy();
    virtual void IsMovieOnStage();
    virtual void CallFunctionOnMovie();
    virtual void PlayOutroByName();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void ShowFadeMap();
    virtual void CloseFadeMap();
    virtual void ShowLevelUp();
    virtual void CloseLevelUp();
    char pad0[0x1e0];
    ECBase::ECDynArray<unsigned int> fullScreens;

    bool HandleMessage_ToggleFullScreenGUIMessage(void* message);
    bool HandleMessage_HideFullScreenGUIMessage(void* message);
    bool HandleMessage_SetFullScreenGUIMessage(void* message);
};
}

// FUNCTION: 0x0060F2A0
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage(void* message)
{
    char* p = (char*)message + 4;
    unsigned int id = (unsigned int)SceneIdByName((std::wstring*)p);
    if (id != 0xffffffff) {
        ECBase::ECDynArray<unsigned int>* arr = &fullScreens;
        if (arr->Size() != 0) {
            if (*arr->Back() == (unsigned int)id) {
                HideFullScreenGUIMessage msg;
                HandleMessage_HideFullScreenGUIMessage(&msg);
                return true;
            }
        }
        HandleMessage_SetFullScreenGUIMessage(&SetFullScreenGUIMessage((std::wstring*)p));
        return true;
    }
    return false;
}

