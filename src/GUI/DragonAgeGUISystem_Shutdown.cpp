// The original translation unit of the object 0x006065B0..0x00606EC0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
#include "PopupData.h"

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
bool Send(Message *message, MessageReceiver *receiver);

}

bool __fastcall OpenWebPage(OnlineFeatures *self, ECBase::ECString url); // 0x004796B0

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

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    FullScreenHandler;

template <> inline FullScreenHandler::MemberFunctionMessageHandler()
{
}

__forceinline FullScreenHandler *ConstructHandler(
    FullScreenHandler *h, bool (GUI::DragonAgeGUISystem::*callback)(const SetFullScreenGUIMessage &))
{
    h->FullScreenHandler::MemberFunctionMessageHandler();
    h->SetHandlerFn(callback);
    return h;
}

template __declspec(noinline) bool std::vector<int>::empty() const;

template __declspec(noinline) bool std::vector<GuiMovie *>::empty() const;

// From src/GUI/0x006065B0_GUI_DragonAgeGUISystem_Shutdown.cpp

// FUNCTION: 0x006065B0
bool GUI::DragonAgeGUISystem::Shutdown()
{
    return GUISystem::Shutdown();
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::ToggleMainInterfaceMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::DisplayContextMenuMessage &message)
{
    ShowScene(ScriptConst::GUI_CONTEXT_MENU);
    return true;
}

// From
// src/GUI/0x00606760_GUI_DragonAgeGUISystem_HandleMessage_HideContextMenuMessage.cpp
// FUNCTION: 0x00606760
bool GUI::DragonAgeGUISystem::HandleMessage(const ::HideContextMenuMessage &message)
{
    CloseScene(ScriptConst::GUI_CONTEXT_MENU);
    return true;
}

// From
// src/GUI/0x00606770_GUI_DragonAgeGUISystem_HandleMessage_HideInventoryGUIMessage.cpp
// FUNCTION: 0x00606770
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::HideInventoryGUIMessage &message)
{
    CloseScene(ScriptConst::GUI_INVENTORY);
    return true;
}

// From
// src/GUI/0x00606780_GUI_DragonAgeGUISystem_HandleMessage_ShowJournalGUIMessage.cpp
// FUNCTION: 0x00606780
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ShowJournalGUIMessage &message)
{
    ShowScene(ScriptConst::GUI_JOURNAL);
    return true;
}

// From
// src/GUI/0x00606790_GUI_DragonAgeGUISystem_HandleMessage_HideJournalGUIMessage.cpp
// FUNCTION: 0x00606790
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::HideJournalGUIMessage &message)
{
    CloseScene(ScriptConst::GUI_JOURNAL);
    return true;
}

// From
// src/GUI/0x006067A0_GUI_DragonAgeGUISystem_HandleMessage_ShowCharGenGUIMessage.cpp
// FUNCTION: 0x006067A0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ShowCharGenGUIMessage &message)
{
    ShowScene(ScriptConst::GUI_CHAR_GEN);
    return true;
}

// From
// src/GUI/0x006067B0_GUI_DragonAgeGUISystem_HandleMessage_HideCharGenGUIMessage.cpp
// FUNCTION: 0x006067B0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::HideCharGenGUIMessage &message)
{
    CloseScene(ScriptConst::GUI_CHAR_GEN);
    return true;
}

// From
// src/GUI/0x006067C0_GUI_DragonAgeGUISystem_HandleMessage_HideContainerGUIMessage.cpp
// FUNCTION: 0x006067C0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::HideContainerGUIMessage &message_)
{
    void *message = (void *)&message_;
    GUI::HideInventoryGUIMessage msg;
    return HandleMessage(msg);
}

// From
// src/GUI/0x00606840_GUI_DragonAgeGUISystem_HandleMessage_UpdateFloatyLayerStageSizeMessage.cpp
// FUNCTION: 0x00606840
bool GUI::DragonAgeGUISystem::HandleMessage(const UpdateFloatyLayerStageSizeMessage &message)
{
    FloatyLayer *layer = FloatyLayer::Get();
    if (layer != 0)
    {
        int h = message.height;
        int w = message.width;
        layer->stageWidth = w;
        layer->stageHeight = h;
    }
    return true;
}

// From
// src/GUI/0x00606860_GUI_DragonAgeGUISystem_HandleMessage_GoToQuestMessage.cpp
// FUNCTION: 0x00606860
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToQuestMessage &message)
{
    GUIJournal *journal = static_cast<GUIJournal *>(Scene(ScriptConst::GUI_JOURNAL));
    if (journal != 0)
    {
        journal->GoToQuest(message.text, message.flag);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), static_cast<Messages::MessageReceiver *>(this));
    return true;
}

// From
// src/GUI/0x00606910_GUI_DragonAgeGUISystem_HandleMessage_GoToCodexMessage.cpp
// FUNCTION: 0x00606910
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToCodexMessage &message)
{
    GUIJournal *journal = static_cast<GUIJournal *>(Scene(ScriptConst::GUI_JOURNAL));
    if (journal != 0)
    {
        journal->GoToCodex(message.text);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), static_cast<Messages::MessageReceiver *>(this));
    return true;
}

// From
// src/GUI/0x006069C0_GUI_DragonAgeGUISystem_HandleMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x006069C0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToJournalPRCTabMessage &message)
{
    GUIJournal *journal = static_cast<GUIJournal *>(Scene(ScriptConst::GUI_JOURNAL));
    if (journal != 0)
    {
        journal->GoToJournalPRCTab(message.name);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), static_cast<Messages::MessageReceiver *>(this));
    return true;
}

// From
// src/GUI/0x00606A70_GUI_DragonAgeGUISystem_HandleMessage_GoToItemMessage.cpp
// FUNCTION: 0x00606A70
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToItemMessage &message)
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
        Messages::Send(&SetFullScreenGUIMessage(name), static_cast<Messages::MessageReceiver *>(this));
    }
    return true;
}

// From
// src/GUI/0x00606B00_GUI_DragonAgeGUISystem_HandleMessage_GoToForgotPasswordMessage.cpp
// FUNCTION: 0x00606B00
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToForgotPasswordMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ForceInventoryRefreshMessage &message_)
{
    void *message = (void *)&message_;
    void *p = Scene(ScriptConst::GUI_INVENTORY);
    if (p != 0)
    {
        Messages::Send(static_cast<Messages::Message *>(message), static_cast<Messages::MessageReceiver *>(p));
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
