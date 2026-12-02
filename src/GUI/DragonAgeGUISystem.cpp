#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"
#include "GUI/GUIAchievementUnlocked.h"
#include "GUI/GUIBookback.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUICrafting.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIJournal.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIPopupLayer.h"
#include "GUI/HighlightInfo.h"
#include "GUI/DragData.h"
#include "GuiMovie.h"
#include "GuiCommands.h"
#include "GFxMovieView.h"
#include "gfx/GFxEvent.h"
#include "IGUISystem.h"
#include "GameModeGUI.h"
#include "GameModeCharGen.h"
#include "GameModeController.h"
#include "GameModeData.h"
#include "GameMode.h"
#include "SaveGame.h"
#include "ScreenFade.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCParty.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "Input.h"
#include "FloatyLayer.h"
#include "WorldMap.h"
#include "LocString.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "MessageRegistry.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "CycleFullScreenGUILeftMessage.h"
#include "CycleFullScreenGUIRightMessage.h"
#include "DisplayContextMenuMessage.h"
#include "DisplayLastFullScreenGUIMessage.h"
#include "HideContextMenuMessage.h"
#include "HideCraftingGUIMessage.h"
#include "HideFullScreenGUIMessage.h"
#include "HideGUIScreenMessage.h"
#include "PopGUIScreenMessage.h"
#include "PushGUIScreenMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "SetFullScreenGUIMessage.h"
#include "SetSoundSetMessage.h"
#include "ShowCraftingGUIMessage.h"
#include "ToggleFullScreenGUIMessage.h"
#include "ToggleMainInterfaceMessage.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "GUI/GoToCodexMessage.h"
#include "GUI/GoToForgotPasswordMessage.h"
#include "GUI/GoToForumsMessage.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#include "GUI/GoToItemMessage.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "GUI/GoToLevelUpMessage.h"
#include "GUI/GoToOnlineProfileMessage.h"
#include "GUI/GoToQuestMessage.h"
#include "GUI/GoToStoreMessage.h"
#include "GUI/HideCharGenGUIMessage.h"
#include "GUI/HideContainerGUIMessage.h"
#include "GUI/HideInventoryGUIMessage.h"
#include "GUI/HideJournalGUIMessage.h"
#include "GUI/InvokeCallbackMessage.h"
#include "GUI/ShowCharGenGUIMessage.h"
#include "GUI/ShowContainerGUIMessage.h"
#include "GUI/ShowDialogBoxMessage.h"
#include "GUI/ShowInventoryGUIMessage.h"
#include "GUI/ShowItemSplitDialogMessage.h"
#include "GUI/ShowJournalGUIMessage.h"
#include "GUI/StartDraggingMessage.h"
#include "GUI/StopDraggingMessage.h"
#include "GUI/TestSoundSetMessage.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include <vector>
#include "Game/ScriptConstants.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GUI/ShowConversationGUIMessage.h"
#include "GUI/HideConversationGUIMessage.h"
#include "RotatePaperdollLeftMessage.h"
#include "RotatePaperdollRightMessage.h"
#include "RotatePaperdollCameraMessage.h"
#include "UpdatePortraitMessage.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "PlaySoundSetEntryMessage.h"
#include "GUI/GUIArmyControl.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/GUIChanters.h"
#include "GUI/GUICharacterRecord.h"
#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIContentManager.h"
#include "GUI/GUIConversation.h"
#include "GUI/GUICredits.h"
#include "GUI/GUICustomLoading.h"
#include "GUI/GUICutscene.h"
#include "GUI/GUIDeath.h"
#include "GUI/GUIDebugOptions.h"
#include "GUI/GUIFadeToBlackLoading.h"
#include "GUI/GUIFloatyLayer.h"
#include "GUI/GUIGeneralScoreboard.h"
#include "GUI/GUIItemExamine.h"
#include "GUI/GUIItemUpgrade.h"
#include "GUI/GUILevelUp.h"
#include "GUI/GUILightLoading.h"
#include "GUI/GUILoading.h"
#include "GUI/GUILogin.h"
#include "GUI/GUIMain.h"
#include "GUI/GUIMainMenu.h"
#include "GUI/GUIMap.h"
#include "GUI/GUIOptions.h"
#include "GUI/GUIPartyPicker.h"
#include "GUI/GUIPurchaseConfirm.h"
#include "GUI/GUISaveLoad.h"
#include "GUI/GUIScreenshots.h"
#include "GUI/GUISkills.h"
#include "GUI/GUISpellsTalents.h"
#include "GUI/GUIStartMenu.h"
#include "GUI/GUIStore.h"
#include "GUI/GUITactics.h"
#include "GUI/GUITooltips.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/GUIWorldMap.h"

Messages::ClassInfo GUI::DragonAgeGUISystem::s_classInfo = {-1, 0};

namespace
{
enum InternalSceneId
{
    InvalidSceneId = -1,
    SceneContentManager = 0x34,
    SceneAchievementUnlocked = 0x37,
    SceneCommunityFeatures = 0x38,
    SceneBookback = 0x3b,
    SceneBookFront = 0x3c,
};

enum LoadingKind
{
    LoadingKindSave = 3,
};

enum AIEventKind
{
    AIEventKindScript = 10,
};
} // namespace

namespace Messages
{
bool Send(const Messages::Message &message, void *target); // 0x004D20C0
bool Send(void *param_1, void *param_2);
} // namespace Messages

// 0x004796B0: takes OnlineFeatures* in ecx (unused) and 0x1c-byte url by value
void __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url);

extern const wchar_t DAT_00ADEE0C[];

__forceinline void SendOnlineTelemetryLiteral(int a, int b, const ECBase::ECString &s, int d)
{
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, const_cast<ECBase::ECString *>(&s), d);
}

struct InventoryMessage
{
    GUI::ShowInventoryGUIMessage message;
    __forceinline InventoryMessage(int container, bool show)
    {
        message.showContainer = true;
        message.containerId = container;
        message.canAddItemsToContainer = show;
    }
};

Messages::ClassInfo Messages::Message::s_classInfo = {-1, 0};
Messages::ClassInfo Messages::GameMessage::s_classInfo = {-1, 0};
Messages::ClassInfo SetFullScreenGUIMessage::s_classInfo = {-1, 0};
unsigned int Messages::GameMessage::GetType::s_guard;
unsigned int SetFullScreenGUIMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler()
{
}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage>
    FullScreenHandler;
template <> inline FullScreenHandler::MemberFunctionMessageHandler()
{
}
__forceinline FullScreenHandler *ConstructHandler(
    FullScreenHandler *h, bool (GUI::DragonAgeGUISystem::*callback)(const SetFullScreenGUIMessage &))
{
    h->FullScreenHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SetFullScreenGUIMessage &)>(&h->handlerFn) = callback;
    return h;
}

#pragma warning(disable : 4716)

template <> bool std::vector<int>::empty() const;

template <> bool std::vector<unsigned int>::empty() const;
template <> void std::vector<unsigned int>::push_back(const unsigned int &value);
template <> bool std::vector<GuiMovie *>::empty() const;

// From src/GUI/0x006065B0_GUI_DragonAgeGUISystem_Shutdown.cpp

// FUNCTION: 0x006065B0
void GUI::DragonAgeGUISystem::Shutdown()
{
    GUISystem::Shutdown();
}

// From src/GUI/0x006065C0_GUI_DragonAgeGUISystem_CacheInGameScenes.cpp
// FUNCTION: 0x006065C0
void GUI::DragonAgeGUISystem::CacheInGameScenes()
{
    scaleformManager->PreloadSharedAtlases();
    CacheScene(ScriptConst::GUI_INVENTORY);
    CacheScene(SceneBookback);
    CacheScene(SceneBookFront);
    CacheScene(ScriptConst::GUI_FLOATY_LAYER);
    CacheScene(ScriptConst::GUI_NAVBAR);
    CacheScene(ScriptConst::GUI_ARMYCONTROL);
    CacheScene(ScriptConst::GUI_MINIMAP);
    CacheScene(ScriptConst::GUI_PORTRAITS);
    CacheScene(ScriptConst::GUI_QUICKBAR);
    CacheScene(ScriptConst::GUI_NOTIFICATIONS);
    CacheScene(SceneAchievementUnlocked);
}

// From src/GUI/0x00606650_GUI_DragonAgeGUISystem_CloseScene.cpp
// FUNCTION: 0x00606650
bool GUI::DragonAgeGUISystem::CloseScene(int sceneId)
{
    if (sceneId != InvalidSceneId)
    {
        GUIScene *scene = Scene(sceneId);
        if (scene != 0)
        {
            if (scene->shown || scene->hiddenKept)
            {
                scene->Close();
            }
            return true;
        }
    }
    return false;
}

// From src/GUI/0x00606690_GUI_DragonAgeGUISystem_ShowAchievementUnlocked.cpp
// FUNCTION: 0x00606690
bool GUI::DragonAgeGUISystem::ShowAchievementUnlocked(void *a, void *b, void *icon, float d)
{
    bool result = false;
    GUIAchievementUnlocked *ach = static_cast<GUIAchievementUnlocked *>(Scene(SceneAchievementUnlocked));
    if (ach != 0)
    {
        ach->SetAchievement(*(const ECBase::ECString *)a, *(const ECBase::ECString *)b, *(const ECBase::ECString *)icon,
                            d);
        if (ach->IsIconLoaded())
        {
            result = true;
            ShowScene(SceneAchievementUnlocked);
        }
    }
    return result;
}

// From src/GUI/0x006066F0_GUI_DragonAgeGUISystem_HideScene.cpp
// FUNCTION: 0x006066F0
bool GUI::DragonAgeGUISystem::HideScene(int sceneId)
{
    if (sceneId != InvalidSceneId)
    {
        GUIScene *scene = Scene(sceneId);
        if (scene != 0)
        {
            scene->Hide();
            return true;
        }
    }
    return false;
}

// From
// src/GUI/0x00606720_GUI_DragonAgeGUISystem_HandleMessage_ToggleMainInterfaceMessage.cpp
// FUNCTION: 0x00606720
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage(const ::ToggleMainInterfaceMessage &message)
{
    if (mainInterfaceOn)
        HideHud();
    else
        ShowHud();
    mainInterfaceOn = !mainInterfaceOn;
    return true;
}

// From
// src/GUI/0x00606750_GUI_DragonAgeGUISystem_HandleMessage_DisplayContextMenuMessage.cpp
// FUNCTION: 0x00606750
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayContextMenuMessage(const ::DisplayContextMenuMessage &message)
{
    ShowScene(ScriptConst::GUI_CONTEXT_MENU);
    return true;
}

// From
// src/GUI/0x00606760_GUI_DragonAgeGUISystem_HandleMessage_HideContextMenuMessage.cpp
// FUNCTION: 0x00606760
bool GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage(const ::HideContextMenuMessage &message)
{
    CloseScene(ScriptConst::GUI_CONTEXT_MENU);
    return true;
}

// From
// src/GUI/0x00606770_GUI_DragonAgeGUISystem_HandleMessage_HideInventoryGUIMessage.cpp
// FUNCTION: 0x00606770
bool GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage(const ::GUI::HideInventoryGUIMessage &message)
{
    CloseScene(ScriptConst::GUI_INVENTORY);
    return true;
}

// From
// src/GUI/0x00606780_GUI_DragonAgeGUISystem_HandleMessage_ShowJournalGUIMessage.cpp
// FUNCTION: 0x00606780
bool GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage(const ::GUI::ShowJournalGUIMessage &message)
{
    ShowScene(ScriptConst::GUI_JOURNAL);
    return true;
}

// From
// src/GUI/0x00606790_GUI_DragonAgeGUISystem_HandleMessage_HideJournalGUIMessage.cpp
// FUNCTION: 0x00606790
bool GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage(const ::GUI::HideJournalGUIMessage &message)
{
    CloseScene(ScriptConst::GUI_JOURNAL);
    return true;
}

// From
// src/GUI/0x006067A0_GUI_DragonAgeGUISystem_HandleMessage_ShowCharGenGUIMessage.cpp
// FUNCTION: 0x006067A0
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage(const ::GUI::ShowCharGenGUIMessage &message)
{
    ShowScene(ScriptConst::GUI_CHAR_GEN);
    return true;
}

// From
// src/GUI/0x006067B0_GUI_DragonAgeGUISystem_HandleMessage_HideCharGenGUIMessage.cpp
// FUNCTION: 0x006067B0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage(const ::GUI::HideCharGenGUIMessage &message)
{
    CloseScene(ScriptConst::GUI_CHAR_GEN);
    return true;
}

// From
// src/GUI/0x006067C0_GUI_DragonAgeGUISystem_HandleMessage_HideContainerGUIMessage.cpp
// FUNCTION: 0x006067C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage(const ::GUI::HideContainerGUIMessage &message_)
{
    void *message = (void *)&message_;
    GUI::HideInventoryGUIMessage msg;
    return HandleMessage_HideInventoryGUIMessage(msg);
}

// From
// src/GUI/0x00606840_GUI_DragonAgeGUISystem_HandleMessage_UpdateFloatyLayerStageSizeMessage.cpp
// FUNCTION: 0x00606840
bool GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage(
    const UpdateFloatyLayerStageSizeMessage &message)
{
    FloatyLayer *layer = FloatyLayer::Get();
    if (layer != 0)
    {
        int h = message.unk8;
        int w = message.unk4;
        layer->stageWidth = w;
        layer->stageHeight = h;
    }
    return true;
}

