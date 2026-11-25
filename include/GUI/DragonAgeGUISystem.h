#pragma once
// GUI::DragonAgeGUISystem (sizeof 0x278): the game's GUI system, derived from GUISystem (0x134). Copy constructor 0x00610660
// (builds the base with GUISystem's default constructor 0x00524240), destructor 0x00610B60, Clone 0x006116B0.
// The base ends at 0x134 and the first member is at 0x138; the 4 bytes between are untouched by the constructor, copy
// constructor and destructor (field134).
#include "GUI/GUISystem.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"
namespace GUI {
class DragData;
class HighlightInfo;
class GuiMovie;
class DragonAgeGUISystem : public GUISystem {
public:
    DAO_DECLARE_CLASS_INFO(GUISystem::StaticClassInfo())
    virtual Messages::ClassInfo* GetClassInfo();  // slot 0, 0x00610B10
    virtual void* Clone();  // slot 1, 0x006116B0
    virtual int RegisterClass();  // slot 2, 0x00616990
    virtual void RegisterMessageHandlers();  // slot 3, 0x00616780
    virtual ~DragonAgeGUISystem();  // slot 4, 0x00611720 (deleting; body 0x00610B60)
    virtual bool Initialize(void* arg);  // slot 5, 0x0060AE60
    virtual void Shutdown();  // slot 7 0x006065B0
    virtual void CacheInGameScenes();  // slot 9 0x006065C0
    virtual void Unload();  // slot 10 0x0060EBD0
    virtual void ShowScene();  // slot 13 
    virtual bool CloseScene(int sceneId);  // slot 14 0x00606650
    virtual bool HideScene(int sceneId);  // slot 15 0x006066F0
    virtual void PopAllFullScreens();  // slot 16 0x0060F240
    virtual void InvokeOnScene(int sceneId, ECBase::ECString* function, ECBase::ECString* argument);  // slot 22 0x0060EBF0
    virtual void SetShowBookBack(bool show);  // slot 25 0x0060B1A0
    virtual bool GetShowBookBack();  // slot 26 0x00610B50
    virtual void ShowHud();  // slot 27 0x00606CA0
    virtual void CloseHud();  // slot 28 0x00606CF0
    virtual void HideHud();  // slot 29 0x00606D50
    virtual void ShowStartMenu();  // slot 30 0x00610820
    virtual void CloseStartMenu();  // slot 31 0x00610830
    virtual void ShowLoading();  // slot 32 0x00610840
    virtual void CloseLoading();  // slot 33 0x00610850
    virtual void ShowConversation();  // slot 34 0x00610860
    virtual void CloseConversation();  // slot 35 0x00610870
    virtual void ShowSlideshow();  // slot 36 0x00610880
    virtual void CloseSlideshow();  // slot 37 0x00610890
    virtual void ShowCutscene();  // slot 38 0x006108A0
    virtual void CloseCutscene();  // slot 39 0x006108B0
    virtual void ShowContextMenu();  // slot 40 0x006108C0
    virtual void CloseContextMenu();  // slot 41 0x006108D0
    virtual void ShowSceneId2();  // slot 42 0x006108E0
    virtual void CloseSceneId2();  // slot 43 0x006108F0
    virtual void ShowInventory();  // slot 44 0x00610900
    virtual void CloseInventory();  // slot 45 0x00610910
    virtual void ShowJournal();  // slot 46 0x00610920
    virtual void CloseJournal();  // slot 47 0x00610930
    virtual void ShowSpellsTalents();  // slot 48 0x00610940
    virtual void CloseSpellsTalents();  // slot 49 0x00610950
    virtual void ShowSkills();  // slot 50 0x00610960
    virtual void CloseSkills();  // slot 51 0x00610970
    virtual void ShowOptions();  // slot 52 0x00610980
    virtual void CloseOptions();  // slot 53 0x00610990
    virtual void ShowMap();  // slot 54 0x006109A0
    virtual void CloseMap();  // slot 55 0x006109B0
    virtual void ShowWorldMap();  // slot 56 0x006109C0
    virtual void CloseWorldMap();  // slot 57 0x006109D0
    virtual void ShowCharacterRecord();  // slot 58 0x00610A00
    virtual void CloseCharacterRecord();  // slot 59 0x00610A10
    virtual void ShowCharGen();  // slot 60 0x00610A20
    virtual void CloseCharGen();  // slot 61 0x00610A30
    virtual void ShowChanters();  // slot 62 0x00610A60
    virtual void CloseChanters();  // slot 63 0x00610A70
    virtual void ShowDeathScreen();  // slot 64 0x00610A80
    virtual bool CloseDeathScreen();  // slot 65 0x00610A90
    virtual bool ShowTactics();  // slot 66 0x00610AA0
    virtual bool CloseTactics();  // slot 67 0x00610AB0
    virtual void SetDefaultCursorName(const ECBase::ECString& name);  // slot 69 0x0060BBC0
    virtual bool ShowAchievementUnlocked(void* a, void* b, void* icon, float d);  // slot 70 0x00606690
    virtual void OnGameModeChanged();  // slot 77 0x0060BC60
    virtual void PrintMovieHierarchy(void* movieName);  // slot 78 0x00606C70
    virtual bool IsMovieOnStage(const void* movieName, const void* name);  // slot 79 0x0060C920
    virtual void CallFunctionOnMovie(void* name, void* a, void* b);  // slot 80 0x0060C990
    virtual void ShowFadeMap();  // slot 85 0x006109E0
    virtual void CloseFadeMap();  // slot 86 0x006109F0
    virtual void ShowLevelUp();  // slot 87 0x00610A40
    virtual void CloseLevelUp();  // slot 88 0x00610A50
    virtual bool ShowPartyPicker();  // slot 89 0x00610AC0
    virtual bool ClosePartyPicker();  // slot 90 0x00610AD0

