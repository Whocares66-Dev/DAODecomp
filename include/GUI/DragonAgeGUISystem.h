#pragma once
#include "NoWinClassMacros.h"
// GUI::DragonAgeGUISystem (sizeof 0x278): the game's GUI system, derived from
// GUISystem (0x134). Copy constructor 0x00610660 (builds the base with
// GUISystem's default constructor 0x00524240), destructor 0x00610B60, Clone
// 0x006116B0. The base ends at 0x134 and the first member is at 0x138; the 4
// bytes between are untouched by the constructor, copy constructor and
// destructor (field134).
#include "GUI/GUISystem.h"
#include "Math/Vector4f.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "GUI/DragData.h"
#include "GUI/HighlightInfo.h"
#include "CClientExoApp.h"
class PopupData;
namespace ECBase
{
class ECString;
}
namespace ECBase
{
template <class T> class ECDynArray;
}
class CycleFullScreenGUILeftMessage;
class CycleFullScreenGUIRightMessage;
class DisplayContextMenuMessage;
class DisplayLastFullScreenGUIMessage;
class HideContextMenuMessage;
class HideCraftingGUIMessage;
class HideFullScreenGUIMessage;
class HideGUIScreenMessage;
class PopGUIScreenMessage;
class PushGUIScreenMessage;
class SelectNextCharacterMessage;
class SelectPreviousCharacterMessage;
class SetFullScreenGUIMessage;
class SetSoundSetMessage;
class ShowCraftingGUIMessage;
class ToggleFullScreenGUIMessage;
class ToggleMainInterfaceMessage;
namespace GUI
{
class DialogBoxClosedMessage;
}
namespace GUI
{
class ForceInventoryRefreshMessage;
}
namespace GUI
{
class GoToCodexMessage;
}
namespace GUI
{
class GoToForgotPasswordMessage;
}
namespace GUI
{
class GoToForumsMessage;
}
namespace GUI
{
class GoToGuiWithFollowerMessage;
}
namespace GUI
{
class GoToItemMessage;
}
namespace GUI
{
class GoToJournalPRCTabMessage;
}
namespace GUI
{
class GoToLevelUpMessage;
}
namespace GUI
{
class GoToOnlineProfileMessage;
}
namespace GUI
{
class GoToQuestMessage;
}
namespace GUI
{
class GoToStoreMessage;
}
namespace GUI
{
class HideCharGenGUIMessage;
}
namespace GUI
{
class HideContainerGUIMessage;
}
namespace GUI
{
class HideInventoryGUIMessage;
}
namespace GUI
{
class HideJournalGUIMessage;
}
namespace GUI
{
class InvokeCallbackMessage;
}
namespace GUI
{
class ShowCharGenGUIMessage;
}
namespace GUI
{
class ShowContainerGUIMessage;
}
namespace GUI
{
class ShowDialogBoxMessage;
}
namespace GUI
{
class ShowInventoryGUIMessage;
}
namespace GUI
{
class ShowItemSplitDialogMessage;
}
namespace GUI
{
class ShowJournalGUIMessage;
}
namespace GUI
{
class StartDraggingMessage;
}
namespace GUI
{
class StopDraggingMessage;
}
namespace GUI
{
class TestSoundSetMessage;
}
namespace GUI
{
class UpdateFloatyLayerStageSizeMessage;
}
class GuiMovie;
namespace GUI
{
class DragonAgeGUISystem : public GUISystem
{
  public:
    static DragonAgeGUISystem *FromClient(CClientExoApp &app)
    {
        return static_cast<DragonAgeGUISystem *>(app.GetGUISystem());
    }
    DAO_DECLARE_CLASS_INFO(GUISystem::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();    // slot 0, 0x00610B10
    virtual SmartData::SmartObject *Clone();        // slot 1, 0x006116B0
    virtual void RegisterClass();                   // slot 2, 0x00616990
    virtual void RegisterMessageHandlers();         // slot 3, 0x00616780
    virtual ~DragonAgeGUISystem();                  // slot 4, 0x00611720 (deleting; body
                                                    // 0x00610B60)
    virtual bool Initialize(ECBase::ECString *arg); // slot 5, 0x0060AE60
    virtual bool Shutdown();                        // slot 7 0x006065B0
    virtual void CacheInGameScenes();               // slot 9 0x006065C0
    virtual void Unload();                          // slot 10 0x0060EBD0
    virtual bool ShowScene(int sceneId);            // slot 13 0x0060AEB0 (one argument, ret 4, returns al)
    virtual bool CloseScene(int sceneId);           // slot 14 0x00606650
    virtual bool HideScene(int sceneId);            // slot 15 0x006066F0
    virtual void PopAllFullScreens();               // slot 16 0x0060F240
    virtual void InvokeOnScene(int sceneId, const ECBase::ECString &function,
                               const ECBase::ECString &argument);    // slot 22 0x0060EBF0
    virtual void SetShowBookBack(bool show);                         // slot 25 0x0060B1A0
    virtual bool GetShowBookBack();                                  // slot 26 0x00610B50
    virtual void ShowHud();                                          // slot 27 0x00606CA0
    virtual void CloseHud();                                         // slot 28 0x00606CF0
    virtual void HideHud();                                          // slot 29 0x00606D50
    virtual void ShowStartMenu();                                    // slot 30 0x00610820
    virtual void CloseStartMenu();                                   // slot 31 0x00610830
    virtual void ShowLoading();                                      // slot 32 0x00610840
    virtual void CloseLoading();                                     // slot 33 0x00610850
    virtual void ShowConversation();                                 // slot 34 0x00610860
    virtual void CloseConversation();                                // slot 35 0x00610870
    virtual void ShowSlideshow();                                    // slot 36 0x00610880
    virtual void CloseSlideshow();                                   // slot 37 0x00610890
    virtual void ShowCutscene();                                     // slot 38 0x006108A0
    virtual void CloseCutscene();                                    // slot 39 0x006108B0
    virtual void ShowContextMenu();                                  // slot 40 0x006108C0
    virtual void CloseContextMenu();                                 // slot 41 0x006108D0
    virtual void ShowSceneId2();                                     // slot 42 0x006108E0
    virtual void CloseSceneId2();                                    // slot 43 0x006108F0
    virtual void ShowInventory();                                    // slot 44 0x00610900
    virtual void CloseInventory();                                   // slot 45 0x00610910
    virtual void ShowJournal();                                      // slot 46 0x00610920
    virtual void CloseJournal();                                     // slot 47 0x00610930
    virtual void ShowSpellsTalents();                                // slot 48 0x00610940
    virtual void CloseSpellsTalents();                               // slot 49 0x00610950
    virtual void ShowSkills();                                       // slot 50 0x00610960
    virtual void CloseSkills();                                      // slot 51 0x00610970
    virtual void ShowOptions();                                      // slot 52 0x00610980
    virtual void CloseOptions();                                     // slot 53 0x00610990
    virtual void ShowMap();                                          // slot 54 0x006109A0
    virtual void CloseMap();                                         // slot 55 0x006109B0
    virtual void ShowWorldMap();                                     // slot 56 0x006109C0
    virtual void CloseWorldMap();                                    // slot 57 0x006109D0
    virtual void ShowCharacterRecord();                              // slot 58 0x00610A00
    virtual void CloseCharacterRecord();                             // slot 59 0x00610A10
    virtual void ShowCharGen();                                      // slot 60 0x00610A20
    virtual void CloseCharGen();                                     // slot 61 0x00610A30
    virtual void ShowChanters();                                     // slot 62 0x00610A60
    virtual void CloseChanters();                                    // slot 63 0x00610A70
    virtual void ShowDeathScreen();                                  // slot 64 0x00610A80
    virtual bool CloseDeathScreen();                                 // slot 65 0x00610A90
    virtual bool ShowTactics();                                      // slot 66 0x00610AA0
    virtual bool CloseTactics();                                     // slot 67 0x00610AB0
    virtual void SetDefaultCursorName(const ECBase::ECString &name); // slot 69 0x0060BBC0
    virtual bool ShowAchievementUnlocked(ECBase::ECString *a, ECBase::ECString *b, ECBase::ECString *icon,
                                         float d);                 // slot 70 0x00606690
    virtual void OnGameModeChanged();                              // slot 77 0x0060BC60
    virtual void PrintMovieHierarchy(ECBase::ECString *movieName); // slot 78 0x00606C70
    virtual bool IsMovieOnStage(const ECBase::ECString *movieName,
                                const ECBase::ECString *name); // slot 79 0x0060C920
    virtual void CallFunctionOnMovie(ECBase::ECString *name, ECBase::ECString *a,
                                     ECBase::ECString *b); // slot 80 0x0060C990
    virtual void ShowFadeMap();                            // slot 85 0x006109E0
    virtual void CloseFadeMap();                           // slot 86 0x006109F0
    virtual void ShowLevelUp();                            // slot 87 0x00610A40
    virtual void CloseLevelUp();                           // slot 88 0x00610A50
    virtual bool ShowPartyPicker();                        // slot 89 0x00610AC0
    virtual bool ClosePartyPicker();                       // slot 90 0x00610AD0

    Math::Vector4f *WorldToMapPosition(Math::Vector4f *out, float x, float y); // 0x0060CA10
    Math::Vector4f *ClampToMapRadius(Math::Vector4f *out, float x, float y, float cx, float cy, float radius,
                                     bool *inside);      // 0x0060BDE0
    DragonAgeGUISystem();                                // 0x00613B40
    DragonAgeGUISystem(const DragonAgeGUISystem &other); // 0x00610660
    // this in ecx: HandleMessage_PopGUIScreenMessage sets it (mov ecx,esi at
    // 0x0060F287); the body does not read it
    void FinishFullScreenGUIForMode();                                      // 0x0060B200
    bool HandleMessage(const ::CycleFullScreenGUILeftMessage &message);     // 0x006117B0
    bool HandleMessage(const ::CycleFullScreenGUIRightMessage &message);    // 0x00611890
    bool HandleMessage(const ::GUI::DialogBoxClosedMessage &message);       // 0x0060FB50
    bool HandleMessage(const ::DisplayContextMenuMessage &message);         // 0x00606750
    bool HandleMessage(const ::DisplayLastFullScreenGUIMessage &message);   // 0x00611780
    bool HandleMessage(const ::GUI::ForceInventoryRefreshMessage &message); // 0x00606C40
    bool HandleMessage(const ::GUI::GoToCodexMessage &message);             // 0x00606910
    bool HandleMessage(const ::GUI::GoToForgotPasswordMessage &message);    // 0x00606B00
    bool HandleMessage(const ::GUI::GoToGuiWithFollowerMessage &message);   // 0x0060B430
    bool HandleMessage(const ::GUI::GoToItemMessage &message);              // 0x00606A70
    bool HandleMessage(const ::GUI::GoToOnlineProfileMessage &message);     // 0x0060B6F0
    bool HandleMessage(const ::GUI::GoToForumsMessage &message);
    bool HandleMessage(const ::GUI::GoToJournalPRCTabMessage &message);          // 0x006069C0
    bool HandleMessage(const ::GUI::GoToLevelUpMessage &message);                // 0x0060C700
    bool HandleMessage(const ::GUI::GoToQuestMessage &message);                  // 0x00606860
    bool HandleMessage(const ::GUI::GoToStoreMessage &message);                  // 0x0060B4D0
    bool HandleMessage(const ::GUI::HideCharGenGUIMessage &message);             // 0x006067B0
    bool HandleMessage(const ::GUI::HideContainerGUIMessage &message);           // 0x006067C0
    bool HandleMessage(const ::HideContextMenuMessage &message);                 // 0x00606760
    bool HandleMessage(const ::HideCraftingGUIMessage &message);                 // 0x0060B3C0
    bool HandleMessage(const ::HideFullScreenGUIMessage &message);               // 0x0060B2E0
    bool HandleMessage(const ::HideGUIScreenMessage &message);                   // 0x0060FAF0
    bool HandleMessage(const ::GUI::HideInventoryGUIMessage &message);           // 0x00606770
    bool HandleMessage(const ::GUI::HideJournalGUIMessage &message);             // 0x00606790
    bool HandleMessage(const ::GUI::InvokeCallbackMessage &message);             // 0x0060ED40
    bool HandleMessage(const ::PopGUIScreenMessage &message);                    // 0x0060F270
    bool HandleMessage(const ::PushGUIScreenMessage &message);                   // 0x00610D20
    bool HandleMessage(const ::SelectNextCharacterMessage &message);             // 0x0060F3B0
    bool HandleMessage(const ::SelectPreviousCharacterMessage &message);         // 0x0060F3C0
    bool HandleMessage(const ::SetFullScreenGUIMessage &message);                // 0x0060B260
    bool HandleMessage(const ::SetSoundSetMessage &message);                     // 0x0060B9C0
    bool HandleMessage(const ::GUI::ShowCharGenGUIMessage &message);             // 0x006067A0
    bool HandleMessage(const ::GUI::ShowContainerGUIMessage &message);           // 0x0060C670
    bool HandleMessage(const ::ShowCraftingGUIMessage &message);                 // 0x0060B300
    bool HandleMessage(const ::GUI::ShowDialogBoxMessage &message);              // 0x0060BB60
    bool HandleMessage(const ::GUI::ShowInventoryGUIMessage &message);           // 0x0060C530
    bool HandleMessage(const ::GUI::ShowItemSplitDialogMessage &message);        // 0x0060B960
    bool HandleMessage(const ::GUI::ShowJournalGUIMessage &message);             // 0x00606780
    bool HandleMessage(const ::GUI::StartDraggingMessage &message);              // 0x0060F3D0
    bool HandleMessage(const ::GUI::StopDraggingMessage &message);               // 0x0060F5E0
    bool HandleMessage(const ::GUI::TestSoundSetMessage &message);               // 0x0060BA20
    bool HandleMessage(const ::ToggleFullScreenGUIMessage &message);             // 0x0060F2A0
    bool HandleMessage(const ::ToggleMainInterfaceMessage &message);             // 0x00606720
    bool HandleMessage(const ::GUI::UpdateFloatyLayerStageSizeMessage &message); // 0x00606840, never reads this
    // int like fullScreens' elements: the parameter's own slot is passed to
    // RemoveValue (lea eax,[esp+8] at 0x0060FAD1)
    void HideAndUnstack(int sceneId);                                              // 0x0060FAC0
    int IsFullScreenPanelShown();                                                  // 0x00606DB0
    void PopFullScreen();                                                          // 0x0060F1E0
    void SelectAdjacentCharacter(int direction);                                   // 0x0060EE60 (ret 4 at 0x0060F0C5;
                                                                                   // the select handlers push 1 / -1)
    void SelectDefaultCharacter();                                                 // 0x0060C890
    void SetAllGuiHighlights(bool on);                                             // 0x0060EAE0
    void SetFollowerForGui(int followerId);                                        // 0x00606C60
    void SetGuiHighlight(unsigned index, bool highlight, int arg);                 // 0x0060EA60
    void SetSelectedChar(unsigned int creatureId);                                 // 0x0060C830
    void ShowAndPushScene(int sceneId);                                            // 0x00610CE0
    void ShowOnlyFullScreen(int sceneId);                                          // 0x00611740
    bool ShowPendingDialogBox();                                                   // 0x0060BA80
    bool ShowPopup(PopupData *popupData);                                          // 0x00606BD0
    void UpdateSharedMapCreatures(int, ECBase::ECDynArray<unsigned int> *, float); // 0x00610D50

    int field134; // +0x134
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        selectedBookPage; // +0x138
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        minimapOpen;        // +0x148
    float mapUpdateElapsed; // +0x158
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        selectedChar; // +0x15C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        tooltipText; // +0x16C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        dragging; // +0x194
    SmartData::Attribute<DragData *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        dragData; // +0x1A4
    SmartData::Attribute<ECBase::ECDynArray<HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        guiHighlights;                      // +0x1B4
    int lastRingFullScreen;                 // +0x1D0
    ECBase::ECDynArray<int> fullScreenRing; // +0x1D4
    ECBase::ECDynArray<int> fullScreens;    // +0x1E4
    unsigned int followerForGui;            // +0x1F4
    bool mainInterfaceOn;                   // +0x1F8
    bool popupPending;                      // +0x1F9
    bool dialogBoxUp;                       // +0x1FA
    ECBase::ECString str1fc;                // +0x1FC
    ECBase::ECString str218;                // +0x218
    ::GuiMovie *tooltipMovie;               // +0x234
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        showRawFormattingTags; // +0x238
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        abilityScene; // +0x248
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        quickbarXMax; // +0x258
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        showBookBack; // +0x268
};
} // namespace GUI

// Free functions defined in DragonAgeGUISystem.cpp, declared here once for all users.
class CCParty;

int __fastcall ControlledCreatureId(::CCParty *);