// From
// src/GUI/0x00606860_GUI_DragonAgeGUISystem_HandleMessage_GoToQuestMessage.cpp
// FUNCTION: 0x00606860
bool GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage(const ::GUI::GoToQuestMessage &message)
{
    GUIJournal *journal = static_cast<GUIJournal *>(Scene(ScriptConst::GUI_JOURNAL));
    if (journal != 0)
    {
        journal->GoToQuest(message.text, message.flag);
    }
    Messages::Send(SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}

// From
// src/GUI/0x00606910_GUI_DragonAgeGUISystem_HandleMessage_GoToCodexMessage.cpp
// FUNCTION: 0x00606910
bool GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage(const ::GUI::GoToCodexMessage &message)
{
    GUIJournal *journal = static_cast<GUIJournal *>(Scene(ScriptConst::GUI_JOURNAL));
    if (journal != 0)
    {
        journal->GoToCodex(message.text);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}

// From
// src/GUI/0x006069C0_GUI_DragonAgeGUISystem_HandleMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x006069C0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage(const ::GUI::GoToJournalPRCTabMessage &message)
{
    GUIJournal *journal = static_cast<GUIJournal *>(Scene(ScriptConst::GUI_JOURNAL));
    if (journal != 0)
    {
        journal->GoToJournalPRCTab(message.name);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}

// From
// src/GUI/0x00606A70_GUI_DragonAgeGUISystem_HandleMessage_GoToItemMessage.cpp
// FUNCTION: 0x00606A70
bool GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage(const ::GUI::GoToItemMessage &message)
{
    struct InventoryName
    {
        int storage[sizeof(ECBase::ECString) / sizeof(int)];
        __forceinline InventoryName()
        {
            ((ECBase::ECString *)storage)->ECBase::ECString::ECString(L"Inventory");
        }
        __forceinline ~InventoryName()
        {
            ((ECBase::ECString *)storage)->ECBase::ECString::~ECString();
        }
        __forceinline operator const ECBase::ECString &() const
        {
            return *(const ECBase::ECString *)storage;
        }
    } name;
    {
        Messages::Send(&SetFullScreenGUIMessage(name), this);
    }
    return true;
}

// From
// src/GUI/0x00606B00_GUI_DragonAgeGUISystem_HandleMessage_GoToForgotPasswordMessage.cpp
// FUNCTION: 0x00606B00
bool GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage(const ::GUI::GoToForgotPasswordMessage &message)
{
    ECBase::ECString text(*LocString(0x61bbd).GetText());
    if (EclipseGame::Get() != 0)
    {
        OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), ECBase::ECString(text));
    }
    return true;
}

// From src/GUI/0x00606BD0_GUI_DragonAgeGUISystem_ShowPopup.cpp
// FUNCTION: 0x00606BD0
bool GUI::DragonAgeGUISystem::ShowPopup(void *popupData)
{
    bool result = false;
    if (!popupPending && !dialogBoxUp)
    {
        LocString *s = (LocString *)((char *)popupData + 0x28);
        if (s->EnsureResolved())
        {
            result = true;
            popupPending = true;
            GUIPopupLayer *layer = static_cast<GUIPopupLayer *>(Scene(ScriptConst::GUI_POPUP_LAYER));
            if (layer != 0)
            {
                layer->SetPopupData(popupData);
                layer->a130.Set(1);
            }
        }
    }
    return result;
}

// From
// src/GUI/0x00606C40_GUI_DragonAgeGUISystem_HandleMessage_ForceInventoryRefreshMessage.cpp
// FUNCTION: 0x00606C40
bool GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage(
    const ::GUI::ForceInventoryRefreshMessage &message_)
{
    void *message = (void *)&message_;
    void *p = Scene(ScriptConst::GUI_INVENTORY);
    if (p != 0)
    {
        Messages::Send(message, p);
    }
    return true;
}

// From src/GUI/0x00606C60_GUI_DragonAgeGUISystem_SetFollowerForGui.cpp
// FUNCTION: 0x00606C60
void GUI::DragonAgeGUISystem::SetFollowerForGui(int followerId)
{
    followerForGui = followerId;
}

// From src/GUI/0x00606C70_GUI_DragonAgeGUISystem_PrintMovieHierarchy.cpp
// FUNCTION: 0x00606C70
void GUI::DragonAgeGUISystem::PrintMovieHierarchy(void *movieName)
{
    GuiMovie *movie = scaleformManager->FindMovie(*static_cast<const ECBase::ECString *>(movieName));
    if (movie != 0)
    {
        movie->Invoke("MovieUtils.PrintHierarchy", 0, 0, 0);
    }
}

// From src/GUI/0x00606CA0_GUI_DragonAgeGUISystem_ShowHud.cpp
// FUNCTION: 0x00606CA0
void GUI::DragonAgeGUISystem::ShowHud()
{
    ShowScene(ScriptConst::GUI_FLOATY_LAYER);
    ShowScene(ScriptConst::GUI_NAVBAR);
    ShowScene(ScriptConst::GUI_ARMYCONTROL);
    ShowScene(ScriptConst::GUI_MINIMAP);
    ShowScene(ScriptConst::GUI_PORTRAITS);
    ShowScene(ScriptConst::GUI_QUICKBAR);
    ShowScene(ScriptConst::GUI_NOTIFICATIONS);
}

// From src/GUI/0x00606CF0_GUI_DragonAgeGUISystem_CloseHud.cpp
// FUNCTION: 0x00606CF0
void GUI::DragonAgeGUISystem::CloseHud()
{
    CloseContextMenu();
    CloseScene(ScriptConst::GUI_FLOATY_LAYER);
    CloseScene(ScriptConst::GUI_NAVBAR);
    CloseScene(ScriptConst::GUI_ARMYCONTROL);
    CloseScene(ScriptConst::GUI_MINIMAP);
    CloseScene(ScriptConst::GUI_PORTRAITS);
    CloseScene(ScriptConst::GUI_QUICKBAR);
    CloseScene(ScriptConst::GUI_NOTIFICATIONS);
}

// From src/GUI/0x00606D50_GUI_DragonAgeGUISystem_HideHud.cpp
// FUNCTION: 0x00606D50
void GUI::DragonAgeGUISystem::HideHud()
{
    CloseContextMenu();
    HideScene(ScriptConst::GUI_FLOATY_LAYER);
    HideScene(ScriptConst::GUI_NAVBAR);
    HideScene(ScriptConst::GUI_ARMYCONTROL);
    HideScene(ScriptConst::GUI_MINIMAP);
    HideScene(ScriptConst::GUI_PORTRAITS);
    HideScene(ScriptConst::GUI_QUICKBAR);
    HideScene(ScriptConst::GUI_NOTIFICATIONS);
}

// From src/GUI/0x00606DB0_GUI_DragonAgeGUISystem_IsFullScreenPanelShown.cpp
// FUNCTION: 0x00606DB0
int GUI::DragonAgeGUISystem::IsFullScreenPanelShown()
{
    if (((GUIScene *)Scene(ScriptConst::GUI_CHARACTER_RECORD))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_LEVEL_UP))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_INVENTORY))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_JOURNAL))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_SPELLS_TALENTS))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_SKILLS))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_MAP))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_WORLD_MAP))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_CHANTERS))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_TACTICS))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_STORE))->shown == false &&
        ((GUIScene *)Scene(ScriptConst::GUI_CRAFTING))->shown == false)
        return 0;
    return 1;
}

// From src/GUI/0x0060AE60_GUI_DragonAgeGUISystem_Initialize.cpp
// FUNCTION: 0x0060AE60
bool GUI::DragonAgeGUISystem::Initialize(void *arg)
{
    bool bVar1 = GUISystem::Initialize(arg);
    GuiCommands::RegisterDragonAgeCommands(&scaleformManager->commands);
    EclipseGame *game = EclipseGame::Get();
    if (game->f1E8 != 0)
        CacheScene(ScriptConst::GUI_START_MENU);
    return bVar1;
}

// From src/GUI/0x0060B1A0_GUI_DragonAgeGUISystem_SetShowBookBack.cpp
// FUNCTION: 0x0060B1A0
void GUI::DragonAgeGUISystem::SetShowBookBack(bool show)
{
    attr268.Set(show);
    if (!show)
    {
        GUIBookback *b = static_cast<GUIBookback *>(Scene(SceneBookback));
        if (b != 0)
        {
            b->SetShowContents(false);
        }
    }
    g_clientExoApp->screenFade->SetBlurState(!show);
}

// From src/GUI/0x0060B200_GUI_DragonAgeGUISystem_FinishFullScreenGUIForMode.cpp
// FUNCTION: 0x0060B200
void GUI::DragonAgeGUISystem::FinishFullScreenGUIForMode()
{
    GameModeController *gmc = g_clientExoApp->gameModeController;
    switch (gmc->currentMode)
    {
    case ScriptConst::GM_GUI: {
        GameModeGUI *gui = static_cast<GameModeGUI *>(gmc->modes[ScriptConst::GM_GUI]);
        if (gui != 0)
        {
            gui->SetFinished();
        }
        break;
    }
    case ScriptConst::GM_CHARGEN: {
        GameModeCharGen *cg = static_cast<GameModeCharGen *>(gmc->modes[ScriptConst::GM_CHARGEN]);
        if (cg != 0)
        {
            SaveGame *sg = g_clientExoApp->saveGame;
            if (sg != 0 && sg->CreateCharacterFolder())
            {
                cg->RefreshPaperdoll();
                cg->SetFinished();
            }
        }
        break;
    }
    }
}

// From
// src/GUI/0x0060B260_GUI_DragonAgeGUISystem_HandleMessage_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x0060B260
bool GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage(const ::SetFullScreenGUIMessage &message)
{
    int screenId = SceneIdByName(message.name);
    if (screenId != InvalidSceneId)
    {
        WorldMap *worldMap = g_clientExoApp->GetWorldMap();
        if (screenId == ScriptConst::GUI_WORLD_MAP && worldMap != 0)
        {
            if (worldMap->GetGuiStatus() == ScriptConst::WM_GUI_STATUS_NO_USE)
            {
                return true;
            }
        }
        g_clientExoApp->SetGameMode(ScriptConst::GM_GUI, 0, 0);
        GameModeGUI *gm = static_cast<GameModeGUI *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_GUI]);
        if (gm != 0)
        {
            gm->SetScreen(screenId);
        }
    }
    else
    {
        PopAllFullScreens();
    }
    return true;
}

// From
// src/GUI/0x0060B2E0_GUI_DragonAgeGUISystem_HandleMessage_HideFullScreenGUIMessage.cpp
// FUNCTION: 0x0060B2E0
bool GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage(const ::HideFullScreenGUIMessage &message)
{
    FinishFullScreenGUIForMode();
    PopAllFullScreens();
    return true;
}

// From
// src/GUI/0x0060B300_GUI_DragonAgeGUISystem_HandleMessage_ShowCraftingGUIMessage.cpp
// FUNCTION: 0x0060B300
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage(const ::ShowCraftingGUIMessage &message)
{
    GUICrafting *crafting = static_cast<GUICrafting *>(Scene(ScriptConst::GUI_CRAFTING));
    if (crafting != 0)
    {
        unsigned int skillId = message.craftingSkillId;
        crafting->GUICrafting_data.Set(skillId);
        if (!crafting->shown)
        {
            HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(L"Crafting"));
        }
    }
    return true;
}

// From
// src/GUI/0x0060B3C0_GUI_DragonAgeGUISystem_HandleMessage_HideCraftingGUIMessage.cpp
// FUNCTION: 0x0060B3C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage(const ::HideCraftingGUIMessage &message_)
{
    void *message = (void *)&message_;
    HideFullScreenGUIMessage local;
    HandleMessage_HideFullScreenGUIMessage(local);
    return true;
}

// From
// src/GUI/0x0060B430_GUI_DragonAgeGUISystem_HandleMessage_GoToGuiWithFollowerMessage.cpp
// FUNCTION: 0x0060B430
bool GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage(
    const ::GUI::GoToGuiWithFollowerMessage &message_)
{
    if (g_clientExoApp->GetParty()->IsInPartyPool(message_.unk20))
    {
        SetFollowerForGui(message_.unk20);
        Messages::Send(&SetFullScreenGUIMessage(message_.name), this);
    }
    return true;
}

// From
// src/GUI/0x0060B4D0_GUI_DragonAgeGUISystem_HandleMessage_GoToStoreMessage.cpp
// FUNCTION: 0x0060B4D0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage(const ::GUI::GoToStoreMessage &message)
{
    ECBase::ECString text(*LocString(0x5b995).GetText());
    if (EclipseGame::Get())
    {
        SendOnlineTelemetryLiteral(0x47414d45, 0x50535452, L"", 0);
    }
    ECBase::ECString token(L"");
    if (EclipseGame::Get())
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    if (token.size())
    {
        text.append(ECBase::ECString(L"?token=") + token);
    }
    OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), ECBase::ECString(text));
    return true;
}

// FUNCTION: 0x0060B6F0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage(const ::GUI::GoToOnlineProfileMessage &message)
{
    ECBase::ECString url = *LocString(0x5c640).GetText();
    ECBase::ECString token(L"");
    if (EclipseGame::Get() != 0)
    {
        token = EclipseGame::Get()->GetOnlineFeatures()->GetOnlineToken();
    }
    if (!token.empty())
    {
        url.append(ECBase::ECString(L"?token=") + token);
    }
    if (EclipseGame *game = EclipseGame::Get())
    {
        OpenWebPage(EclipseGame::Get()->GetOnlineFeatures(), url);
        ECBase::ECString state(L"0");
        GUIScene *scene = Scene(SceneCommunityFeatures);
        if (scene && scene->shown)
        {
            state.Assign(L"1");
        }
        scene = Scene(SceneContentManager);
        if (scene && scene->shown)
        {
            state.Assign(L"2");
        }
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x504f5052, &state, 0);
    }
    return true;
}

// From
// src/GUI/0x0060B960_GUI_DragonAgeGUISystem_HandleMessage_ShowItemSplitDialogMessage.cpp
// FUNCTION: 0x0060B960
bool GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage(const ::GUI::ShowItemSplitDialogMessage &message)
{
    GUIScene *scene = Scene(ScriptConst::GUI_POPUP_LAYER);
    if (scene != 0)
    {
        if (!scene->shown)
        {
            scene->OnShow();
        }
        const ECBase::ECString *name = scene->filename.GetValueAddress();
        GuiMovie *movie = scaleformManager->FindMovie(*name);
        if (movie != 0)
        {
            movie->Invoke("PopupLayer.ShowItemSplitDialogFromGame", 0, 0, 0);
        }
    }
    return true;
}