    float* ClampToMapRadius(float* out, float x, float y, float cx, float cy, float radius, bool* inside);  // 0x0060BDE0
    DragonAgeGUISystem(const DragonAgeGUISystem& other);  // 0x00610660
    static void FinishFullScreenGUIForMode();  // 0x0060B200
    bool HandleMessage_CycleFullScreenGUILeftMessage(void* message);  // 0x006117B0
    bool HandleMessage_CycleFullScreenGUIRightMessage(void* message);  // 0x00611890
    bool HandleMessage_DialogBoxClosedMessage(void* message);  // 0x0060FB50
    bool HandleMessage_DisplayContextMenuMessage(void* message);  // 0x00606750
    bool HandleMessage_DisplayLastFullScreenGUIMessage(int message);  // 0x00611780
    bool HandleMessage_ForceInventoryRefreshMessage(void* message);  // 0x00606C40
    bool HandleMessage_GoToCodexMessage(void* message);  // 0x00606910
    bool HandleMessage_GoToForgotPasswordMessage(void* message);  // 0x00606B00
    bool HandleMessage_GoToGuiWithFollowerMessage(void* message);  // 0x0060B430
    bool HandleMessage_GoToItemMessage(void* message);  // 0x00606A70
    bool HandleMessage_GoToJournalPRCTabMessage(void* message);  // 0x006069C0
    bool HandleMessage_GoToLevelUpMessage(void* message);  // 0x0060C700
    bool HandleMessage_GoToQuestMessage(void* message);  // 0x00606860
    bool HandleMessage_GoToStoreMessage(void* message);  // 0x0060B4D0
    bool HandleMessage_HideCharGenGUIMessage(void* message);  // 0x006067B0
    bool HandleMessage_HideContainerGUIMessage(void* message);  // 0x006067C0
    bool HandleMessage_HideContextMenuMessage(void* message);  // 0x00606760
    bool HandleMessage_HideCraftingGUIMessage(void* message);  // 0x0060B3C0
    bool HandleMessage_HideFullScreenGUIMessage(void* message);  // 0x0060B2E0
    bool HandleMessage_HideGUIScreenMessage(void* message);  // 0x0060FAF0
    bool HandleMessage_HideInventoryGUIMessage(void* message);  // 0x00606770
    bool HandleMessage_HideJournalGUIMessage(void* message);  // 0x00606790
    bool HandleMessage_InvokeCallbackMessage(void* message);  // 0x0060ED40
    bool HandleMessage_PopGUIScreenMessage(void* message);  // 0x0060F270
    bool HandleMessage_PushGUIScreenMessage(void* message);  // 0x00610D20
    bool HandleMessage_SelectNextCharacterMessage(int message);  // 0x0060F3B0
    bool HandleMessage_SelectPreviousCharacterMessage(void* message);  // 0x0060F3C0
    bool HandleMessage_SetFullScreenGUIMessage(void* message);  // 0x0060B260
    bool HandleMessage_SetSoundSetMessage(void* message);  // 0x0060B9C0
    bool HandleMessage_ShowCharGenGUIMessage(void* message);  // 0x006067A0
    bool HandleMessage_ShowContainerGUIMessage(void* message);  // 0x0060C670
    bool HandleMessage_ShowCraftingGUIMessage(void* message);  // 0x0060B300
    bool HandleMessage_ShowDialogBoxMessage(void* message);  // 0x0060BB60
    bool HandleMessage_ShowInventoryGUIMessage(void* message);  // 0x0060C530
    bool HandleMessage_ShowItemSplitDialogMessage(void* message);  // 0x0060B960
    bool HandleMessage_ShowJournalGUIMessage(void* message);  // 0x00606780
    bool HandleMessage_StartDraggingMessage(void* message);  // 0x0060F3D0
    bool HandleMessage_StopDraggingMessage(void* message);  // 0x0060F5E0
    bool HandleMessage_TestSoundSetMessage(void* message);  // 0x0060BA20
    bool HandleMessage_ToggleFullScreenGUIMessage(void* message);  // 0x0060F2A0
    bool HandleMessage_ToggleMainInterfaceMessage(void* message);  // 0x00606720
    static bool __stdcall HandleMessage_UpdateFloatyLayerStageSizeMessage(void* message);  // 0x00606840
    void HideAndUnstack(int sceneId);  // 0x0060FAC0
    int IsFullScreenPanelShown();  // 0x00606DB0
    void PopFullScreen();  // 0x0060F1E0
    void RegisterHandler_CycleFullScreenGUILeftMessage();  // 0x00613980
    void RegisterHandler_CycleFullScreenGUIRightMessage();  // 0x006138D0
    void RegisterHandler_DialogBoxClosedMessage();  // 0x0060FF50
    void RegisterHandler_DisplayContextMenuMessage();  // 0x0060CD20
    void RegisterHandler_DisplayLastFullScreenGUIMessage();  // 0x00613820
    void RegisterHandler_ForceInventoryRefreshMessage();  // 0x0060DCF0
    void RegisterHandler_GoToCodexMessage();  // 0x0060D580
    void RegisterHandler_GoToForgotPasswordMessage();  // 0x0060DA00
    void RegisterHandler_GoToForumsMessage();  // 0x0060D8E0
    void RegisterHandler_GoToGuiWithFollowerMessage();  // 0x0060D7C0
    void RegisterHandler_GoToItemMessage();  // 0x0060D6A0
    void RegisterHandler_GoToJournalPRCTabMessage();  // 0x0060D610
    void RegisterHandler_GoToLevelUpMessage();  // 0x0060D730
    void RegisterHandler_GoToOnlineProfileMessage();  // 0x0060D970
    void RegisterHandler_GoToQuestMessage();  // 0x0060D4F0
    void RegisterHandler_GoToStoreMessage();  // 0x0060D850
    void RegisterHandler_HideCharGenGUIMessage();  // 0x0060D150
    void RegisterHandler_HideContainerGUIMessage();  // 0x0060D3D0
    void RegisterHandler_HideContextMenuMessage();  // 0x0060CDD0
    void RegisterHandler_HideCraftingGUIMessage();  // 0x0060D290
    void RegisterHandler_HideFullScreenGUIMessage();  // 0x0060CC70
    void RegisterHandler_HideGUIScreenMessage();  // 0x0060FEA0
    void RegisterHandler_HideInventoryGUIMessage();  // 0x0060CF10
    void RegisterHandler_HideJournalGUIMessage();  // 0x0060D030
    void RegisterHandler_InvokeCallbackMessage();  // 0x0060F130
    void RegisterHandler_PopGUIScreenMessage();  // 0x0060F6E0
    void RegisterHandler_PushGUIScreenMessage();  // 0x00611600
    void RegisterHandler_SelectNextCharacterMessage();  // 0x0060F840
    void RegisterHandler_SelectPreviousCharacterMessage();  // 0x0060F8F0
    void RegisterHandler_SetFullScreenGUIMessage();  // 0x0060CB10
    void RegisterHandler_SetSoundSetMessage();  // 0x0060DBB0
    void RegisterHandler_ShowCharGenGUIMessage();  // 0x0060D0C0
    void RegisterHandler_ShowContainerGUIMessage();  // 0x0060D340
    void RegisterHandler_ShowCraftingGUIMessage();  // 0x0060D1E0
    void RegisterHandler_ShowDialogBoxMessage();  // 0x0060DA90
    void RegisterHandler_ShowInventoryGUIMessage();  // 0x0060CE80
    void RegisterHandler_ShowItemSplitDialogMessage();  // 0x0060DB20
    void RegisterHandler_ShowJournalGUIMessage();  // 0x0060CFA0
    void RegisterHandler_StartDraggingMessage();  // 0x0060F9A0
    void RegisterHandler_StopDraggingMessage();  // 0x0060FA30
    void RegisterHandler_TestSoundSetMessage();  // 0x0060DC60
    void RegisterHandler_ToggleFullScreenGUIMessage();  // 0x0060F790
    void RegisterHandler_ToggleMainInterfaceMessage();  // 0x0060CBC0
    void RegisterHandler_UpdateFloatyLayerStageSizeMessage();  // 0x0060D460
    void SelectDefaultCharacter();  // 0x0060C890
    void SetAllGuiHighlights(bool on);  // 0x0060EAE0
    void SetFollowerForGui(int followerId);  // 0x00606C60
    void SetGuiHighlight(unsigned index, bool highlight, int arg);  // 0x0060EA60
    void SetSelectedChar(unsigned int creatureId);  // 0x0060C830
    void ShowAndPushScene(unsigned int sceneId);  // 0x00610CE0
    void ShowOnlyFullScreen(unsigned int sceneId);  // 0x00611740
    bool ShowPendingDialogBox();  // 0x0060BA80
    bool ShowPopup(void* popupData);  // 0x00606BD0

    int field134;  // +0x134
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;  // +0x138
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr148;  // +0x148
    int field158;  // +0x158
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> selectedChar;  // +0x15C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr16c;  // +0x16C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr194;  // +0x194
    SmartData::Attribute<DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1a4;  // +0x1A4
    SmartData::Attribute<ECBase::ECDynArray<HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b4;  // +0x1B4
    int lastRingFullScreen;  // +0x1D0
    ECBase::ECDynArray<unsigned int> fullScreenRing;  // +0x1D4
    ECBase::ECDynArray<unsigned int> fullScreens;  // +0x1E4
    unsigned int followerForGui;  // +0x1F4
    bool mainInterfaceOn;  // +0x1F8
    bool popupPending;  // +0x1F9
    bool dialogBoxUp;  // +0x1FA
    ECBase::ECString str1fc;  // +0x1FC
    ECBase::ECString str218;  // +0x218
    GuiMovie* tooltipMovie;  // +0x234
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr238;  // +0x238
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr248;  // +0x248
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr258;  // +0x258
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr268;  // +0x268
};
}