// From
// src/GUI/0x0060B9C0_GUI_DragonAgeGUISystem_HandleMessage_SetSoundSetMessage.cpp
// FUNCTION: 0x0060B9C0
bool GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage(const ::SetSoundSetMessage &message)
{
    GUICharGen *g = dynamic_cast<GUICharGen *>(Scene(ScriptConst::GUI_CHAR_GEN));
    if (g != 0)
    {
        CCCreature *c = g->paperdoll110->paperCreature.Get();
        if (c != 0)
        {
            c->ForScript_SetSoundSet(const_cast<std::wstring *>(&message.name), 0);
            return true;
        }
    }
    return false;
}

// From
// src/GUI/0x0060BA20_GUI_DragonAgeGUISystem_HandleMessage_TestSoundSetMessage.cpp
// FUNCTION: 0x0060BA20
bool GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage(const ::GUI::TestSoundSetMessage &message)
{
    GUICharGen *g = dynamic_cast<GUICharGen *>(Scene(ScriptConst::GUI_CHAR_GEN));
    if (g != 0)
    {
        CCCreature *creature = g->paperdoll110->paperCreature.Get();
        if (creature != 0)
        {
            creature->PlaySoundSet(message.unk4, 1.0f, true);
            return true;
        }
    }
    return false;
}

// From src/GUI/0x0060BA80_GUI_DragonAgeGUISystem_ShowPendingDialogBox.cpp
// FUNCTION: 0x0060BA80
bool GUI::DragonAgeGUISystem::ShowPendingDialogBox()
{
    GameModeGUI *gm;
    bool result = false;
    if (popupPending)
    {
        result = true;
        popupPending = false;
        dialogBoxUp = true;
        GameModeController *gmc = g_clientExoApp->gameModeController;
        int mode = gmc->currentMode;
        if (mode != ScriptConst::GM_GUI && mode != ScriptConst::GM_PREGAME && mode != ScriptConst::GM_CHARGEN &&
            mode != ScriptConst::GM_DEAD)
        {
            g_clientExoApp->SetGameMode(ScriptConst::GM_GUI, 0, 0);
            gmc = g_clientExoApp->gameModeController;
            gm = static_cast<GameModeGUI *>(gmc->modes[ScriptConst::GM_GUI]);
            if (gm)
                gm->SetScreen(ScriptConst::GUI_POPUP_LAYER);
        }
        GUI::ShowDialogBoxMessage msg;
        Messages::Send(&msg, this);
    }
    return result;
}

// From
// src/GUI/0x0060BB60_GUI_DragonAgeGUISystem_HandleMessage_ShowDialogBoxMessage.cpp
// FUNCTION: 0x0060BB60
bool GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage(const ::GUI::ShowDialogBoxMessage &message)
{
    GUIScene *s = Scene(ScriptConst::GUI_POPUP_LAYER);
    if (s != 0)
    {
        if (!s->shown)
        {
            s->OnShow();
        }
        const ECBase::ECString *addr = s->filename.GetValueAddress();
        GuiMovie *movie = scaleformManager->FindMovie(*addr);
        if (movie != 0)
        {
            movie->Invoke("PopupLayer.ShowDialogBoxFromGame", 0, 0, 0);
        }
    }
    return true;
}

// From src/GUI/0x0060BBC0_GUI_DragonAgeGUISystem_SetDefaultCursorName.cpp
// FUNCTION: 0x0060BBC0
void GUI::DragonAgeGUISystem::SetDefaultCursorName(const ECBase::ECString &name)
{
    if (attr194.Get())
    {
        GUISystem::SetDefaultCursorName("hand2");
        return;
    }
    GUISystem::SetDefaultCursorName(name);
}

// From src/GUI/0x0060BC60_GUI_DragonAgeGUISystem_OnGameModeChanged.cpp
// FUNCTION: 0x0060BC60
void GUI::DragonAgeGUISystem::OnGameModeChanged()
{
    int gameMode = g_clientExoApp->GetGameMode();
    if (gameMode == ScriptConst::GM_EXPLORE || gameMode == ScriptConst::GM_COMBAT)
    {
        ShowHud();
        CCModule *module = g_clientExoApp->GetModule();
        if (module == 0)
        {
            return;
        }
        if (module->field_0x498 == 0)
        {
            return;
        }
        if (module->field_0x498->i88 == 0)
        {
            return;
        }
    }
    else
    {
        bool bVar2 =
            (gameMode == ScriptConst::GM_GUI || gameMode == ScriptConst::GM_CHARGEN) && (char)IsFullScreenPanelShown();
        bool bVar1 = gameMode == ScriptConst::GM_GUI && dialogBoxUp;
        bool bVar7 = false;
        if (gameMode == ScriptConst::GM_LOADING)
        {
            GameMode *m = g_clientExoApp->gameModeController->modes[ScriptConst::GM_LOADING];
            if (m != 0)
            {
                bVar7 = m->GetLoadKind() == LoadingKindSave;
            }
        }
        if (!bVar2 && !bVar1 && !bVar7)
        {
            if (gameMode == ScriptConst::GM_GUI)
            {
                HideHud();
            }
            else
            {
                CloseHud();
            }
            return;
        }
        g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_NAVBAR);
        g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_ARMYCONTROL);
        g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_MINIMAP);
        g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_PORTRAITS);
        g_clientExoApp->guiSystem->ShowScene(ScriptConst::GUI_QUICKBAR);
        g_clientExoApp->guiSystem->HideScene(ScriptConst::GUI_FLOATY_LAYER);
    }
    g_clientExoApp->guiSystem->HideScene(ScriptConst::GUI_NOTIFICATIONS);
}

// From
// src/GUI/0x0060C530_GUI_DragonAgeGUISystem_HandleMessage_ShowInventoryGUIMessage.cpp
// FUNCTION: 0x0060C530
bool GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage(const ::GUI::ShowInventoryGUIMessage &message)
{
    GUIInventory *scene = static_cast<GUIInventory *>(Scene(ScriptConst::GUI_INVENTORY));
    if (scene != 0)
    {
        if (message.showContainer)
        {
            CCObject *obj = g_clientExoApp->GetObjectById(message.containerId);
            if (obj != 0)
            {
                SmartData::TokenManager::Get()->RegisterToken(L"Container", obj);
            }
            scene->attr22C.Set(true);
            scene->attr24C.Set(message.canAddItemsToContainer);
        }
        else
        {
            scene->attr22C.Set(false);
        }
    }
    HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(L"Inventory"));
    return true;
}

// From
// src/GUI/0x0060C670_GUI_DragonAgeGUISystem_HandleMessage_ShowContainerGUIMessage.cpp
// FUNCTION: 0x0060C670
bool GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage(const ::GUI::ShowContainerGUIMessage &message)
{
    bool v8 = *reinterpret_cast<const bool *>(&message.canAddItems);
    int v4 = (int)message.container;
    InventoryMessage msg(v4, v8);
    return HandleMessage_ShowInventoryGUIMessage(msg.message);
}

// From
// src/GUI/0x0060C700_GUI_DragonAgeGUISystem_HandleMessage_GoToLevelUpMessage.cpp
// FUNCTION: 0x0060C700
bool GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage(const ::GUI::GoToLevelUpMessage &message)
{
    g_clientExoApp->GetParty();
    unsigned int id;
    if (g_clientExoApp == 0)
    {
        id = 0xffffffff;
    }
    else
    {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature *a = g_clientExoApp->GetCreatureById(id);
    CCCreature *b = g_clientExoApp->GetCreatureById(message.creatureId);
    unsigned int target = 0xffffffff;
    if (a != 0 && a->canLevelUp.Get() && message.preferControlledCreature)
    {
        target = id;
    }
    else if (b != 0 && b->CanLevelUp())
    {
        target = message.creatureId;
    }
    if (target != 0xffffffff)
    {
        CCModule *mod = g_clientExoApp->GetModule();
        unsigned int pv = mod->CGameObject_data.Get();
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = pv;
        ev->type = ScriptConst::EVENT_TYPE_PLAYERLEVELUP;
        ev->SetObject(0, target);
        g_clientExoApp->aiMaster->DeliverNow(pv, pv, AIEventKindScript, ev);
    }
    return true;
}

// From src/GUI/0x0060C830_GUI_DragonAgeGUISystem_SetSelectedChar.cpp
// FUNCTION: 0x0060C830
void GUI::DragonAgeGUISystem::SetSelectedChar(unsigned int creatureId)
{
    selectedChar.Set(creatureId);
    unsigned int id = selectedChar.Get();
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        CCCreatureStats *stats = c->stats.Get();
        if (stats != 0)
        {
            stats->UpdateQuickbarUsable();
            stats->RebuildQuickbar();
            stats->RefreshCreatureAttributes();
        }
    }
}

// From src/GUI/0x0060C890_GUI_DragonAgeGUISystem_SelectDefaultCharacter.cpp
// FUNCTION: 0x0060C890
void GUI::DragonAgeGUISystem::SelectDefaultCharacter()
{
    if (followerForGui != 0xffffffff)
    {
        SetSelectedChar(followerForGui);
        followerForGui = 0xffffffff;
        return;
    }
    g_clientExoApp->GetParty();
    int id;
    if (g_clientExoApp == 0)
    {
        id = -1;
    }
    else
    {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->isSummonedCreature.Get())
    {
        if (g_clientExoApp->GetGameMode() == ScriptConst::GM_GUI)
        {
            int obj = c->GetSummonEffectObject();
            if (obj != -1)
            {
                id = obj;
            }
        }
    }
    SetSelectedChar(id);
}

// From src/GUI/0x0060C920_GUI_DragonAgeGUISystem_IsMovieOnStage.cpp
// FUNCTION: 0x0060C920
bool GUI::DragonAgeGUISystem::IsMovieOnStage(const void *movieName, const void *name)
{
    GuiMovie *movie = scaleformManager->FindMovie(*static_cast<const ECBase::ECString *>(movieName));
    if (movie != 0)
    {
        GFxValue result;
        GFxValue args(static_cast<const ECBase::ECString *>(name)->c_str());
        movie->Invoke("MovieUtils.IsMovieOnStage", &result, &args, 1);
        return result.GetBool();
    }
    return false;
}

// From src/GUI/0x0060C990_GUI_DragonAgeGUISystem_CallFunctionOnMovie.cpp
// FUNCTION: 0x0060C990
void GUI::DragonAgeGUISystem::CallFunctionOnMovie(void *name, void *a, void *b)
{
    GuiMovie *movie = scaleformManager->FindMovie(*static_cast<const ECBase::ECString *>(name));
    if (movie != 0)
    {
        GFxValue result;
        GFxValue args[2];
        args[0].SetStringW(static_cast<const ECBase::ECString *>(a)->c_str());
        args[1].SetStringW(static_cast<const ECBase::ECString *>(b)->c_str());
        movie->Invoke("MovieUtils.CallFunctionOnMovie", &result, args, 2);
    }
}

// From
// src/GUI/0x0060CB10_GUI_DragonAgeGUISystem_RegisterHandler_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x0060CB10
void GUI::DragonAgeGUISystem::RegisterHandler_SetFullScreenGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<
        GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
        &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage>
        Handler;
    void *memory = ::operator new(sizeof(Handler));
    Handler *h;
    if (memory)
    {
        h = ConstructHandler(static_cast<Handler *>(memory),
                             &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage);
    }
    else
    {
        h = 0;
    }
    if ((SetFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        SetFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   reinterpret_cast<unsigned int *>(&SetFullScreenGUIMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060CBC0_GUI_DragonAgeGUISystem_RegisterHandler_ToggleMainInterfaceMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, ToggleMainInterfaceMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage>
    Handler_0x0060CBC0;
template <> inline Handler_0x0060CBC0::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const ToggleMainInterfaceMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const ToggleMainInterfaceMessage &)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060CBC0
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage()
{
    Handler_0x0060CBC0 *h = new Handler_0x0060CBC0;
    if ((ToggleMainInterfaceMessage::GetType::s_guard & 1) == 0)
    {
        ToggleMainInterfaceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleMainInterfaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ToggleMainInterfaceMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060CC70_GUI_DragonAgeGUISystem_RegisterHandler_HideFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, HideFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage>
    Handler_0x0060CC70;
template <> inline Handler_0x0060CC70::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const HideFullScreenGUIMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const HideFullScreenGUIMessage &)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060CC70
void GUI::DragonAgeGUISystem::RegisterHandler_HideFullScreenGUIMessage()
{
    Handler_0x0060CC70 *h = new Handler_0x0060CC70;
    if ((HideFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&HideFullScreenGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060CD20_GUI_DragonAgeGUISystem_RegisterHandler_DisplayContextMenuMessage.cpp
// Retain the receiver inheritance needed here alongside the overload catalogue.

typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const DisplayContextMenuMessage &);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayContextMenuMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    ContextMenuHandler;
__forceinline void InitializeHandler(ContextMenuHandler *p, HandlerFn fp)
{
    p->ContextMenuHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<HandlerFn *>(&p->handlerFn) = fp;
}

__forceinline void InitDisplayContextMenuType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        DisplayContextMenuMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}

// FUNCTION: 0x0060CD20
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayContextMenuMessage()
{
    void *storage = ::operator new(sizeof(ContextMenuHandler));
    ContextMenuHandler *h;
    if (storage)
    {
        InitializeHandler((ContextMenuHandler *)storage, &GUI::DragonAgeGUISystem::HandleMessage);
        h = (ContextMenuHandler *)storage;
    }
    else
    {
        h = 0;
    }
    InitDisplayContextMenuType();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DisplayContextMenuMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060CDD0_GUI_DragonAgeGUISystem_RegisterHandler_HideContextMenuMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideContextMenuMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage>
    Handler_0x0060CDD0;
template <> inline Handler_0x0060CDD0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const HideContextMenuMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage;
}

extern unsigned DAT_00C331FC;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x0060CDD0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContextMenuMessage()
{
    Handler_0x0060CDD0 *h = new Handler_0x0060CDD0;
    if ((DAT_00C331FC & 1) == 0)
    {
        DAT_00C331FC |= 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&HideContextMenuMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060CE80_GUI_DragonAgeGUISystem_RegisterHandler_ShowInventoryGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowInventoryGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage>
    Handler_0x0060CE80;
template <> inline Handler_0x0060CE80::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowInventoryGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowInventoryGUIMessage;
}

extern unsigned DAT_00c33238;

// FUNCTION: 0x0060CE80
void GUI::DragonAgeGUISystem::RegisterHandler_ShowInventoryGUIMessage()
{
    Handler_0x0060CE80 *h = new Handler_0x0060CE80;
    if ((DAT_00c33238 & 1) == 0)
    {
        DAT_00c33238 |= 1;
        ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        (unsigned int *)StaticClassInfo(), reinterpret_cast<unsigned int *>(&ShowInventoryGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060CF10_GUI_DragonAgeGUISystem_RegisterHandler_HideInventoryGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideInventoryGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage>
    Handler_0x0060CF10;
template <> inline Handler_0x0060CF10::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::HideInventoryGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage;
}

// FUNCTION: 0x0060CF10
void GUI::DragonAgeGUISystem::RegisterHandler_HideInventoryGUIMessage()
{
    Handler_0x0060CF10 *h = new Handler_0x0060CF10;
    if ((GUI::HideInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideInventoryGUIMessage::GetType::s_guard |= 1;
        GUI::HideInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::HideInventoryGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060CFA0_GUI_DragonAgeGUISystem_RegisterHandler_ShowJournalGUIMessage.cpp
inline void *GUI::ShowJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace Messages
{
namespace Private
{
template <>
inline MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::ShowJournalGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage>::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::ShowJournalGUIMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}
} // namespace Private
} // namespace Messages

// FUNCTION: 0x0060CFA0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowJournalGUIMessage()
{
    MessageRegistry *reg = (MessageRegistry *)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem, ShowJournalGUIMessage,
                                                            &DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage>
        Handler;
    Handler *h = new Handler;
    reg->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(static_cast<ShowJournalGUIMessage *>(0)->ShowJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060D030_GUI_DragonAgeGUISystem_RegisterHandler_HideJournalGUIMessage.cpp
inline void *GUI::HideJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace Messages
{
namespace Private
{
template <>
inline MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::HideJournalGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage>::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::HideJournalGUIMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}
} // namespace Private
} // namespace Messages

// FUNCTION: 0x0060D030
void GUI::DragonAgeGUISystem::RegisterHandler_HideJournalGUIMessage()
{
    MessageRegistry *reg = (MessageRegistry *)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem, HideJournalGUIMessage,
                                                            &DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage>
        Handler;
    Handler *h = new Handler;
    reg->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(static_cast<HideJournalGUIMessage *>(0)->HideJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060D0C0_GUI_DragonAgeGUISystem_RegisterHandler_ShowCharGenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowCharGenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage>
    Handler_0x0060D0C0;
template <> inline Handler_0x0060D0C0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowCharGenGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage;
}

// FUNCTION: 0x0060D0C0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCharGenGUIMessage()
{
    Handler_0x0060D0C0 *h = new Handler_0x0060D0C0;
    if ((GUI::ShowCharGenGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowCharGenGUIMessage::GetType::s_guard |= 1;
        GUI::ShowCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::ShowCharGenGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D150_GUI_DragonAgeGUISystem_RegisterHandler_HideCharGenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideCharGenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage>
    Handler_0x0060D150;
template <> inline Handler_0x0060D150::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::HideCharGenGUIMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage;
}

// FUNCTION: 0x0060D150
void GUI::DragonAgeGUISystem::RegisterHandler_HideCharGenGUIMessage()
{
    Handler_0x0060D150 *h = new Handler_0x0060D150();
    if ((GUI::HideCharGenGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideCharGenGUIMessage::GetType::s_guard |= 1;
        GUI::HideCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::HideCharGenGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D1E0_GUI_DragonAgeGUISystem_RegisterHandler_ShowCraftingGUIMessage.cpp
// The observer and registry headers describe different legacy vector
// interfaces. The handler header supplies callback interfaces rather than
// receiver layouts.

extern unsigned int DAT_00C1D264;

template <>
inline Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, ShowCraftingGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const ShowCraftingGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage;
}

// FUNCTION: 0x0060D1E0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCraftingGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<
        GUI::DragonAgeGUISystem, ShowCraftingGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage>
        Handler;
    Handler *h = new Handler;
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        ShowCraftingGUIMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShowCraftingGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D290_GUI_DragonAgeGUISystem_RegisterHandler_HideCraftingGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideCraftingGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage>
    Handler_0x0060D290;
template <> inline Handler_0x0060D290::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const HideCraftingGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage;
}

// FUNCTION: 0x0060D290
void GUI::DragonAgeGUISystem::RegisterHandler_HideCraftingGUIMessage()
{
    Handler_0x0060D290 *h = new Handler_0x0060D290();
    if ((HideCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideCraftingGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&HideCraftingGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D340_GUI_DragonAgeGUISystem_RegisterHandler_ShowContainerGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowContainerGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage>
    Handler_0x0060D340;
template <> inline Handler_0x0060D340::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowContainerGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage;
}

extern unsigned DAT_00c33358;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage()
{
    Handler_0x0060D340 *h = new Handler_0x0060D340;
    if ((DAT_00c33358 & 1) == 0)
    {
        DAT_00c33358 |= 1;
        GUI::ShowContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::ShowContainerGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D3D0_GUI_DragonAgeGUISystem_RegisterHandler_HideContainerGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideContainerGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage>
    Handler_0x0060D3D0;
template <> inline Handler_0x0060D3D0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*ContainerCallback)(const GUI::HideContainerGUIMessage &);
    *reinterpret_cast<ContainerCallback *>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage;
}

// FUNCTION: 0x0060D3D0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContainerGUIMessage()
{
    Handler_0x0060D3D0 *h = new Handler_0x0060D3D0;
    if ((HideContainerGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideContainerGUIMessage::GetType::s_guard |= 1;
        HideContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        (unsigned int *)StaticClassInfo(), reinterpret_cast<unsigned int *>(&HideContainerGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060D460_GUI_DragonAgeGUISystem_RegisterHandler_UpdateFloatyLayerStageSizeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::UpdateFloatyLayerStageSizeMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage>
    Handler_0x0060D460;
template <> inline Handler_0x0060D460::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::UpdateFloatyLayerStageSizeMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage;
}

// FUNCTION: 0x0060D460
void GUI::DragonAgeGUISystem::RegisterHandler_UpdateFloatyLayerStageSizeMessage()
{
    Handler_0x0060D460 *h = new Handler_0x0060D460;
    if ((GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard & 1) == 0)
    {
        GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard |= 1;
        GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   (unsigned int *)&GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GUI/0x0060D4F0_GUI_DragonAgeGUISystem_RegisterHandler_GoToQuestMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToQuestMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage>
    Handler_0x0060D4F0;
namespace Messages
{
namespace Private
{
template <> __forceinline Handler_0x0060D4F0::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::GoToQuestMessage &))(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage;
}
} // namespace Private
} // namespace Messages
// FUNCTION: 0x0060D4F0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToQuestMessage()
{
    void *storage = ::operator new(0x10);
    Handler_0x0060D4F0 *h = storage ? new (storage) Handler_0x0060D4F0 : 0;
    if ((GoToQuestMessage::GetType::s_guard & 1) == 0)
    {
        GoToQuestMessage::GetType::s_guard |= 1;
        GoToQuestMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GoToQuestMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GUI/0x0060D580_GUI_DragonAgeGUISystem_RegisterHandler_GoToCodexMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToCodexMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage>
    Handler_0x0060D580;
template <> inline Handler_0x0060D580::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToCodexMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage;
}

// FUNCTION: 0x0060D580
void GUI::DragonAgeGUISystem::RegisterHandler_GoToCodexMessage()
{
    Handler_0x0060D580 *h = new Handler_0x0060D580;
    if ((GUI::GoToCodexMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToCodexMessage::GetType::s_guard |= 1;
        GUI::GoToCodexMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToCodexMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D610_GUI_DragonAgeGUISystem_RegisterHandler_GoToJournalPRCTabMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::GoToJournalPRCTabMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage>
    Handler_0x0060D610;
template <> inline Handler_0x0060D610::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::GoToJournalPRCTabMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage;
}

extern int DAT_00c3340c;

// FUNCTION: 0x0060D610
void GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage()
{
    Handler_0x0060D610 *h = new Handler_0x0060D610();
    if ((DAT_00c3340c & 1) == 0)
    {
        DAT_00c3340c |= 1;
        GUI::GoToJournalPRCTabMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToJournalPRCTabMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D6A0_GUI_DragonAgeGUISystem_RegisterHandler_GoToItemMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToItemMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage>
    Handler_0x0060D6A0;
template <> inline Handler_0x0060D6A0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToItemMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage;
}

// FUNCTION: 0x0060D6A0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToItemMessage()
{
    Handler_0x0060D6A0 *h = new Handler_0x0060D6A0();
    if ((GUI::GoToItemMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToItemMessage::GetType::s_guard = GUI::GoToItemMessage::GetType::s_guard | 1;
        GUI::GoToItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToItemMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D730_GUI_DragonAgeGUISystem_RegisterHandler_GoToLevelUpMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToLevelUpMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage>
    Handler_0x0060D730;
template <> inline Handler_0x0060D730::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToLevelUpMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage;
}

// FUNCTION: 0x0060D730
void GUI::DragonAgeGUISystem::RegisterHandler_GoToLevelUpMessage()
{
    Handler_0x0060D730 *h = new Handler_0x0060D730();
    if ((GUI::GoToLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToLevelUpMessage::GetType::s_guard = GUI::GoToLevelUpMessage::GetType::s_guard | 1;
        GUI::GoToLevelUpMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToLevelUpMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D7C0_GUI_DragonAgeGUISystem_RegisterHandler_GoToGuiWithFollowerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::GoToGuiWithFollowerMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage>
    Handler_0x0060D7C0;
template <> inline Handler_0x0060D7C0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::GoToGuiWithFollowerMessage &);
    *reinterpret_cast<HandlerFn *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage;
}

// FUNCTION: 0x0060D7C0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToGuiWithFollowerMessage()
{
    Handler_0x0060D7C0 *h = new Handler_0x0060D7C0;
    if ((GUI::GoToGuiWithFollowerMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToGuiWithFollowerMessage::GetType::s_guard |= 1;
        GUI::GoToGuiWithFollowerMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToGuiWithFollowerMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D850_GUI_DragonAgeGUISystem_RegisterHandler_GoToStoreMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToStoreMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage>
    Handler_0x0060D850;
template <> inline Handler_0x0060D850::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const GUI::GoToStoreMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToStoreMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToStoreMessage &)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060D850
void GUI::DragonAgeGUISystem::RegisterHandler_GoToStoreMessage()
{
    Handler_0x0060D850 *h = new Handler_0x0060D850;
    if ((GoToStoreMessage::GetType::s_guard & 1) == 0)
    {
        GoToStoreMessage::GetType::s_guard |= 1;
        GoToStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToStoreMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D8E0_GUI_DragonAgeGUISystem_RegisterHandler_GoToForumsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForumsMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage>
    Handler_0x0060D8E0;
template <> inline Handler_0x0060D8E0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToForumsMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage;
}

// FUNCTION: 0x0060D8E0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage()
{
    Handler_0x0060D8E0 *h = new Handler_0x0060D8E0;
    if ((GUI::GoToForumsMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToForumsMessage::GetType::s_guard |= 1;
        GUI::GoToForumsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToForumsMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060D970_GUI_DragonAgeGUISystem_RegisterHandler_GoToOnlineProfileMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::GoToOnlineProfileMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>
    Handler_0x0060D970;
template <> inline Handler_0x0060D970::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToOnlineProfileMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage;
}

// FUNCTION: 0x0060D970
void GUI::DragonAgeGUISystem::RegisterHandler_GoToOnlineProfileMessage()
{
    Handler_0x0060D970 *h = new Handler_0x0060D970;
    if ((GUI::GoToOnlineProfileMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToOnlineProfileMessage::GetType::s_guard |= 1;
        GUI::GoToOnlineProfileMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GoToOnlineProfileMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060DA00_GUI_DragonAgeGUISystem_RegisterHandler_GoToForgotPasswordMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::GoToForgotPasswordMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage>
    Handler_0x0060DA00;
template <> inline Handler_0x0060DA00::MemberFunctionMessageHandler()
{
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToForgotPasswordMessage &)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToForgotPasswordMessage;
}

// FUNCTION: 0x0060DA00
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForgotPasswordMessage()
{
    Handler_0x0060DA00 *h = new Handler_0x0060DA00;
    if ((GoToForgotPasswordMessage::GetType::s_guard & 1) == 0)
    {
        GoToForgotPasswordMessage::GetType::s_guard = GoToForgotPasswordMessage::GetType::s_guard | 1;
        GoToForgotPasswordMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GoToForgotPasswordMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060DA90_GUI_DragonAgeGUISystem_RegisterHandler_ShowDialogBoxMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowDialogBoxMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage>
    Handler_0x0060DA90;
template <> inline Handler_0x0060DA90::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::ShowDialogBoxMessage &);
    *reinterpret_cast<HandlerFn *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowDialogBoxMessage;
}

// FUNCTION: 0x0060DA90
void GUI::DragonAgeGUISystem::RegisterHandler_ShowDialogBoxMessage()
{
    Handler_0x0060DA90 *h = new Handler_0x0060DA90;
    if ((ShowDialogBoxMessage::GetType::s_guard & 1) == 0)
    {
        ShowDialogBoxMessage::GetType::s_guard |= 1;
        ShowDialogBoxMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   reinterpret_cast<unsigned int *>(&ShowDialogBoxMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060DB20_GUI_DragonAgeGUISystem_RegisterHandler_ShowItemSplitDialogMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::ShowItemSplitDialogMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage>
    Handler_0x0060DB20;
template <> inline Handler_0x0060DB20::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowItemSplitDialogMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowItemSplitDialogMessage;
}

// FUNCTION: 0x0060DB20
void GUI::DragonAgeGUISystem::RegisterHandler_ShowItemSplitDialogMessage()
{
    Handler_0x0060DB20 *h = new Handler_0x0060DB20;
    if ((ShowItemSplitDialogMessage::GetType::s_guard & 1) == 0)
    {
        ShowItemSplitDialogMessage::GetType::s_guard |= 1;
        ShowItemSplitDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        (unsigned int *)StaticClassInfo(), reinterpret_cast<unsigned int *>(&ShowItemSplitDialogMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060DBB0_GUI_DragonAgeGUISystem_RegisterHandler_SetSoundSetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetSoundSetMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage>
    Handler_0x0060DBB0;
template <> inline Handler_0x0060DBB0::MemberFunctionMessageHandler()
{
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SetSoundSetMessage &)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage;
}

// FUNCTION: 0x0060DBB0
void GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage()
{
    Handler_0x0060DBB0 *h = new Handler_0x0060DBB0;
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        SetSoundSetMessage::GetType::s_guard = SetSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SetSoundSetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060DC60_GUI_DragonAgeGUISystem_RegisterHandler_TestSoundSetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::TestSoundSetMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage>
    Handler_0x0060DC60;
template <> inline Handler_0x0060DC60::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::TestSoundSetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage;
}

// FUNCTION: 0x0060DC60
void GUI::DragonAgeGUISystem::RegisterHandler_TestSoundSetMessage()
{
    Handler_0x0060DC60 *h = new Handler_0x0060DC60;
    if ((GUI::TestSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        GUI::TestSoundSetMessage::GetType::s_guard |= 1;
        GUI::TestSoundSetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::TestSoundSetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060DCF0_GUI_DragonAgeGUISystem_RegisterHandler_ForceInventoryRefreshMessage.cpp
inline void *GUI::ForceInventoryRefreshMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, GUI::ForceInventoryRefreshMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage>
    Handler_0x0060DCF0;
template <> inline Handler_0x0060DCF0::MemberFunctionMessageHandler()
{
    union {
        bool (GUI::DragonAgeGUISystem::*method)(const GUI::ForceInventoryRefreshMessage &);
        struct
        {
            int address;
            int adjustment;
        } parts;
    } fn;
    fn.method = &GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage;
    *reinterpret_cast<__int64 *>(&handlerFn) = *reinterpret_cast<__int64 *>(&fn.method);
}

// FUNCTION: 0x0060DCF0
void GUI::DragonAgeGUISystem::RegisterHandler_ForceInventoryRefreshMessage()
{
    Handler_0x0060DCF0 *p = (Handler_0x0060DCF0 *)::operator new(0x10);
    Handler_0x0060DCF0 *h;
    if (p != 0)
    {
        p->Handler_0x0060DCF0::MemberFunctionMessageHandler();
        h = p;
    }
    else
    {
        h = 0;
    }
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(((ForceInventoryRefreshMessage *)0)->ForceInventoryRefreshMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0060EA60_GUI_DragonAgeGUISystem_SetGuiHighlight.cpp
// FUNCTION: 0x0060EA60
void GUI::DragonAgeGUISystem::SetGuiHighlight(unsigned index, bool highlight, int arg)
{
    ECBase::ECDynArray<HighlightInfo *> *view = attr1b4.GetValueAddress();
    if (index < view->InlineSize())
    {
        (*view)[index]->attrBool58.Set(highlight);
        (*view)[index]->attrInt68.Set(arg);
        attr1b4.NotifyObservers();
    }
}

// From src/GUI/0x0060EAE0_GUI_DragonAgeGUISystem_SetAllGuiHighlights.cpp
// FUNCTION: 0x0060EAE0
void GUI::DragonAgeGUISystem::SetAllGuiHighlights(bool on)
{
    ECBase::ECDynArray<HighlightInfo *> *arr = attr1b4.GetValueAddress();
    unsigned int count = arr->InlineSize();
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            SetGuiHighlight(index, on, 0);
            index = index + 1;
        } while (index < count);
    }
}

// From src/GUI/0x0060EBD0_GUI_DragonAgeGUISystem_Unload.cpp
// FUNCTION: 0x0060EBD0
void GUI::DragonAgeGUISystem::Unload()
{
    CloseScene(ScriptConst::GUI_QUICKBAR);
    SetAllGuiHighlights(false);
    UncacheAllScenes();
}

// From src/GUI/0x0060EBF0_GUI_DragonAgeGUISystem_InvokeOnScene.cpp
// FUNCTION: 0x0060EBF0
void GUI::DragonAgeGUISystem::InvokeOnScene(int sceneId, ECBase::ECString *function, ECBase::ECString *argument)
{
    GUIScene *scene = Scene(sceneId);
    if (scene != 0)
    {
        GuiMovie *movie = scaleformManager->FindMovie(*scene->filename.GetValueAddress());
        if (movie != 0)
        {
            ECBase::ECString a = argument->Trim(DAT_00ADEE0C);
            GFxValue result;
            GFxValue args[1];
            args[0].SetStringW(a.c_str());
            movie->Invoke(function->ToNarrow().c_str(), &result, args, 1);
        }
    }
}

// From
// src/GUI/0x0060ED40_GUI_DragonAgeGUISystem_HandleMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x0060ED40
bool GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage(const ::GUI::InvokeCallbackMessage &message)
{
    GuiMovie *movie = scaleformManager->FindMovie(message.movieName);
    if (movie != 0)
    {
        ECBase::ECString a = const_cast<ECBase::ECString &>(message.argument).Trim(DAT_00ADEE0C);
        GFxValue result;
        GFxValue args(a.c_str());
        movie->Invoke(const_cast<ECBase::ECString &>(message.functionName).ToNarrow().c_str(), &result, &args, 1);
        return true;
    }
    return false;
}

namespace SmartData
{
template <class T, template <class> class L, template <class> class S, class N>
__declspec(noinline) T Attribute<T, L, S, N>::Get() throw()
{
    return this->value;
}
} // namespace SmartData

namespace ECBase
{
template <class T> __declspec(noinline) int ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return (int)(it - this->begin());
}
} // namespace ECBase

// From src/GUI/0x0060EE60_GUI_DragonAgeGUISystem_SelectAdjacentCharacter.cpp
// FUNCTION: 0x0060EE60
void GUI::DragonAgeGUISystem::SelectAdjacentCharacter(int direction)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        return;
    }
    ECBase::ECDynArray<unsigned int> *list;
    if (!party->IsInCamp())
    {
        list = &party->activePartyIds;
    }
    else
    {
        list = party->poolMembers.GetValueAddress();
    }
    if (list == 0)
    {
        return;
    }
    unsigned int count = list->size();
    unsigned int index = (unsigned int)list->IndexOf(selectedChar.Get());
    if (index == 0xffffffff)
    {
        return;
    }
    unsigned int step = count + (unsigned int)direction;
    ECBase::ECDynArray<unsigned int> *summons = party->summons.GetValueAddress();
    do
    {
        index = (step + index) % count;
        if (!summons->VectorContains((*list)[index]))
        {
            if ((*list)[index] != 0xffffffff)
            {
                break;
            }
            if ((*list)[index] == selectedChar.Get())
            {
                break;
            }
            if (party->ForScript_GetFollowerState((*list)[index]) == ScriptConst::FOLLOWER_STATE_UNAVAILABLE)
            {
                break;
            }
        }
    } while (true);

    SetSelectedChar(*(unsigned int *)list->At(index));
    GUIScene *scene = Scene(ScriptConst::GUI_CHARACTER_RECORD);
    if (scene != 0 && scene->shown && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0)
    {
        CGameObject *mod = g_clientExoApp->GetModule();
        unsigned int moduleId = mod->CGameObject_data.Get();
        CScriptEvent *ev = new CScriptEvent();
        ev->type = ScriptConst::EVENT_TYPE_CHAR_RECORD_OPENED;
        ev->creator = moduleId;
        ev->SetObject(0, *(unsigned int *)list->At(index));
        AIMaster *ai = g_clientExoApp->aiMaster;
        if (ai != 0)
        {
            ai->DeliverNow(moduleId, moduleId, AIEventKindScript, ev);
        }
    }
}

// From
// src/GUI/0x0060F130_GUI_DragonAgeGUISystem_RegisterHandler_InvokeCallbackMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::InvokeCallbackMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage>
    Handler_0x0060F130;
template <> inline Handler_0x0060F130::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::InvokeCallbackMessage &);
    *reinterpret_cast<HandlerFn *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_InvokeCallbackMessage;
}

// FUNCTION: 0x0060F130
void GUI::DragonAgeGUISystem::RegisterHandler_InvokeCallbackMessage()
{
    Handler_0x0060F130 *h = new Handler_0x0060F130;
    if ((GUI::InvokeCallbackMessage::GetType::s_guard & 1) == 0)
    {
        GUI::InvokeCallbackMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUI::InvokeCallbackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::InvokeCallbackMessage::s_classInfo,
                   (unsigned int)h);
}

// From src/GUI/0x0060F240_GUI_DragonAgeGUISystem_PopAllFullScreens.cpp
// FUNCTION: 0x0060F240
void GUI::DragonAgeGUISystem::PopAllFullScreens()
{
    if (!fullScreens.empty())
    {
        do
        {
            PopFullScreen();
        } while (!fullScreens.empty());
    }
}

// From
// src/GUI/0x0060F270_GUI_DragonAgeGUISystem_HandleMessage_PopGUIScreenMessage.cpp
// FUNCTION: 0x0060F270
bool GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage(const ::PopGUIScreenMessage &message)
{
    PopFullScreen();
    if (fullScreens.empty())
    {
        FinishFullScreenGUIForMode();
    }
    return false;
}

// From
// src/GUI/0x0060F2A0_GUI_DragonAgeGUISystem_HandleMessage_ToggleFullScreenGUIMessage.cpp
// FUNCTION: 0x0060F2A0
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage(const ::ToggleFullScreenGUIMessage &message)
{
    int id = SceneIdByName(message.name);
    if (id != InvalidSceneId)
    {
        if (fullScreens.InlineSize() != 0)
        {
            if (fullScreens.Back() == id)
            {
                HideFullScreenGUIMessage msg;
                HandleMessage_HideFullScreenGUIMessage(msg);
                return true;
            }
        }
        HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(message.name));
        return true;
    }
    return false;
}

// From
// src/GUI/0x0060F3B0_GUI_DragonAgeGUISystem_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x0060F3B0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage &message)
{
    SelectAdjacentCharacter(1);
    return true;
}

// From
// src/GUI/0x0060F3C0_GUI_DragonAgeGUISystem_HandleMessage_SelectPreviousCharacterMessage.cpp
// FUNCTION: 0x0060F3C0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage(
    const ::SelectPreviousCharacterMessage &message)
{
    SelectAdjacentCharacter(-1);
    return true;
}

// From
// src/GUI/0x0060F3D0_GUI_DragonAgeGUISystem_HandleMessage_StartDraggingMessage.cpp
// FUNCTION: 0x0060F3D0
bool GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage(const ::GUI::StartDraggingMessage &message)
{
    attr194.Set(true);
    ECBase::ECDynArray<GuiMovie *> &movies =
        reinterpret_cast<ECBase::ECDynArray<GuiMovie *> &>(scaleformManager->hoveredMovies);
    tooltipMovie = movies.empty() ? 0 : movies.Back();

    GuiMovie *movie = scaleformManager->FindMovie(L"Tooltips");
    if (movie != 0)
    {
        int out[2];
        {
            int key = 0x2b;
            Input::Get()->AxisPair(out, &key);
        }
        GFxMouseEvent ev;
        float fx = (float)out[0];
        ev.SpecialKeysState.States = 0;
        ev.x = fx;
        ev.Type = GFxEvent::MouseDown;
        ev.y = (float)out[1];
        ev.ScrollDelta = 0.0f;
        ev.Button = 0;
        ev.MouseIndex = 0;
        {
            movie->GetMovieView()->HandleEvent(ev);
        }
        movie->SendMouseMove(out, true);
        movie->Step(0.0f, 0.0f, false);
        GFxValue args[2];
        args[0].SetNumber(message.unk4);
        args[1].SetNumber(message.unk8);
        movie->Invoke("Tooltips.StartDragging", 0, args, 2);
    }
    scaleformManager->StartDragging(scaleformManager->FindMovie(L"Tooltips"));
    return true;
}

// From
// src/GUI/0x0060F5E0_GUI_DragonAgeGUISystem_HandleMessage_StopDraggingMessage.cpp
// FUNCTION: 0x0060F5E0
bool GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage(const ::GUI::StopDraggingMessage &message)
{
    attr194.Set(false);
    ScaleformManager *mgr = scaleformManager;
    ECBase::ECDynArray<GuiMovie *> &movies = reinterpret_cast<ECBase::ECDynArray<GuiMovie *> &>(mgr->hoveredMovies);
    GuiMovie *m = 0;
    if (!movies.empty())
        m = movies.Back();
    if (!m)
        m = tooltipMovie;
    if (m)
    {
        GFxValue arg;
        arg.SetBoolean(*reinterpret_cast<const bool *>(&message.field_0x4));
        m->Invoke("Behaviour.DragAndDropable.StopExternalDrag", 0, &arg, 1);
    }
    {
        scaleformManager->StopDragging(scaleformManager->FindMovie(L"Tooltips"));
    }
    tooltipMovie = 0;
    return true;
}

// From
// src/GUI/0x0060F6E0_GUI_DragonAgeGUISystem_RegisterHandler_PopGUIScreenMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, PopGUIScreenMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage>
    Handler_0x0060F6E0;
template <> inline Handler_0x0060F6E0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const PopGUIScreenMessage &);
    *reinterpret_cast<HandlerFn *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage;
}

// FUNCTION: 0x0060F6E0
void GUI::DragonAgeGUISystem::RegisterHandler_PopGUIScreenMessage()
{
    Handler_0x0060F6E0 *h = new Handler_0x0060F6E0;
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PopGUIScreenMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PopGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PopGUIScreenMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060F790_GUI_DragonAgeGUISystem_RegisterHandler_ToggleFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, ToggleFullScreenGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage>
    Handler_0x0060F790;
template <> inline Handler_0x0060F790::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const ToggleFullScreenGUIMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const ToggleFullScreenGUIMessage &)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060F790
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleFullScreenGUIMessage()
{
    Handler_0x0060F790 *h = new Handler_0x0060F790;
    if ((ToggleFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ToggleFullScreenGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060F840_GUI_DragonAgeGUISystem_RegisterHandler_SelectNextCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, SelectNextCharacterMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage>
    Handler_0x0060F840;
template <> inline Handler_0x0060F840::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const SelectNextCharacterMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage;
}

// FUNCTION: 0x0060F840
void GUI::DragonAgeGUISystem::RegisterHandler_SelectNextCharacterMessage()
{
    Handler_0x0060F840 *h = new Handler_0x0060F840;
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectNextCharacterMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060F8F0_GUI_DragonAgeGUISystem_RegisterHandler_SelectPreviousCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, SelectPreviousCharacterMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage>
    Handler_0x0060F8F0;
template <> inline Handler_0x0060F8F0::MemberFunctionMessageHandler()
{
}
__forceinline Handler_0x0060F8F0 *ConstructPreviousCharHandler(
    Handler_0x0060F8F0 *h, bool (GUI::DragonAgeGUISystem::*callback)(const SelectPreviousCharacterMessage &))
{
    h->Handler_0x0060F8F0::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SelectPreviousCharacterMessage &)>(&h->handlerFn) =
        callback;
    return h;
}

// FUNCTION: 0x0060F8F0
void GUI::DragonAgeGUISystem::RegisterHandler_SelectPreviousCharacterMessage()
{
    void *memory = ::operator new(sizeof(Handler_0x0060F8F0));
    Handler_0x0060F8F0 *h;
    if (memory)
    {
        h = ConstructPreviousCharHandler(static_cast<Handler_0x0060F8F0 *>(memory),
                                         &GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage);
    }
    else
    {
        h = 0;
    }
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   reinterpret_cast<unsigned int *>(&SelectPreviousCharacterMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x0060F9A0_GUI_DragonAgeGUISystem_RegisterHandler_StartDraggingMessage.cpp
__forceinline void *GUI::StartDraggingMessage::GetType()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::StartDraggingMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage>
    Handler_0x0060F9A0;
template <> inline Handler_0x0060F9A0::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::StartDraggingMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage;
}

// FUNCTION: 0x0060F9A0
void GUI::DragonAgeGUISystem::RegisterHandler_StartDraggingMessage()
{
    Handler_0x0060F9A0 *h = new Handler_0x0060F9A0();
    ((GUI::StartDraggingMessage *)0)->GUI::StartDraggingMessage::GetType();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::StartDraggingMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060FA30_GUI_DragonAgeGUISystem_RegisterHandler_StopDraggingMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::StopDraggingMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage>
    Handler_0x0060FA30;
template <> inline Handler_0x0060FA30::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const GUI::StopDraggingMessage &);
    *reinterpret_cast<HandlerFn *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_StopDraggingMessage;
}
__forceinline void *StopDraggingType()
{
    typedef struct GUI::StopDraggingMessage::GetType TypeGuard;
    if ((TypeGuard::s_guard & 1) == 0)
    {
        TypeGuard::s_guard |= 1;
        GUI::StopDraggingMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::StopDraggingMessage::s_classInfo;
}

// FUNCTION: 0x0060FA30
void GUI::DragonAgeGUISystem::RegisterHandler_StopDraggingMessage()
{
    Handler_0x0060FA30 *h = new Handler_0x0060FA30();
    StopDraggingType();
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&StopDraggingMessage::s_classInfo,
                   (unsigned int)h);
}

// From src/GUI/0x0060FAC0_GUI_DragonAgeGUISystem_HideAndUnstack.cpp
// FUNCTION: 0x0060FAC0
void GUI::DragonAgeGUISystem::HideAndUnstack(int sceneId)
{
    CloseScene(sceneId);
    fullScreens.RemoveValue(sceneId);
}

// From
// src/GUI/0x0060FAF0_GUI_DragonAgeGUISystem_HandleMessage_HideGUIScreenMessage.cpp
// FUNCTION: 0x0060FAF0
bool GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage(const ::HideGUIScreenMessage &message)
{
    int id = SceneIdByName(message.screenNameStr);
    if (id != InvalidSceneId)
    {
        HideAndUnstack(id);
        if (fullScreens.empty())
        {
            GameModeGUI *gui =
                static_cast<GameModeGUI *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_GUI]);
            if (gui != 0)
            {
                gui->SetFinished();
                return true;
            }
        }
    }
    return false;
}

// From
// src/GUI/0x0060FB50_GUI_DragonAgeGUISystem_HandleMessage_DialogBoxClosedMessage.cpp
// FUNCTION: 0x0060FB50
bool GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage(const ::GUI::DialogBoxClosedMessage &message)
{
    int id = ScriptConst::GUI_POPUP_LAYER;
    fullScreens.RemoveValue(id);
    if (fullScreens.empty())
    {
        GameModeGUI *gui = static_cast<GameModeGUI *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_GUI]);
        if (gui != 0)
        {
            gui->SetFinished();
        }
    }
    dialogBoxUp = false;
    return true;
}

// From
// src/GUI/0x0060FEA0_GUI_DragonAgeGUISystem_RegisterHandler_HideGUIScreenMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideGUIScreenMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage>
    Handler_0x0060FEA0;
template <> inline Handler_0x0060FEA0::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const HideGUIScreenMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const HideGUIScreenMessage &)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060FEA0
void GUI::DragonAgeGUISystem::RegisterHandler_HideGUIScreenMessage()
{
    Handler_0x0060FEA0 *h = new Handler_0x0060FEA0;
    if ((HideGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        HideGUIScreenMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&HideGUIScreenMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x0060FF50_GUI_DragonAgeGUISystem_RegisterHandler_DialogBoxClosedMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::DialogBoxClosedMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060FF50;
template <> inline Handler_0x0060FF50::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const GUI::DialogBoxClosedMessage &) =
        &GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::DialogBoxClosedMessage &)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060FF50
void GUI::DragonAgeGUISystem::RegisterHandler_DialogBoxClosedMessage()
{
    Handler_0x0060FF50 *h = new Handler_0x0060FF50;
    if ((DialogBoxClosedMessage::GetType::s_guard & 1) == 0)
    {
        DialogBoxClosedMessage::GetType::s_guard |= 1;
        DialogBoxClosedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DialogBoxClosedMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x00610660_GUI_DragonAgeGUISystem_DragonAgeGUISystem_constGUI_DragonAgeGUISystem.cpp
// FUNCTION: 0x00610660
GUI::DragonAgeGUISystem::DragonAgeGUISystem(const DragonAgeGUISystem &other)
    : GUISystem(), attr138(0), attr148(false), selectedChar(0u), attr16c(ECBase::ECString()), attr194(false),
      attr1a4(0), attr1b4(ECBase::ECDynArray<HighlightInfo *>(0)), fullScreenRing(0u), fullScreens(0u), str1fc(),
      str218(), attr238(false), attr248(0u), attr258(0), attr268(false)
{
}

// From src/GUI/0x00610820_GUI_DragonAgeGUISystem_ShowStartMenu.cpp
// FUNCTION: 0x00610820
void GUI::DragonAgeGUISystem::ShowStartMenu()
{
    ShowScene(ScriptConst::GUI_START_MENU);
}

// From src/GUI/0x00610830_GUI_DragonAgeGUISystem_CloseStartMenu.cpp
// FUNCTION: 0x00610830
void GUI::DragonAgeGUISystem::CloseStartMenu()
{
    CloseScene(ScriptConst::GUI_START_MENU);
}

// From src/GUI/0x00610840_GUI_DragonAgeGUISystem_ShowLoading.cpp
// FUNCTION: 0x00610840
void GUI::DragonAgeGUISystem::ShowLoading()
{
    ShowScene(ScriptConst::GUI_LOADING);
}

// From src/GUI/0x00610850_GUI_DragonAgeGUISystem_CloseLoading.cpp
// FUNCTION: 0x00610850
void GUI::DragonAgeGUISystem::CloseLoading()
{
    CloseScene(ScriptConst::GUI_LOADING);
}

// From src/GUI/0x00610860_GUI_DragonAgeGUISystem_ShowConversation.cpp
// FUNCTION: 0x00610860
void GUI::DragonAgeGUISystem::ShowConversation()
{
    ShowScene(ScriptConst::GUI_CONVERSATION);
}

// From src/GUI/0x00610870_GUI_DragonAgeGUISystem_CloseConversation.cpp
// FUNCTION: 0x00610870
void GUI::DragonAgeGUISystem::CloseConversation()
{
    CloseScene(ScriptConst::GUI_CONVERSATION);
}

// From src/GUI/0x00610880_GUI_DragonAgeGUISystem_ShowSlideshow.cpp
// FUNCTION: 0x00610880
void GUI::DragonAgeGUISystem::ShowSlideshow()
{
    ShowScene(ScriptConst::GUI_SLIDESHOW);
}

// From src/GUI/0x00610890_GUI_DragonAgeGUISystem_CloseSlideshow.cpp
// FUNCTION: 0x00610890
void GUI::DragonAgeGUISystem::CloseSlideshow()
{
    CloseScene(ScriptConst::GUI_SLIDESHOW);
}

// From src/GUI/0x006108A0_GUI_DragonAgeGUISystem_ShowCutscene.cpp
// FUNCTION: 0x006108A0
void GUI::DragonAgeGUISystem::ShowCutscene()
{
    ShowScene(ScriptConst::GUI_CUTSCENE);
}

// From src/GUI/0x006108B0_GUI_DragonAgeGUISystem_CloseCutscene.cpp
// FUNCTION: 0x006108B0
void GUI::DragonAgeGUISystem::CloseCutscene()
{
    CloseScene(ScriptConst::GUI_CUTSCENE);
}

// From src/GUI/0x006108C0_GUI_DragonAgeGUISystem_ShowContextMenu.cpp
// FUNCTION: 0x006108C0
void GUI::DragonAgeGUISystem::ShowContextMenu()
{
    ShowScene(ScriptConst::GUI_CONTEXT_MENU);
}

// From src/GUI/0x006108D0_GUI_DragonAgeGUISystem_CloseContextMenu.cpp
// FUNCTION: 0x006108D0
void GUI::DragonAgeGUISystem::CloseContextMenu()
{
    CloseScene(ScriptConst::GUI_CONTEXT_MENU);
}

// From src/GUI/0x006108E0_GUI_DragonAgeGUISystem_ShowSceneId2.cpp
// FUNCTION: 0x006108E0
void GUI::DragonAgeGUISystem::ShowSceneId2()
{
    ShowScene(ScriptConst::GUI_CONTAINER_INVENTORY);
}

// From src/GUI/0x006108F0_GUI_DragonAgeGUISystem_CloseSceneId2.cpp
// FUNCTION: 0x006108F0
void GUI::DragonAgeGUISystem::CloseSceneId2()
{
    CloseScene(ScriptConst::GUI_CONTAINER_INVENTORY);
}

// From src/GUI/0x00610900_GUI_DragonAgeGUISystem_ShowInventory.cpp
// FUNCTION: 0x00610900
void GUI::DragonAgeGUISystem::ShowInventory()
{
    ShowScene(ScriptConst::GUI_INVENTORY);
}

// From src/GUI/0x00610910_GUI_DragonAgeGUISystem_CloseInventory.cpp
// FUNCTION: 0x00610910
void GUI::DragonAgeGUISystem::CloseInventory()
{
    CloseScene(ScriptConst::GUI_INVENTORY);
}

// From src/GUI/0x00610920_GUI_DragonAgeGUISystem_ShowJournal.cpp
// FUNCTION: 0x00610920
void GUI::DragonAgeGUISystem::ShowJournal()
{
    ShowScene(ScriptConst::GUI_JOURNAL);
}

// From src/GUI/0x00610930_GUI_DragonAgeGUISystem_CloseJournal.cpp
// FUNCTION: 0x00610930
void GUI::DragonAgeGUISystem::CloseJournal()
{
    CloseScene(ScriptConst::GUI_JOURNAL);
}

// From src/GUI/0x00610940_GUI_DragonAgeGUISystem_ShowSpellsTalents.cpp
// FUNCTION: 0x00610940
void GUI::DragonAgeGUISystem::ShowSpellsTalents()
{
    ShowScene(ScriptConst::GUI_SPELLS_TALENTS);
}

// From src/GUI/0x00610950_GUI_DragonAgeGUISystem_CloseSpellsTalents.cpp
// FUNCTION: 0x00610950
void GUI::DragonAgeGUISystem::CloseSpellsTalents()
{
    CloseScene(ScriptConst::GUI_SPELLS_TALENTS);
}

// From src/GUI/0x00610960_GUI_DragonAgeGUISystem_ShowSkills.cpp
// FUNCTION: 0x00610960
void GUI::DragonAgeGUISystem::ShowSkills()
{
    ShowScene(ScriptConst::GUI_SKILLS);
}

// From src/GUI/0x00610970_GUI_DragonAgeGUISystem_CloseSkills.cpp
// FUNCTION: 0x00610970
void GUI::DragonAgeGUISystem::CloseSkills()
{
    CloseScene(ScriptConst::GUI_SKILLS);
}

// From src/GUI/0x00610980_GUI_DragonAgeGUISystem_ShowOptions.cpp
// FUNCTION: 0x00610980
void GUI::DragonAgeGUISystem::ShowOptions()
{
    ShowScene(ScriptConst::GUI_OPTIONS);
}

// From src/GUI/0x00610990_GUI_DragonAgeGUISystem_CloseOptions.cpp
// FUNCTION: 0x00610990
void GUI::DragonAgeGUISystem::CloseOptions()
{
    CloseScene(ScriptConst::GUI_OPTIONS);
}

// From src/GUI/0x006109A0_GUI_DragonAgeGUISystem_ShowMap.cpp
// FUNCTION: 0x006109A0
void GUI::DragonAgeGUISystem::ShowMap()
{
    ShowScene(ScriptConst::GUI_MAP);
}

// From src/GUI/0x006109B0_GUI_DragonAgeGUISystem_CloseMap.cpp
// FUNCTION: 0x006109B0
void GUI::DragonAgeGUISystem::CloseMap()
{
    CloseScene(ScriptConst::GUI_MAP);
}

// From src/GUI/0x006109C0_GUI_DragonAgeGUISystem_ShowWorldMap.cpp
// FUNCTION: 0x006109C0
void GUI::DragonAgeGUISystem::ShowWorldMap()
{
    ShowScene(ScriptConst::GUI_WORLD_MAP);
}

// From src/GUI/0x006109D0_GUI_DragonAgeGUISystem_CloseWorldMap.cpp
// FUNCTION: 0x006109D0
void GUI::DragonAgeGUISystem::CloseWorldMap()
{
    CloseScene(ScriptConst::GUI_WORLD_MAP);
}

// From src/GUI/0x006109E0_GUI_DragonAgeGUISystem_ShowFadeMap.cpp
// FUNCTION: 0x006109E0
void GUI::DragonAgeGUISystem::ShowFadeMap()
{
    ShowScene(ScriptConst::GUI_FADE_MAP);
}

// From src/GUI/0x006109F0_GUI_DragonAgeGUISystem_CloseFadeMap.cpp
// FUNCTION: 0x006109F0
void __thiscall GUI::DragonAgeGUISystem::CloseFadeMap()
{
    CloseScene(ScriptConst::GUI_FADE_MAP);
}

// From src/GUI/0x00610A00_GUI_DragonAgeGUISystem_ShowCharacterRecord.cpp
// FUNCTION: 0x00610A00
void GUI::DragonAgeGUISystem::ShowCharacterRecord()
{
    ShowScene(ScriptConst::GUI_CHARACTER_RECORD);
}

// From src/GUI/0x00610A10_GUI_DragonAgeGUISystem_CloseCharacterRecord.cpp
// FUNCTION: 0x00610A10
void GUI::DragonAgeGUISystem::CloseCharacterRecord()
{
    CloseScene(ScriptConst::GUI_CHARACTER_RECORD);
}

// From src/GUI/0x00610A20_GUI_DragonAgeGUISystem_ShowCharGen.cpp
// FUNCTION: 0x00610A20
void GUI::DragonAgeGUISystem::ShowCharGen()
{
    ShowScene(ScriptConst::GUI_CHAR_GEN);
}

// From src/GUI/0x00610A30_GUI_DragonAgeGUISystem_CloseCharGen.cpp
// FUNCTION: 0x00610A30
void GUI::DragonAgeGUISystem::CloseCharGen()
{
    CloseScene(ScriptConst::GUI_CHAR_GEN);
}

// From src/GUI/0x00610A40_GUI_DragonAgeGUISystem_ShowLevelUp.cpp
// FUNCTION: 0x00610A40
void GUI::DragonAgeGUISystem::ShowLevelUp()
{
    ShowScene(ScriptConst::GUI_LEVEL_UP);
}

// From src/GUI/0x00610A50_GUI_DragonAgeGUISystem_CloseLevelUp.cpp
// FUNCTION: 0x00610A50
void GUI::DragonAgeGUISystem::CloseLevelUp()
{
    CloseScene(ScriptConst::GUI_LEVEL_UP);
}

// From src/GUI/0x00610A60_GUI_DragonAgeGUISystem_ShowChanters.cpp
// FUNCTION: 0x00610A60
void GUI::DragonAgeGUISystem::ShowChanters()
{
    ShowScene(ScriptConst::GUI_CHANTERS);
}

// From src/GUI/0x00610A70_GUI_DragonAgeGUISystem_CloseChanters.cpp
// FUNCTION: 0x00610A70
void GUI::DragonAgeGUISystem::CloseChanters()
{
    CloseScene(ScriptConst::GUI_CHANTERS);
}

// From src/GUI/0x00610A80_GUI_DragonAgeGUISystem_ShowDeathScreen.cpp
// FUNCTION: 0x00610A80
void GUI::DragonAgeGUISystem::ShowDeathScreen()
{
    ShowScene(ScriptConst::GUI_DEATH_SCREEN);
}

// From src/GUI/0x00610A90_GUI_DragonAgeGUISystem_CloseDeathScreen.cpp
// FUNCTION: 0x00610A90
bool GUI::DragonAgeGUISystem::CloseDeathScreen()
{
    return CloseScene(ScriptConst::GUI_DEATH_SCREEN);
}

// From src/GUI/0x00610AA0_GUI_DragonAgeGUISystem_ShowTactics.cpp
// FUNCTION: 0x00610AA0
bool GUI::DragonAgeGUISystem::ShowTactics()
{
    return ShowScene(ScriptConst::GUI_TACTICS);
}

// From src/GUI/0x00610AB0_GUI_DragonAgeGUISystem_CloseTactics.cpp
// FUNCTION: 0x00610AB0
bool GUI::DragonAgeGUISystem::CloseTactics()
{
    return CloseScene(ScriptConst::GUI_TACTICS);
}

// From src/GUI/0x00610AC0_GUI_DragonAgeGUISystem_ShowPartyPicker.cpp
// FUNCTION: 0x00610AC0
bool GUI::DragonAgeGUISystem::ShowPartyPicker()
{
    return ShowScene(ScriptConst::GUI_PARTY_PICKER);
}

// From src/GUI/0x00610AD0_GUI_DragonAgeGUISystem_ClosePartyPicker.cpp
// FUNCTION: 0x00610AD0
bool GUI::DragonAgeGUISystem::ClosePartyPicker()
{
    return CloseScene(ScriptConst::GUI_PARTY_PICKER);
}

// From src/GUI/0x00610B10_GUI_DragonAgeGUISystem_GetClassInfo.cpp
// FUNCTION: 0x00610B10
Messages::ClassInfo *GUI::DragonAgeGUISystem::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00610B50_GUI_DragonAgeGUISystem_GetShowBookBack.cpp
// FUNCTION: 0x00610B50
bool GUI::DragonAgeGUISystem::GetShowBookBack()
{
    return attr268.Get();
}

// From src/GUI/0x00610B60_GUI_DragonAgeGUISystem_DragonAgeGUISystem.cpp
// FUNCTION: 0x00610B60
GUI::DragonAgeGUISystem::~DragonAgeGUISystem()
{
    attr1b4.GetValueAddress()->DestroyAll(0);
    GUI::DragData *p = attr1a4.Get();
    if (p != 0)
    {
        delete p;
    }
}

// From src/GUI/0x00610CE0_GUI_DragonAgeGUISystem_ShowAndPushScene.cpp
// FUNCTION: 0x00610CE0
void GUI::DragonAgeGUISystem::ShowAndPushScene(int sceneId)
{
    if (fullScreenRing.VectorContains(sceneId))
        lastRingFullScreen = sceneId;
    ShowScene(sceneId);
    fullScreens.push_back(sceneId);
}

// From
// src/GUI/0x00610D20_GUI_DragonAgeGUISystem_HandleMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00610D20
bool GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage(const ::PushGUIScreenMessage &message)
{
    int sceneId = SceneIdByName(message.name);
    if (sceneId != InvalidSceneId)
    {
        ShowAndPushScene(sceneId);
        return true;
    }
    return false;
}

// From
// src/GUI/0x00611600_GUI_DragonAgeGUISystem_RegisterHandler_PushGUIScreenMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, PushGUIScreenMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage>
    Handler_0x00611600;
template <> inline Handler_0x00611600::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const PushGUIScreenMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage;
}

extern int DAT_00c313e0;

// FUNCTION: 0x00611600
void GUI::DragonAgeGUISystem::RegisterHandler_PushGUIScreenMessage()
{
    Handler_0x00611600 *raw = (Handler_0x00611600 *)::operator new(0x10);
    Handler_0x00611600 *h;
    if (raw)
    {
        raw->Handler_0x00611600::MemberFunctionMessageHandler();
        h = raw;
    }
    else
    {
        h = 0;
    }
    if ((DAT_00c313e0 & 1) == 0)
    {
        DAT_00c313e0 |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PushGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PushGUIScreenMessage::s_classInfo,
                   (unsigned int)h);
}

// From src/GUI/0x006116B0_GUI_DragonAgeGUISystem_Clone.cpp
// FUNCTION: 0x006116B0
SmartData::SmartObject *GUI::DragonAgeGUISystem::Clone()
{
    return new DragonAgeGUISystem(*this);
}

// From src/GUI/0x00611740_GUI_DragonAgeGUISystem_ShowOnlyFullScreen.cpp
// FUNCTION: 0x00611740
void GUI::DragonAgeGUISystem::ShowOnlyFullScreen(int sceneId)
{
    while (!fullScreens.empty())
    {
        PopFullScreen();
    }
    ShowAndPushScene(sceneId);
}

// From
// src/GUI/0x00611780_GUI_DragonAgeGUISystem_HandleMessage_DisplayLastFullScreenGUIMessage.cpp
// FUNCTION: 0x00611780
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage(
    const ::DisplayLastFullScreenGUIMessage &message_)
{
    int message = (int)&message_;
    g_clientExoApp->SetGameMode(ScriptConst::GM_GUI, 0, 0);
    ShowOnlyFullScreen(lastRingFullScreen);
    return true;
}

// From
// src/GUI/0x006117B0_GUI_DragonAgeGUISystem_HandleMessage_CycleFullScreenGUILeftMessage.cpp
// FUNCTION: 0x006117B0
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage(
    const ::CycleFullScreenGUILeftMessage &message)
{
    if (fullScreens.size() == 1)
    {
        int idx = fullScreenRing.IndexOf(fullScreens[0]);
        if (idx != -1)
        {
            unsigned int r = (fullScreenRing.size() + (unsigned int)idx - 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(fullScreenRing[r]);
        }
    }
    return true;
}

// From
// src/GUI/0x00611890_GUI_DragonAgeGUISystem_HandleMessage_CycleFullScreenGUIRightMessage.cpp
// FUNCTION: 0x00611890
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage(
    const ::CycleFullScreenGUIRightMessage &message)
{
    if (fullScreens.size() == 1)
    {
        int idx = fullScreenRing.IndexOf(fullScreens[0]);
        if (idx != -1)
        {
            unsigned int r = ((unsigned int)idx + 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(fullScreenRing[r]);
        }
    }
    return true;
}

// From
// src/GUI/0x00613820_GUI_DragonAgeGUISystem_RegisterHandler_DisplayLastFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage>
    Handler_0x00613820;
template <> inline Handler_0x00613820::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const DisplayLastFullScreenGUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage;
}

extern unsigned DAT_00C331C8;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x00613820
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage()
{
    Handler_0x00613820 *h = new Handler_0x00613820;
    if ((DAT_00C331C8 & 1) == 0)
    {
        DAT_00C331C8 |= 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayLastFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DisplayLastFullScreenGUIMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GUI/0x006138D0_GUI_DragonAgeGUISystem_RegisterHandler_CycleFullScreenGUIRightMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, CycleFullScreenGUIRightMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage>
    Handler_0x006138D0;
template <> inline Handler_0x006138D0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const CycleFullScreenGUIRightMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage;
}

extern unsigned DAT_00c331e8;

// FUNCTION: 0x006138D0
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUIRightMessage()
{
    Handler_0x006138D0 *h = new Handler_0x006138D0;
    if ((DAT_00c331e8 & 1) == 0)
    {
        DAT_00c331e8 |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUIRightMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        (unsigned int *)StaticClassInfo(),
        reinterpret_cast<unsigned int *>(&CycleFullScreenGUIRightMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

// From
// src/GUI/0x00613980_GUI_DragonAgeGUISystem_RegisterHandler_CycleFullScreenGUILeftMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, CycleFullScreenGUILeftMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage>
    Handler_0x00613980;
template <> inline Handler_0x00613980::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const CycleFullScreenGUILeftMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage;
}

// FUNCTION: 0x00613980
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUILeftMessage()
{
    Handler_0x00613980 *h = new Handler_0x00613980;
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUILeftMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUILeftMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CycleFullScreenGUILeftMessage::s_classInfo,
                   (unsigned int)h);
}

namespace Messages
{
BindingTextRegistry *GetBindingTextRegistry();
void __cdecl RegisterMessageName(int typeId, const ECBase::ECString &name);
} // namespace Messages

static __forceinline Messages::ClassInfo *InlineInvokeCallbackGetType()
{
    if ((GUI::InvokeCallbackMessage::GetType::s_guard & 1) == 0)
    {
        GUI::InvokeCallbackMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GUI::InvokeCallbackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &GUI::InvokeCallbackMessage::s_classInfo;
}

// FUNCTION: 0x00613B40
GUI::DragonAgeGUISystem::DragonAgeGUISystem()
    : GUISystem(), attr138(-1), attr148(true), field158(0.0f), selectedChar(0xffffffff), attr194(false), attr1a4(0),
      attr1b4(ECBase::ECDynArray<HighlightInfo *>(0)), lastRingFullScreen(8), followerForGui(0xffffffff),
      mainInterfaceOn(true), popupPending(false), dialogBoxUp(false), str1fc(L"standard"), tooltipMovie(0),
      attr238(false), attr248(0), attr258(0), attr268(false)
{
    // Reconstruction workaround, not recovered source: never runs and emits no code. The original must have
    // had dead code here holding two string temporaries (likely a compiled-out assert/log-style macro; none is
    // known); without it VC8 shares the later registration names' stack slots (frame 0xA4 instead of 0xDC).
    // Same shape as src/Game/FreeFunctions.cpp:315; probes in scratch/0x00613B40/notes.md.
    if (false)
    {
        ECBase::ECString(L"unused");
        ECBase::ECString(L"unused");
    }
    MessageFactoryRegistry::Get()->RegisterText<GUI::InvokeCallbackMessage>(L"InvokeCallbackMessage");
    Messages::GetBindingTextRegistry()->RegisterBindingText<GUI::InvokeCallbackMessage>(L"InvokeCallbackMessage");
    MessageRegistry::Get()->AssignClassId(&InlineInvokeCallbackGetType()->id);
    Messages::RegisterMessageName(InlineInvokeCallbackGetType()->id, L"InvokeCallbackMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowInventoryGUIMessage>(L"ShowInventoryGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::HideInventoryGUIMessage>(L"HideInventoryGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowJournalGUIMessage>(L"ShowJournalGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::HideJournalGUIMessage>(L"HideJournalGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowConversationGUIMessage>(L"ShowConversationGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::HideConversationGUIMessage>(L"HideConversationGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowCharGenGUIMessage>(L"ShowCharGenGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::HideCharGenGUIMessage>(L"HideCharGenGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::ShowCraftingGUIMessage>(L"ShowCraftingGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::HideCraftingGUIMessage>(L"HideCraftingGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowContainerGUIMessage>(L"ShowContainerGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::HideContainerGUIMessage>(L"HideContainerGUIMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::UpdateFloatyLayerStageSizeMessage>(
        L"UpdateFloatyLayerStageSizeMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToQuestMessage>(L"GoToQuestMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToCodexMessage>(L"GoToCodexMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToJournalPRCTabMessage>(L"GoToJournalPRCTabMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToItemMessage>(L"GoToItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToLevelUpMessage>(L"GoToLevelUpMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToGuiWithFollowerMessage>(L"GoToGuiWithFollowerMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToStoreMessage>(L"GoToStoreMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToForumsMessage>(L"GoToForumsMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToOnlineProfileMessage>(L"GoToOnlineProfileMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::GoToForgotPasswordMessage>(L"GoToForgotPasswordMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowDialogBoxMessage>(L"ShowDialogBoxMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ShowItemSplitDialogMessage>(L"ShowItemSplitDialogMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::RotatePaperdollLeftMessage>(L"RotatePaperdollLeftMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::RotatePaperdollRightMessage>(L"RotatePaperdollRightMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::RotatePaperdollCameraMessage>(L"RotatePaperdollCameraMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::UpdatePortraitMessage>(L"UpdatePortraitMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::RepairItemMessage>(L"RepairItemMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::AttachRuneToItemMessage>(L"AttachRuneToItemMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::DetachRuneFromItemMessage>(L"DetachRuneFromItemMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::SetSoundSetMessage>(L"SetSoundSetMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::TestSoundSetMessage>(L"TestSoundSetMessage");
    MessageFactoryRegistry::Get()->RegisterText< ::PlaySoundSetEntryMessage>(L"PlaySoundSetEntryMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::StartDraggingMessage>(L"StartDraggingMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::StopDraggingMessage>(L"StopDraggingMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::DialogBoxClosedMessage>(L"DialogBoxClosedMessage");
    MessageFactoryRegistry::Get()->RegisterText<GUI::ForceInventoryRefreshMessage>(L"ForceInventoryRefreshMessage");

    AddNamedMember(L"SelectedBookPage", &attr138);
    AddNamedMember(L"MinimapOpen", &attr148);
    AddNamedMember(L"SelectedChar", &selectedChar);
    AddNamedMember(L"TooltipText", &attr16c);
    AddNamedMember(L"ShowRawFormattingTags", &attr238);
    AddNamedMember(L"Dragging", &attr194);
    AddNamedMember(L"DragData", &attr1a4);
    AddNamedMember(L"AbilityScene", &attr248);
    AddNamedMember(L"QuickbarXMax", &attr258);
    AddNamedMember(L"ShowBookBack", &attr268);
    AddNamedMember(L"GuiHighlights", &attr1b4);

    ECBase::ECDynArray<HighlightInfo *> *highlights = attr1b4.GetValueAddress();
    highlights->resize(0x20, 0);
    for (unsigned int i = 0; i < 0x20; ++i)
    {
        *highlights->GetOrDefault(i) = new HighlightInfo();
    }

    AddScene(0, new GUICharacterRecord());
    AddScene(1, new GUICharGen());
    AddScene(0x2e, new GUILevelUp());
    AddScene(3, new GUIScene(L"ContextMenu", L"contextmenu", 7, 0, 0));
    AddScene(4, new GUIConversation());
    AddScene(0x30, new GUIScene(L"Slideshow", L"Slideshow", 5, 0, 0));
    AddScene(5, new GUICutscene());
    AddScene(6, new GUIScene(L"Debug", L"Debug", 8, 0, 0));
    AddScene(7, new GUIMain());
    AddScene(8, new GUIInventory());
    AddScene(0x25, new GUIItemUpgrade());
    AddScene(9, new GUIJournal());
    AddScene(10, new GUISpellsTalents());
    AddScene(0xd, new GUISkills());
    AddScene(0xe, new GUILoading());
    AddScene(0xf, new GUIMap());
    AddScene(0x10, new GUIWorldMap());
    AddScene(0x11, new GUIOptions());
    AddScene(0x12, new GUIStartMenu());
    AddScene(0x13, new GUIDeath());
    AddScene(0x14, new GUIMainMenu());
    AddScene(0x15, new GUISaveLoad());
    AddScene(0x16, new GUIChanters());
    AddScene(0x17, new GUITactics());
    AddScene(0x18, new GUIGeneralScoreboard());
    AddScene(0x19, new GUIChampionshipScoreboard());
    AddScene(0x1a, new GUITournamentScoreboard());
    AddScene(0x1b, new GUIPartyPicker());
    AddScene(0x1c, new GUIArmyControl());
    AddScene(0x1d, new GUIDebugOptions());
    AddScene(0x1e, new GUIPopupLayer());
    AddScene(0x1f, new GUIScene(L"FadeMap", L"FadeMap", 3, 0, 0));
    AddScene(0x20, new GUIStore());
    AddScene(0x21, new GUILightLoading());
    AddScene(0x22, new GUIFadeToBlackLoading());
    AddScene(0x23, new GUICustomLoading());
    AddScene(0x24, new GUIScene(L"Saving", L"SaveScreen", 8, 6, 0x20));
    AddScene(0x26, new GUICrafting());
    AddScene(0x27, new GUILogin());
    AddScene(0x28, new GUIScene(L"NavBar", L"NavBar", 4, 0, 0));
    AddScene(0x29, new GUIScene(L"Quickbar", L"Quickbar", 4, 0, 0));
    AddScene(0x2a, new GUIScene(L"Minimap", L"Minimap", 1, 0, 0));
    AddScene(0x2b, new GUIScene(L"Portraits", L"Portraits", 1, 0, 0));
    AddScene(0x2c, new GUIScene(L"Notifications", L"Notifications", 7, 0, 0));
    AddScene(0x2d, new GUITooltips());
    AddScene(0x2f, new GUIFloatyLayer());
    AddScene(0x31, new GUIScene(L"LoginConnecting", L"LoginConnecting", 7, 0, 0x20));
    AddScene(0x32, new GUIPurchaseConfirm());
    AddScene(0x33, new GUIScene(L"LoginNewAccount", L"LoginNewAccount", 6, 0, 0x20));
    AddScene(0x34, new GUIContentManager());
    AddScene(0x35, new GUIScene(L"LoginViewTOS", L"LoginViewTOS", 7, 0, 0x20));
    AddScene(0x36, new GUIScreenshots());
    AddScene(0x37, new GUIAchievementUnlocked(L"Title", L"Text", L"Icon", 5.0f));
    AddScene(0x38, new GUICommunityFeatures());
    AddScene(0x39, new GUIScene(L"ContentInstalling", L"ContentInstalling", 7, 0, 0x20));
    AddScene(0x3a, new GUIItemExamine());
    AddScene(0x3b, new GUIBookback());
    AddScene(0x3c, new GUIScene(L"BookFront", L"BookFront", 4, 0, 0));
    AddScene(0x3d, new GUIScene(L"PurchasingContent", L"PurchasingContent", 7, 0, 0x20));
    AddScene(0x3e, new GUICredits());
    AddScene(0x3f, new GUIScene(L"NewGame", L"NewGame", 6, 0, 0x20));

    fullScreenRing.push_back(0);
    fullScreenRing.push_back(8);
    fullScreenRing.push_back(9);
    fullScreenRing.push_back(0xf);
    fullScreenRing.push_back(0x11);
    fullScreenRing.push_back(0x14);

    attr1a4.Set(new DragData());
}

// From src/GUI/0x00616780_GUI_DragonAgeGUISystem_RegisterMessageHandlers.cpp
// FUNCTION: 0x00616780
void GUI::DragonAgeGUISystem::RegisterMessageHandlers()
{
    DragonAgeGUISystem *self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_InvokeCallbackMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideGUIScreenMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_PopGUIScreenMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_PushGUIScreenMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_SetFullScreenGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ToggleMainInterfaceMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideFullScreenGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullScreenGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_DisplayLastFullScreenGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_CycleFullScreenGUIRightMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_CycleFullScreenGUILeftMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_DisplayContextMenuMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideContextMenuMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowInventoryGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideInventoryGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowJournalGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideJournalGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowCharGenGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideCharGenGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowCraftingGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideCraftingGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowContainerGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_HideContainerGUIMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_UpdateFloatyLayerStageSizeMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToQuestMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToCodexMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToJournalPRCTabMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToItemMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToLevelUpMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToGuiWithFollowerMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToStoreMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToForumsMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToOnlineProfileMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_GoToForgotPasswordMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowDialogBoxMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ShowItemSplitDialogMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_SetSoundSetMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_TestSoundSetMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_StartDraggingMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_StopDraggingMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_DialogBoxClosedMessage();
    self = (DragonAgeGUISystem *)MessageRegistry::Get();
    self->RegisterHandler_ForceInventoryRefreshMessage();
}

// From src/GUI/0x00616990_GUI_DragonAgeGUISystem_RegisterClass.cpp
// FUNCTION: 0x00616990
int GUI::DragonAgeGUISystem::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GUISystem::RegisterClass();
        DragonAgeGUISystem::RegisterMessageHandlers();
    }
}

#include "PopupData.h"

static __forceinline void SendSceneTutorial(int eventType)
{
    if (g_clientExoApp->GetModule() && g_clientExoApp->GetModule()->field_0x498)
    {
        CCModule *module = g_clientExoApp->GetModule();
        module->field_0x498->SendEvent(eventType, 0);
    }
}

static __forceinline bool ShowRequestedScene(GUI::DragonAgeGUISystem *gui, int sceneId)
{

    if (sceneId != -1)
    {
        if (sceneId == ScriptConst::GUI_LOGIN && EclipseGame::Get()->GetOnlineFeatures()->serverClosed == 1)
        {
            PopupData popup;
            popup.first.SetStringId(0x71df0);
            popup.pad138 = 0;
            popup.locs28[0].SetStringId(0x4f76b);
            popup.slots[0].Assign(L"GUI.DialogBoxClosed");
            gui->ShowPopup(&popup);
            return true;
        }

        GUI::GUIScene *scene = gui->Scene(sceneId);
        if (scene)
        {
            if (!scene->shown)
            {
                scene->OnShow();
                if (g_clientExoApp && g_clientExoApp->GetModule())
                {
                    CCModule *module = g_clientExoApp->GetModule();
                    ObjectId moduleId = module->CGameObject_data.Get();
                    CScriptEvent *event = new CScriptEvent;
                    event->type = ScriptConst::EVENT_TYPE_GUI_OPENED;
                    event->creator = moduleId;
                    if (sceneId == ScriptConst::GUI_INVENTORY && static_cast<GUI::GUIInventory *>(scene)->attr22C.Get())
                        event->SetInteger(0, ScriptConst::GUI_CONTAINER_INVENTORY);
                    else
                        event->SetInteger(0, sceneId);

                    AIMaster *ai = g_clientExoApp->aiMaster;
                    if (ai)
                        ai->DeliverNow(moduleId, moduleId, 10, event);
                }

                if (sceneId == ScriptConst::GUI_INVENTORY)
                {
                    if (!static_cast<GUI::GUIInventory *>(scene)->attr22C.Get())
                        SendSceneTutorial(ScriptConst::EVENT_TYPE_TRAINING_GUI_INVENTORY_OPENED);
                }
                else if (sceneId == ScriptConst::GUI_LEVEL_UP)
                {
                    SendSceneTutorial(ScriptConst::EVENT_TYPE_TRAINING_GUI_LEVLUP_OPENED);
                }
                else if (sceneId == ScriptConst::GUI_TACTICS)
                {
                    SendSceneTutorial(ScriptConst::EVENT_TYPE_TRAINING_GUI_TACTICS_OPENED);
                }
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0060AEB0
bool GUI::DragonAgeGUISystem::ShowScene(int sceneId)
{
    return ShowRequestedScene(this, sceneId);
}
