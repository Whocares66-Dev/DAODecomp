// The original translation unit of the object 0x006058C0..0x006169F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Messages/DataStream.h"
#include "GUI/GoToQuestMessage.h"
#include "ECBase/ECString.h"
#include "GUI/GoToCodexMessage.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#include "VC8StringOperations.h"

Messages::ClassInfo GUI::GoToQuestMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToQuestMessage::GetType::s_guard;

#include "RotatePaperdollLeftMessage.h"
#include "RotatePaperdollRightMessage.h"
#include "RotatePaperdollCameraMessage.h"
#include "UpdatePortraitMessage.h"
#include "RepairItemMessage.h"
#include "AttachRuneToItemMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "SetSoundSetMessage.h"

Messages::ClassInfo RotatePaperdollLeftMessage::s_classInfo = {-1, 0};

unsigned int RotatePaperdollLeftMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];

} // namespace Messages
Messages::ClassInfo RotatePaperdollRightMessage::s_classInfo = {-1, 0};

unsigned int RotatePaperdollRightMessage::GetType::s_guard;

Messages::ClassInfo RotatePaperdollCameraMessage::s_classInfo = {-1, 0};

int RotatePaperdollCameraMessage::GetType::s_guard;

#include "GUI/StartDraggingMessage.h"
#include "GUI/StopDraggingMessage.h"
#include "GUI/DialogBoxClosedMessage.h"

Messages::ClassInfo UpdatePortraitMessage::s_classInfo = {-1, 0};

unsigned int UpdatePortraitMessage::GetType::s_guard;

#include "SetFullScreenGUIMessage.h"
#include "ToggleFullScreenGUIMessage.h"
#include "PopGUIScreenMessage.h"
#include "CycleFullScreenGUILeftMessage.h"
#include "HideFullScreenGUIMessage.h"

Messages::ClassInfo HideFullScreenGUIMessage::s_classInfo = {-1, 0};

unsigned int HideFullScreenGUIMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

#include "ShowCraftingGUIMessage.h"
#include "HideCraftingGUIMessage.h"

Messages::ClassInfo ShowCraftingGUIMessage::s_classInfo = {-1, 0};

unsigned int ShowCraftingGUIMessage::GetType::s_guard;

Messages::ClassInfo HideCraftingGUIMessage::s_classInfo = {-1, 0};

unsigned int HideCraftingGUIMessage::GetType::s_guard;

Messages::ClassInfo RepairItemMessage::s_classInfo = {-1, 0};

unsigned int RepairItemMessage::GetType::s_guard;

Messages::ClassInfo AttachRuneToItemMessage::s_classInfo = {-1, 0};

unsigned int AttachRuneToItemMessage::GetType::s_guard;

Messages::ClassInfo DetachRuneFromItemMessage::s_classInfo = {-1, 0};

unsigned int DetachRuneFromItemMessage::GetType::s_guard;

Messages::ClassInfo SetSoundSetMessage::s_classInfo = {-1, 0};

unsigned int SetSoundSetMessage::GetType::s_guard;

#include "PlaySoundSetEntryMessage.h"

Messages::ClassInfo PlaySoundSetEntryMessage::s_classInfo = {-1, 0};

unsigned int PlaySoundSetEntryMessage::GetType::s_guard;

#include "GUI/DragonAgeGUISystem.h"
#include "MapWithDescriptor.h"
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
#include "CycleFullScreenGUIRightMessage.h"
#include "DisplayContextMenuMessage.h"
#include "DisplayLastFullScreenGUIMessage.h"
#include "HideContextMenuMessage.h"
#include "HideGUIScreenMessage.h"
#include "PushGUIScreenMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "ToggleMainInterfaceMessage.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "GUI/GoToForgotPasswordMessage.h"
#include "GUI/GoToForumsMessage.h"
#include "GUI/GoToItemMessage.h"
#include "GUI/GoToLevelUpMessage.h"
#include "GUI/GoToOnlineProfileMessage.h"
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
bool Send(Message *message, MessageReceiver *receiver);

} // namespace Messages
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

Messages::ClassInfo Messages::Message::s_classInfo = {-1, 0};

Messages::ClassInfo Messages::GameMessage::s_classInfo = {-1, 0};

Messages::ClassInfo SetFullScreenGUIMessage::s_classInfo = {-1, 0};

unsigned int Messages::GameMessage::GetType::s_guard;

unsigned int SetFullScreenGUIMessage::GetType::s_guard;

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

#include "GameModeExplore.h"
#include <intrin.h>

template __declspec(noinline) void std::vector<float>::resize(unsigned int);

// Defined as a pick-any COMDAT in src/Data/Attribute.cpp (folded at 0x00403C70).
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();

// Defined in src/Game/CCCreatureTextHelpers.cpp (0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetText();

namespace GUI
{
// This aggregate keeps the output pointer on the stack under VC8 fastcall.
struct MapOutput
{
    float *value;
};

// Both calls at 0x00610D50 pass the GUI system in ECX and three stack arguments.
__declspec(noinline) float *__fastcall WorldToMapPosition(DragonAgeGUISystem *system, MapOutput output, float x,
                                                          float y);

} // namespace GUI
class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
};

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

} // namespace
#include "WStringMap.h"
#include "gfx/GFxPlayer.h"
#include "Messages/GFxValueDataStream.h"
#include <istream>
#include "IdMap.h"
#include "Messages/InputStringDataStream.h"
#include "Messages/Message.h"
#include "StringMap.h"
#include "Messages/PostedMessage.h"
#include "SmartData/IAttribute.h"
#include <deque>

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);

template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// From src/GUI/0x006065B0_GUI_DragonAgeGUISystem_Shutdown.cpp

Messages::ClassInfo GUI::ForceInventoryRefreshMessage::s_classInfo = {-1, 0};

unsigned int GUI::ForceInventoryRefreshMessage::GetType::s_guard;

#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "CCObject.h"
#include "EC/ChunkManager.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"

class CCParty;

Messages::ClassInfo GUI::HideInventoryGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideInventoryGUIMessage::GetType::s_guard;

void *operator new(unsigned int size);

Messages::ClassInfo GUI::TestSoundSetMessage::s_classInfo = {-1, 0};

unsigned int GUI::TestSoundSetMessage::GetType::s_guard;

Messages::ClassInfo GUI::StartDraggingMessage::s_classInfo = {-1, 0};

Messages::ClassInfo GUI::ShowInventoryGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowInventoryGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::ShowJournalGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowJournalGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::HideJournalGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideJournalGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::ShowConversationGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowConversationGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::HideConversationGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideConversationGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::ShowCharGenGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowCharGenGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::HideCharGenGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideCharGenGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::ShowContainerGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowContainerGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::HideContainerGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideContainerGUIMessage::GetType::s_guard;

Messages::ClassInfo GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo = {-1, 0};

unsigned int GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToCodexMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToCodexMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToJournalPRCTabMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToJournalPRCTabMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToItemMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToItemMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToLevelUpMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToLevelUpMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToGuiWithFollowerMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToGuiWithFollowerMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToStoreMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToStoreMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToForumsMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToForumsMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToOnlineProfileMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToOnlineProfileMessage::GetType::s_guard;

Messages::ClassInfo GUI::GoToForgotPasswordMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToForgotPasswordMessage::GetType::s_guard;

Messages::ClassInfo GUI::ShowDialogBoxMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowDialogBoxMessage::GetType::s_guard;

Messages::ClassInfo GUI::ShowItemSplitDialogMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowItemSplitDialogMessage::GetType::s_guard;

Messages::ClassInfo GUI::StopDraggingMessage::s_classInfo = {-1, 0};

unsigned int GUI::StopDraggingMessage::GetType::s_guard;

// From src/GUI/0x006058C0_GUI_GoToQuestMessage_GoToQuestMessage.cpp
// FUNCTION: 0x006058C0
GUI::GoToQuestMessage::GoToQuestMessage()
{
    flag = 0;
}

// From src/GUI/0x00605920_GUI_GoToQuestMessage_GoToQuestMessage.cpp
// FUNCTION: 0x00605920
GUI::GoToQuestMessage::GoToQuestMessage(const GoToQuestMessage &other)
    : Messages::Message(other), text(other.text), flag(other.flag)
{
}

// From src/GUI/0x00605990_GUI_GoToCodexMessage_GoToCodexMessage.cpp
// FUNCTION: 0x00605990
GUI::GoToCodexMessage::GoToCodexMessage() : Messages::Message()
{
}

// From src/GUI/0x006059F0_GUI_GoToCodexMessage_GoToCodexMessage.cpp
// FUNCTION: 0x006059F0
GUI::GoToCodexMessage::GoToCodexMessage(const GoToCodexMessage &other) : Messages::Message(other), text(other.text)
{
}

// From
// src/GUI/0x00605A60_GUI_GoToJournalPRCTabMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x00605A60
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage()
{
}

// From
// src/GUI/0x00605AC0_GUI_GoToJournalPRCTabMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x00605AC0
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage &other)
    : Messages::Message(other), name(other.name)
{
}

// FUNCTION: 0x00605B30
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage()
{
    followerId = 0;
}

// FUNCTION: 0x00605B90
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage &other)
    : Messages::Message(other), name(other.name)
{
    followerId = other.followerId;
}

// From src/Messaging/0x00605C40_RotatePaperdollLeftMessage_GetType.cpp
// FUNCTION: 0x00605C40
void *RotatePaperdollLeftMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605C70_RotatePaperdollLeftMessage_InitType.cpp
// FUNCTION: 0x00605C70
void RotatePaperdollLeftMessage::InitType()
{
    if ((RotatePaperdollLeftMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollLeftMessage::GetType::s_guard = RotatePaperdollLeftMessage::GetType::s_guard | 1;
        RotatePaperdollLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00605C90_RotatePaperdollRightMessage_GetType.cpp
// FUNCTION: 0x00605C90
void *RotatePaperdollRightMessage::GetType()
{
    if ((RotatePaperdollRightMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollRightMessage::GetType::s_guard = RotatePaperdollRightMessage::GetType::s_guard | 1;
        RotatePaperdollRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RotatePaperdollRightMessage::s_classInfo;
}

// From src/Messaging/0x00605CC0_RotatePaperdollRightMessage_InitType.cpp
// FUNCTION: 0x00605CC0
void RotatePaperdollRightMessage::InitType()
{
    if ((RotatePaperdollRightMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollRightMessage::GetType::s_guard = RotatePaperdollRightMessage::GetType::s_guard | 1;
        RotatePaperdollRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00605CE0_RotatePaperdollCameraMessage_GetType.cpp
// FUNCTION: 0x00605CE0
void *RotatePaperdollCameraMessage::GetType()
{
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollCameraMessage::GetType::s_guard = RotatePaperdollCameraMessage::GetType::s_guard | 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &RotatePaperdollCameraMessage::s_classInfo;
}

// From src/Messaging/0x00605D10_RotatePaperdollCameraMessage_InitType.cpp
// FUNCTION: 0x00605D10
void RotatePaperdollCameraMessage::InitType()
{
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollCameraMessage::GetType::s_guard = RotatePaperdollCameraMessage::GetType::s_guard | 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this body with 0x00605D30
void RotatePaperdollCameraMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadFloat(&yawDelta);
    input->ReadFloat(&pitchDelta);
}

// FUNCTION: 0x00605D30
void GUI::StartDraggingMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadFloat(&x);
    input->ReadFloat(&y);
}

// From src/Messaging/0x00605D60_UpdatePortraitMessage_GetType.cpp
// FUNCTION: 0x00605D60
void *UpdatePortraitMessage::GetType()
{
    if ((UpdatePortraitMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePortraitMessage::GetType::s_guard = UpdatePortraitMessage::GetType::s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &UpdatePortraitMessage::s_classInfo;
}

// From src/Messaging/0x00605D90_UpdatePortraitMessage_InitType.cpp
// FUNCTION: 0x00605D90
void UpdatePortraitMessage::InitType()
{
    if ((UpdatePortraitMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePortraitMessage::GetType::s_guard = UpdatePortraitMessage::GetType::s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x00605DB0_SetFullScreenGUIMessage_SetFullScreenGUIMessage_FromName.cpp
// FUNCTION: 0x00605DB0
SetFullScreenGUIMessage::SetFullScreenGUIMessage(const ECBase::ECString &n) : Messages::GameMessage(), name(n)
{
}

// From src/Messaging/0x00605E10_SetFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605E10
void *SetFullScreenGUIMessage::GetType()
{
    if ((SetFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        SetFullScreenGUIMessage::GetType::s_guard = SetFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605E50_SetFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00605E50
void SetFullScreenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From
// src/Messaging/0x00605EB0_SetFullScreenGUIMessage_SetFullScreenGUIMessage_constSetFullScreenGUIMessage.cpp
// FUNCTION: 0x00605EB0
SetFullScreenGUIMessage::SetFullScreenGUIMessage(const SetFullScreenGUIMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x00605F20_ToggleFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605F20
void *ToggleFullScreenGUIMessage::GetType()
{
    if ((ToggleFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullScreenGUIMessage::GetType::s_guard = ToggleFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605F60_HideFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605F60
void *HideFullScreenGUIMessage::GetType()
{
    if ((HideFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideFullScreenGUIMessage::GetType::s_guard = HideFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605FA0_HideFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00605FA0
void HideFullScreenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00606000_PopGUIScreenMessage_GetType.cpp
// FUNCTION: 0x00606000
void *PopGUIScreenMessage::GetType()
{
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PopGUIScreenMessage::GetType::s_guard = PopGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606040_ShowCraftingGUIMessage_GetType.cpp
// FUNCTION: 0x00606040
void *ShowCraftingGUIMessage::GetType()
{
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        ShowCraftingGUIMessage::GetType::s_guard = ShowCraftingGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606080_ShowCraftingGUIMessage_InitType.cpp
// FUNCTION: 0x00606080
void ShowCraftingGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006060E0_HideCraftingGUIMessage_GetType.cpp
// FUNCTION: 0x006060E0
void *HideCraftingGUIMessage::GetType()
{
    if ((HideCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideCraftingGUIMessage::GetType::s_guard = HideCraftingGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606120_HideCraftingGUIMessage_InitType.cpp
// FUNCTION: 0x00606120
void HideCraftingGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00606180_CycleFullScreenGUILeftMessage_GetType.cpp
// FUNCTION: 0x00606180
void *CycleFullScreenGUILeftMessage::GetType()
{
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUILeftMessage::GetType::s_guard = CycleFullScreenGUILeftMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006061C0_RepairItemMessage_GetType.cpp
// FUNCTION: 0x006061C0
void *RepairItemMessage::GetType()
{
    if ((RepairItemMessage::GetType::s_guard & 1) == 0)
    {
        RepairItemMessage::GetType::s_guard = RepairItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606200_RepairItemMessage_InitType.cpp
// FUNCTION: 0x00606200
void RepairItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00606260_AttachRuneToItemMessage_GetType.cpp
// FUNCTION: 0x00606260
void *AttachRuneToItemMessage::GetType()
{
    if ((AttachRuneToItemMessage::GetType::s_guard & 1) == 0)
    {
        AttachRuneToItemMessage::GetType::s_guard = AttachRuneToItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006062A0_AttachRuneToItemMessage_InitType.cpp
// FUNCTION: 0x006062A0
void AttachRuneToItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00606300_DetachRuneFromItemMessage_GetType.cpp
// FUNCTION: 0x00606300
void *DetachRuneFromItemMessage::GetType()
{
    if ((DetachRuneFromItemMessage::GetType::s_guard & 1) == 0)
    {
        DetachRuneFromItemMessage::GetType::s_guard = DetachRuneFromItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606340_DetachRuneFromItemMessage_InitType.cpp
// FUNCTION: 0x00606340
void DetachRuneFromItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x006063A0_SetSoundSetMessage_SetSoundSetMessage.cpp
// FUNCTION: 0x006063A0
SetSoundSetMessage::SetSoundSetMessage()
{
}

// From src/Messaging/0x00606400_SetSoundSetMessage_GetType.cpp
// FUNCTION: 0x00606400
void *SetSoundSetMessage::GetType()
{
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        SetSoundSetMessage::GetType::s_guard = SetSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606440_SetSoundSetMessage_InitType.cpp
// FUNCTION: 0x00606440
void SetSoundSetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x006064A0_SetSoundSetMessage_SetSoundSetMessage_constSetSoundSetMessage.cpp
// FUNCTION: 0x006064A0
SetSoundSetMessage::SetSoundSetMessage(const SetSoundSetMessage &other) : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x00606510_PlaySoundSetEntryMessage_GetType.cpp
// FUNCTION: 0x00606510
void *PlaySoundSetEntryMessage::GetType()
{
    if ((PlaySoundSetEntryMessage::GetType::s_guard & 1) == 0)
    {
        PlaySoundSetEntryMessage::GetType::s_guard = PlaySoundSetEntryMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606550_PlaySoundSetEntryMessage_InitType.cpp
// FUNCTION: 0x00606550
void PlaySoundSetEntryMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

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
    Messages::Send(&SetFullScreenGUIMessage(L"Inventory"), static_cast<Messages::MessageReceiver *>(this));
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

// From src/GUI/0x00606EC0_GUI_ForceInventoryRefreshMessage_GetType.cpp
// FUNCTION: 0x00606EC0
inline void *GUI::ForceInventoryRefreshMessage::GetType()
{
    if ((GUI::ForceInventoryRefreshMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ForceInventoryRefreshMessage::GetType::s_guard = GUI::ForceInventoryRefreshMessage::GetType::s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ForceInventoryRefreshMessage::s_classInfo;
}

void *ForceEmitForceInventoryRefreshGetType(GUI::ForceInventoryRefreshMessage *m)
{
    return m->ForceInventoryRefreshMessage::GetType();
}

// From src/GUI/0x00606EF0_GUI_ForceInventoryRefreshMessage_InitType.cpp
// FUNCTION: 0x00606EF0
void GUI::ForceInventoryRefreshMessage::InitType()
{
    if ((GUI::ForceInventoryRefreshMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ForceInventoryRefreshMessage::GetType::s_guard = GUI::ForceInventoryRefreshMessage::GetType::s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUI::ForceInventoryRefreshMessage::Read(void *)
{
}

// From src/Game/0x00606F10_ControlledCreatureId.cpp
// FUNCTION: 0x00606F10
int __fastcall ControlledCreatureId(CCParty *)
{
    if (g_clientExoApp == 0)
        return -1;
    return g_clientExoApp->GetControlledCreatureId();
}

// From src/GUI/0x00606FA0_GUI_ShowInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00606FA0
void *GUI::ShowInventoryGUIMessage::Create()
{
    GUI::ShowInventoryGUIMessage *p = new GUI::ShowInventoryGUIMessage();
    return p;
}

// From src/GUI/0x00607020_GUI_HideInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00607020
Messages::Message *GUI::HideInventoryGUIMessage::Create()
{
    return new HideInventoryGUIMessage();
}

// From src/GUI/0x00607080_GUI_ShowJournalGUIMessage_Create.cpp
// FUNCTION: 0x00607080
Messages::Message *GUI::ShowJournalGUIMessage::Create()
{
    return new GUI::ShowJournalGUIMessage();
}

// From src/GUI/0x006070E0_GUI_HideJournalGUIMessage_Create.cpp
// FUNCTION: 0x006070E0
Messages::Message *GUI::HideJournalGUIMessage::Create()
{
    return new HideJournalGUIMessage();
}

// From src/GUI/0x00607140_GUI_ShowConversationGUIMessage_Create.cpp
// FUNCTION: 0x00607140
Messages::Message *GUI::ShowConversationGUIMessage::Create()
{
    return new ShowConversationGUIMessage();
}

// From src/GUI/0x006071A0_GUI_HideConversationGUIMessage_Create.cpp
// FUNCTION: 0x006071A0
Messages::Message *GUI::HideConversationGUIMessage::Create()
{
    return new HideConversationGUIMessage();
}

// From src/GUI/0x00607200_GUI_ShowCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607200
Messages::Message *GUI::ShowCharGenGUIMessage::Create()
{
    return new ShowCharGenGUIMessage();
}

// From src/GUI/0x00607280_GUI_HideCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607280
GUI::HideCharGenGUIMessage *GUI::HideCharGenGUIMessage::Create()
{
    return new HideCharGenGUIMessage();
}

// From src/Messaging/0x006072E0_ShowCraftingGUIMessage_Create.cpp
// FUNCTION: 0x006072E0
void *ShowCraftingGUIMessage::Create()
{
    ShowCraftingGUIMessage *p = new ShowCraftingGUIMessage();
    return p;
}

// From src/Messaging/0x00607360_HideCraftingGUIMessage_Create.cpp
// FUNCTION: 0x00607360
void *HideCraftingGUIMessage::Create()
{
    return new HideCraftingGUIMessage();
}

// From src/GUI/0x006073C0_GUI_ShowContainerGUIMessage_Create.cpp
// FUNCTION: 0x006073C0
Messages::Message *GUI::ShowContainerGUIMessage::Create()
{
    return new ShowContainerGUIMessage();
}

// From src/GUI/0x00607440_GUI_HideContainerGUIMessage_Create.cpp
// FUNCTION: 0x00607440
Messages::Message *GUI::HideContainerGUIMessage::Create()
{
    return new HideContainerGUIMessage();
}

// From src/GUI/0x006074A0_GUI_UpdateFloatyLayerStageSizeMessage_Create.cpp
// FUNCTION: 0x006074A0
GUI::UpdateFloatyLayerStageSizeMessage *GUI::UpdateFloatyLayerStageSizeMessage::Create()
{
    return new UpdateFloatyLayerStageSizeMessage();
}

// From src/GUI/0x00607520_GUI_GoToQuestMessage_CreateDefault.cpp
// FUNCTION: 0x00607520
void *GUI::GoToQuestMessage::Create()
{
    return new GoToQuestMessage();
}

// From src/GUI/0x00607590_GUI_GoToCodexMessage_CreateDefault.cpp
// FUNCTION: 0x00607590
void *GUI::GoToCodexMessage::Create()
{
    return new GoToCodexMessage();
}

// From src/GUI/0x00607600_GUI_GoToJournalPRCTabMessage_CreateDefault.cpp
// FUNCTION: 0x00607600
void *GUI::GoToJournalPRCTabMessage::Create()
{
    return new GoToJournalPRCTabMessage();
}

// From src/GUI/0x00607670_GUI_GoToItemMessage_CreateDefault.cpp
// FUNCTION: 0x00607670
void *GUI::GoToItemMessage::Create()
{
    return new GoToItemMessage();
}

// From src/GUI/0x006076F0_GUI_GoToLevelUpMessage_CreateDefault.cpp
// FUNCTION: 0x006076F0
void *GUI::GoToLevelUpMessage::Create()
{
    return new GoToLevelUpMessage();
}

// FUNCTION: 0x00607770
void *GUI::GoToGuiWithFollowerMessage::Create()
{
    return new GoToGuiWithFollowerMessage();
}

// From src/GUI/0x006077E0_GUI_GoToStoreMessage_CreateDefault.cpp
// FUNCTION: 0x006077E0
void *GUI::GoToStoreMessage::Create()
{
    return new GoToStoreMessage();
}

// From src/GUI/0x00607840_GUI_GoToForumsMessage_CreateDefault.cpp
// FUNCTION: 0x00607840
void *GUI::GoToForumsMessage::Create()
{
    return new GoToForumsMessage();
}

// From src/GUI/0x006078A0_GUI_GoToOnlineProfileMessage_CreateDefault.cpp
// FUNCTION: 0x006078A0
GUI::GoToOnlineProfileMessage *GUI::GoToOnlineProfileMessage::Create()
{
    return new GoToOnlineProfileMessage();
}

// From src/GUI/0x00607900_GUI_GoToForgotPasswordMessage_CreateDefault.cpp
// FUNCTION: 0x00607900
void *__cdecl GUI::GoToForgotPasswordMessage::Create(void)
{
    return new GoToForgotPasswordMessage();
}

// From src/GUI/0x00607960_GUI_ShowDialogBoxMessage_CreateDefault.cpp
// FUNCTION: 0x00607960
void *GUI::ShowDialogBoxMessage::Create()
{
    return new ShowDialogBoxMessage;
}

// From src/GUI/0x006079C0_GUI_ShowItemSplitDialogMessage_CreateDefault.cpp
// FUNCTION: 0x006079C0
void *GUI::ShowItemSplitDialogMessage::Create()
{
    return new GUI::ShowItemSplitDialogMessage();
}

// From src/Messaging/0x00607A20_RotatePaperdollLeftMessage_Create.cpp
// FUNCTION: 0x00607A20
void *RotatePaperdollLeftMessage::Create()
{
    return new RotatePaperdollLeftMessage();
}

// From src/Messaging/0x00607A90_RotatePaperdollRightMessage_Create.cpp
// FUNCTION: 0x00607A90
void *RotatePaperdollRightMessage::Create()
{
    return new RotatePaperdollRightMessage();
}

// From src/Messaging/0x00607B00_RotatePaperdollCameraMessage_Create.cpp
// FUNCTION: 0x00607B00
void *RotatePaperdollCameraMessage::Create()
{
    return new RotatePaperdollCameraMessage();
}

// From src/Messaging/0x00607B70_UpdatePortraitMessage_Create.cpp
// FUNCTION: 0x00607B70
void *UpdatePortraitMessage::Create()
{
    return new UpdatePortraitMessage;
}

// From src/Messaging/0x00607BD0_RepairItemMessage_Create.cpp
// FUNCTION: 0x00607BD0
void *RepairItemMessage::Create()
{
    return new RepairItemMessage();
}

// From src/Messaging/0x00607C30_AttachRuneToItemMessage_Create.cpp
// FUNCTION: 0x00607C30
void *AttachRuneToItemMessage::Create()
{
    return new AttachRuneToItemMessage();
}

// From src/Messaging/0x00607CB0_DetachRuneFromItemMessage_Create.cpp
// FUNCTION: 0x00607CB0
void *DetachRuneFromItemMessage::Create()
{
    DetachRuneFromItemMessage *p = new DetachRuneFromItemMessage();
    return p;
}

// From src/Messaging/0x00607D30_SetSoundSetMessage_Create.cpp
// FUNCTION: 0x00607D30
void *SetSoundSetMessage::Create()
{
    return new SetSoundSetMessage();
}

// From src/GUI/0x00607DA0_GUI_TestSoundSetMessage_CreateDefault.cpp
// FUNCTION: 0x00607DA0
void *GUI::TestSoundSetMessage::Create()
{
    return new TestSoundSetMessage();
}

// From src/Messaging/0x00607E20_PlaySoundSetEntryMessage_Create.cpp
// FUNCTION: 0x00607E20
void *PlaySoundSetEntryMessage::Create()
{
    return new PlaySoundSetEntryMessage();
}

// From src/GUI/0x00607EA0_GUI_StartDraggingMessage_CreateDefault.cpp
// FUNCTION: 0x00607EA0
void *GUI::StartDraggingMessage::Create()
{
    StartDraggingMessage *p = new StartDraggingMessage();
    if (p)
    {
    }
    return p;
}

// From src/GUI/0x00607F10_GUI_StopDraggingMessage_CreateDefault.cpp
// FUNCTION: 0x00607F10
void *GUI::StopDraggingMessage::Create()
{
    return new StopDraggingMessage();
}

// From src/GUI/0x00607F90_GUI_DialogBoxClosedMessage_CreateDefault.cpp
// FUNCTION: 0x00607F90
void *GUI::DialogBoxClosedMessage::Create()
{
    return new DialogBoxClosedMessage();
}

// From src/GUI/0x00607FF0_GUI_ForceInventoryRefreshMessage_CreateDefault.cpp
// FUNCTION: 0x00607FF0
void *GUI::ForceInventoryRefreshMessage::Create()
{
    return new GUI::ForceInventoryRefreshMessage();
}

// From src/GUI/0x00608050_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00608050
GUI::InvokeCallbackMessage::InvokeCallbackMessage()
{
}

// From src/GUI/0x006080C0_GUI_InvokeCallbackMessage_GetType.cpp
// FUNCTION: 0x006080C0
void *GUI::InvokeCallbackMessage::GetType()
{
    if ((GUI::InvokeCallbackMessage::GetType::s_guard & 1) == 0)
    {
        GUI::InvokeCallbackMessage::GetType::s_guard = GUI::InvokeCallbackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608100_GUI_InvokeCallbackMessage_InitType.cpp
// FUNCTION: 0x00608100
void GUI::InvokeCallbackMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608160_GUI_InvokeCallbackMessage_Read.cpp
// FUNCTION: 0x00608160
void GUI::InvokeCallbackMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->movieName);
    ((Messages::DataStream *)ar)->ReadString(&this->functionName);
    ((Messages::DataStream *)ar)->ReadString(&this->argument);
}

// From src/GUI/0x006081A0_GUI_InvokeCallbackMessage_GetName.cpp
// FUNCTION: 0x006081A0
void *GUI::InvokeCallbackMessage::GetName()
{
    static ECBase::ECString s_name(L"InvokeCallbackMessage");
    return &s_name;
}

// From src/GUI/0x00608210_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00608210
GUI::InvokeCallbackMessage::InvokeCallbackMessage(const InvokeCallbackMessage &other)
    : Messages::GameMessage(other), movieName(other.movieName), functionName(other.functionName),
      argument(other.argument)
{
}

namespace GUI
{
class __declspec(novtable) InvokeCallbackMessage;

} // namespace GUI
// From src/GUI/0x006082A0_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x006082A0
GUI::InvokeCallbackMessage::~InvokeCallbackMessage()
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUI::InvokeCallbackMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GUI::InvokeCallbackMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUI::InvokeCallbackMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GUI::InvokeCallbackMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GUI::InvokeCallbackMessage::vf20(int, int, int, int)
{
}

// From src/GUI/0x00608320_GUI_ShowInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x00608320
void *GUI::ShowInventoryGUIMessage::GetType()
{
    if ((GUI::ShowInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowInventoryGUIMessage::GetType::s_guard = GUI::ShowInventoryGUIMessage::GetType::s_guard | 1;
        GUI::ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowInventoryGUIMessage::s_classInfo;
}

// From src/GUI/0x00608350_GUI_ShowInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x00608350
void *GUI::ShowInventoryGUIMessage::Clone()
{
    return new GUI::ShowInventoryGUIMessage(*this);
}

// From src/GUI/0x006083D0_GUI_ShowInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x006083D0
void GUI::ShowInventoryGUIMessage::InitType()
{
    if ((GUI::ShowInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowInventoryGUIMessage::GetType::s_guard = GUI::ShowInventoryGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006083F0_GUI_ShowInventoryGUIMessage_Read.cpp
// FUNCTION: 0x006083F0
void GUI::ShowInventoryGUIMessage::Read(void *ar)
{
    static_cast<Messages::DataStream *>(ar)->ReadBool(&this->showContainer);
    static_cast<Messages::DataStream *>(ar)->ReadUInt32(&this->containerId);
    static_cast<Messages::DataStream *>(ar)->ReadBool(&this->canAddItemsToContainer);
}

// From src/GUI/0x00608430_GUI_ShowInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608430
void *GUI::ShowInventoryGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowInventoryGUIMessage");
    return &s_name;
}

// From src/GUI/0x006084A0_GUI_HideInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x006084A0
void *GUI::HideInventoryGUIMessage::GetType()
{
    if ((GUI::HideInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideInventoryGUIMessage::GetType::s_guard = GUI::HideInventoryGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006084D0_GUI_HideInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x006084D0
void *GUI::HideInventoryGUIMessage::Clone()
{
    return new HideInventoryGUIMessage(*this);
}

// From src/GUI/0x00608540_GUI_HideInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x00608540
void GUI::HideInventoryGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608560_GUI_HideInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608560
void *GUI::HideInventoryGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideInventoryGUIMessage");
    return &s_name;
}

// From src/GUI/0x006085D0_GUI_ShowJournalGUIMessage_GetType.cpp
// FUNCTION: 0x006085D0
inline void *GUI::ShowJournalGUIMessage::GetType()
{
    if ((GUI::ShowJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowJournalGUIMessage::GetType::s_guard = GUI::ShowJournalGUIMessage::GetType::s_guard | 1;
        GUI::ShowJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowJournalGUIMessage::s_classInfo;
}

// From src/GUI/0x00608600_GUI_ShowJournalGUIMessage_Clone.cpp
// FUNCTION: 0x00608600
void *GUI::ShowJournalGUIMessage::Clone()
{
    return new GUI::ShowJournalGUIMessage(*this);
}

// From src/GUI/0x00608670_GUI_ShowJournalGUIMessage_InitType.cpp
// FUNCTION: 0x00608670
void GUI::ShowJournalGUIMessage::InitType()
{
    if ((GUI::ShowJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowJournalGUIMessage::GetType::s_guard = GUI::ShowJournalGUIMessage::GetType::s_guard | 1;
        GUI::ShowJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608690_GUI_ShowJournalGUIMessage_GetName.cpp
// FUNCTION: 0x00608690
void *GUI::ShowJournalGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowJournalGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUI::ShowJournalGUIMessage::Read(void *)
{
}

// From src/GUI/0x00608700_GUI_HideJournalGUIMessage_GetType.cpp
// FUNCTION: 0x00608700
inline void *GUI::HideJournalGUIMessage::GetType()
{
    if ((GUI::HideJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideJournalGUIMessage::GetType::s_guard = GUI::HideJournalGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608730_GUI_HideJournalGUIMessage_Clone.cpp
// FUNCTION: 0x00608730
void *GUI::HideJournalGUIMessage::Clone()
{
    return new HideJournalGUIMessage(*this);
}

// From src/GUI/0x006087A0_GUI_HideJournalGUIMessage_InitType.cpp
// FUNCTION: 0x006087A0
void GUI::HideJournalGUIMessage::InitType()
{
    if ((GUI::HideJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideJournalGUIMessage::GetType::s_guard = GUI::HideJournalGUIMessage::GetType::s_guard | 1;
        GUI::HideJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006087C0_GUI_HideJournalGUIMessage_GetName.cpp
// FUNCTION: 0x006087C0
void *GUI::HideJournalGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideJournalGUIMessage");
    return &s_name;
}

// From src/GUI/0x00608830_GUI_ShowConversationGUIMessage_GetType.cpp
// FUNCTION: 0x00608830
void *GUI::ShowConversationGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608860_GUI_ShowConversationGUIMessage_Clone.cpp
// FUNCTION: 0x00608860
void *GUI::ShowConversationGUIMessage::Clone()
{
    return new ShowConversationGUIMessage(*this);
}

// From src/GUI/0x006088D0_GUI_ShowConversationGUIMessage_InitType.cpp
// FUNCTION: 0x006088D0
void GUI::ShowConversationGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006088F0_GUI_ShowConversationGUIMessage_GetName.cpp
// FUNCTION: 0x006088F0
void *GUI::ShowConversationGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowConversationGUIMessage");
    return &s_name;
}

// From src/GUI/0x00608960_GUI_HideConversationGUIMessage_GetType.cpp
// FUNCTION: 0x00608960
void *GUI::HideConversationGUIMessage::GetType()
{
    if ((GUI::HideConversationGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideConversationGUIMessage::GetType::s_guard = GUI::HideConversationGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608990_GUI_HideConversationGUIMessage_Clone.cpp
// FUNCTION: 0x00608990
void *GUI::HideConversationGUIMessage::Clone()
{
    return new GUI::HideConversationGUIMessage(*this);
}

// From src/GUI/0x00608A00_GUI_HideConversationGUIMessage_InitType.cpp
// FUNCTION: 0x00608A00
void GUI::HideConversationGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608A20_GUI_HideConversationGUIMessage_GetName.cpp
// FUNCTION: 0x00608A20
void *GUI::HideConversationGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideConversationGUIMessage");
    return &s_name;
}

// From src/GUI/0x00608A90_GUI_ShowCharGenGUIMessage_GetType.cpp
// FUNCTION: 0x00608A90
void *GUI::ShowCharGenGUIMessage::GetType()
{
    if ((GUI::ShowCharGenGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowCharGenGUIMessage::GetType::s_guard = GUI::ShowCharGenGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608AC0_GUI_ShowCharGenGUIMessage_Clone.cpp
// FUNCTION: 0x00608AC0
void *GUI::ShowCharGenGUIMessage::Clone()
{
    return new ShowCharGenGUIMessage(*this);
}

// From src/GUI/0x00608B30_GUI_ShowCharGenGUIMessage_InitType.cpp
// FUNCTION: 0x00608B30
void GUI::ShowCharGenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608B50_GUI_ShowCharGenGUIMessage_GetName.cpp
// FUNCTION: 0x00608B50
void *GUI::ShowCharGenGUIMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"ShowCharGenGUIMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void GUI::ShowCharGenGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&mode);
}

// From src/GUI/0x00608BC0_GUI_HideCharGenGUIMessage_GetType.cpp
// FUNCTION: 0x00608BC0
void *GUI::HideCharGenGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608BF0_GUI_HideCharGenGUIMessage_Clone.cpp
// FUNCTION: 0x00608BF0
void *GUI::HideCharGenGUIMessage::Clone()
{
    return new HideCharGenGUIMessage(*this);
}

// From src/GUI/0x00608C60_GUI_HideCharGenGUIMessage_InitType.cpp
// FUNCTION: 0x00608C60
void GUI::HideCharGenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608C80_GUI_HideCharGenGUIMessage_GetName.cpp
// FUNCTION: 0x00608C80
void *GUI::HideCharGenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideCharGenGUIMessage");
    return &s_name;
}

// the exe folds this body with GUI::GoToLevelUpMessage::Read (0x00609680)
void GUI::ShowContainerGUIMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadUInt32(&container);
    ((Messages::DataStream *)stream)->ReadBool(reinterpret_cast<bool *>(&canAddItems));
}

// From src/GUI/0x00608CF0_GUI_ShowContainerGUIMessage_GetType.cpp
// FUNCTION: 0x00608CF0
__forceinline void *GUI::ShowContainerGUIMessage::GetType()
{
    if ((GUI::ShowContainerGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowContainerGUIMessage::GetType::s_guard = GUI::ShowContainerGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608D20_GUI_ShowContainerGUIMessage_Clone.cpp
// FUNCTION: 0x00608D20
void *GUI::ShowContainerGUIMessage::Clone()
{
    return new ShowContainerGUIMessage(*this);
}

// From src/GUI/0x00608D90_GUI_ShowContainerGUIMessage_InitType.cpp
// FUNCTION: 0x00608D90
void GUI::ShowContainerGUIMessage::InitType()
{
    GUI::ShowContainerGUIMessage::GetType();
}

// From src/GUI/0x00608DB0_GUI_ShowContainerGUIMessage_GetName.cpp
// FUNCTION: 0x00608DB0
void *GUI::ShowContainerGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowContainerGUIMessage");
    return &s_name;
}

// From src/GUI/0x00608E20_GUI_HideContainerGUIMessage_GetType.cpp
// FUNCTION: 0x00608E20
void *GUI::HideContainerGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608E50_GUI_HideContainerGUIMessage_Clone.cpp
// FUNCTION: 0x00608E50
void *GUI::HideContainerGUIMessage::Clone()
{
    return new HideContainerGUIMessage(*this);
}

// From src/GUI/0x00608EC0_GUI_HideContainerGUIMessage_InitType.cpp
// FUNCTION: 0x00608EC0
void GUI::HideContainerGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608EE0_GUI_HideContainerGUIMessage_GetName.cpp
// FUNCTION: 0x00608EE0
void *GUI::HideContainerGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideContainerGUIMessage");
    return &s_name;
}

// From src/GUI/0x00608F50_GUI_UpdateFloatyLayerStageSizeMessage_GetType.cpp
// FUNCTION: 0x00608F50
void *GUI::UpdateFloatyLayerStageSizeMessage::GetType()
{
    if ((GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard & 1) == 0)
    {
        GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard =
            GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608F80_GUI_UpdateFloatyLayerStageSizeMessage_Clone.cpp
// FUNCTION: 0x00608F80
void *GUI::UpdateFloatyLayerStageSizeMessage::Clone()
{
    return new UpdateFloatyLayerStageSizeMessage(*this);
}

// From src/GUI/0x00608FF0_GUI_UpdateFloatyLayerStageSizeMessage_InitType.cpp
// FUNCTION: 0x00608FF0
void GUI::UpdateFloatyLayerStageSizeMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609010_GUI_UpdateFloatyLayerStageSizeMessage_Read.cpp
// FUNCTION: 0x00609010
void GUI::UpdateFloatyLayerStageSizeMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadInt32(&width);
    ((Messages::DataStream *)ar)->ReadInt32(&height);
}

// From src/GUI/0x00609040_GUI_UpdateFloatyLayerStageSizeMessage_GetName.cpp
// FUNCTION: 0x00609040
void *GUI::UpdateFloatyLayerStageSizeMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateFloatyLayerStageSizeMessage");
    return &s_name;
}

// the exe folds this body with Messages::Message::Read_WString_UInt (0x00775D50)

void GUI::GoToGuiWithFollowerMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&name);
    input->ReadUInt32(reinterpret_cast<unsigned int *>(&followerId));
}

// From src/GUI/0x006090B0_GUI_GoToQuestMessage_GetType.cpp
// FUNCTION: 0x006090B0
void *GUI::GoToQuestMessage::GetType()
{
    if ((GUI::GoToQuestMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToQuestMessage::GetType::s_guard = GUI::GoToQuestMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006090E0_GUI_GoToQuestMessage_Clone.cpp
// FUNCTION: 0x006090E0
void *GUI::GoToQuestMessage::Clone()
{
    return new GoToQuestMessage(*this);
}

// From src/GUI/0x00609150_GUI_GoToQuestMessage_InitType.cpp
// FUNCTION: 0x00609150
void GUI::GoToQuestMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609170_GUI_GoToQuestMessage_Read.cpp
// FUNCTION: 0x00609170
void GUI::GoToQuestMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->text);
    ((Messages::DataStream *)ar)->ReadBool(&this->flag);
}

// From src/GUI/0x006091A0_GUI_GoToQuestMessage_GetName.cpp
// FUNCTION: 0x006091A0
void *GUI::GoToQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToQuestMessage");
    return &s_name;
}

// From src/GUI/0x00609210_GUI_GoToCodexMessage_GetType.cpp
// FUNCTION: 0x00609210
void *GUI::GoToCodexMessage::GetType()
{
    if ((GUI::GoToCodexMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToCodexMessage::GetType::s_guard = GUI::GoToCodexMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609240_GUI_GoToCodexMessage_Clone.cpp
// FUNCTION: 0x00609240
void *GUI::GoToCodexMessage::Clone()
{
    return new GoToCodexMessage(*this);
}

// From src/GUI/0x006092B0_GUI_GoToCodexMessage_InitType.cpp
// FUNCTION: 0x006092B0
void GUI::GoToCodexMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006092D0_GUI_GoToCodexMessage_Read.cpp
// FUNCTION: 0x006092D0
void GUI::GoToCodexMessage::Read(void *ar)
{
    static_cast<Messages::DataStream *>(ar)->ReadString(&text);
}

// From src/GUI/0x006092F0_GUI_GoToCodexMessage_GetName.cpp
// FUNCTION: 0x006092F0
void *GUI::GoToCodexMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToCodexMessage");
    return &s_name;
}

// From src/GUI/0x00609360_GUI_GoToJournalPRCTabMessage_GetType.cpp
// FUNCTION: 0x00609360
void *GUI::GoToJournalPRCTabMessage::GetType()
{
    if ((GUI::GoToJournalPRCTabMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToJournalPRCTabMessage::GetType::s_guard = GUI::GoToJournalPRCTabMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609390_GUI_GoToJournalPRCTabMessage_Clone.cpp
// FUNCTION: 0x00609390
void *GUI::GoToJournalPRCTabMessage::Clone()
{
    return new GoToJournalPRCTabMessage(*this);
}

// From src/GUI/0x00609400_GUI_GoToJournalPRCTabMessage_InitType.cpp
// FUNCTION: 0x00609400
void GUI::GoToJournalPRCTabMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609420_GUI_GoToJournalPRCTabMessage_GetName.cpp
// FUNCTION: 0x00609420
void *GUI::GoToJournalPRCTabMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToJournalPRCTabMessage");
    return &s_name;
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::GoToJournalPRCTabMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// From src/GUI/0x00609490_GUI_GoToItemMessage_GetType.cpp
// FUNCTION: 0x00609490
void *GUI::GoToItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006094C0_GUI_GoToItemMessage_Clone.cpp
// FUNCTION: 0x006094C0
void *GUI::GoToItemMessage::Clone()
{
    GoToItemMessage *result = 0;
    result = new GoToItemMessage(*this);
    return result;
}

// From src/GUI/0x00609530_GUI_GoToItemMessage_InitType.cpp
// FUNCTION: 0x00609530
void GUI::GoToItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609550_GUI_GoToItemMessage_GetName.cpp
// FUNCTION: 0x00609550
void *GUI::GoToItemMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToItemMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void GUI::GoToItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}

// From src/GUI/0x006095C0_GUI_GoToLevelUpMessage_GetType.cpp
// FUNCTION: 0x006095C0
void *GUI::GoToLevelUpMessage::GetType()
{
    if ((GUI::GoToLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToLevelUpMessage::GetType::s_guard = GUI::GoToLevelUpMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006095F0_GUI_GoToLevelUpMessage_Clone.cpp
// FUNCTION: 0x006095F0
void *GUI::GoToLevelUpMessage::Clone()
{
    return new GoToLevelUpMessage(*this);
}

// From src/GUI/0x00609660_GUI_GoToLevelUpMessage_InitType.cpp
// FUNCTION: 0x00609660
void GUI::GoToLevelUpMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609680_GUI_GoToLevelUpMessage_Read.cpp
// FUNCTION: 0x00609680
void GUI::GoToLevelUpMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadUInt32(&this->creatureId);
    ((Messages::DataStream *)ar)->ReadBool(&this->preferControlledCreature);
}

// From src/GUI/0x006096B0_GUI_GoToLevelUpMessage_GetName.cpp
// FUNCTION: 0x006096B0
void *GUI::GoToLevelUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToLevelUpMessage");
    return &s_name;
}

// FUNCTION: 0x00609720
void *GUI::GoToGuiWithFollowerMessage::GetType()
{
    if ((GUI::GoToGuiWithFollowerMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToGuiWithFollowerMessage::GetType::s_guard = GUI::GoToGuiWithFollowerMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00609750
void *GUI::GoToGuiWithFollowerMessage::Clone()
{
    return new GoToGuiWithFollowerMessage(*this);
}

// FUNCTION: 0x006097C0
void GUI::GoToGuiWithFollowerMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x006097E0
void *GUI::GoToGuiWithFollowerMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToGuiWithFollowerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GUI::GoToGuiWithFollowerMessage::vf0C()
{
}

// From src/GUI/0x00609850_GUI_GoToStoreMessage_GetType.cpp
// FUNCTION: 0x00609850
void *GUI::GoToStoreMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609880_GUI_GoToStoreMessage_Clone.cpp
// FUNCTION: 0x00609880
void *GUI::GoToStoreMessage::Clone()
{
    return new GoToStoreMessage(*this);
}

// From src/GUI/0x006098F0_GUI_GoToStoreMessage_InitType.cpp
// FUNCTION: 0x006098F0
void GUI::GoToStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609910_GUI_GoToStoreMessage_GetName.cpp
// FUNCTION: 0x00609910
void *GUI::GoToStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToStoreMessage");
    return &s_name;
}

// From src/GUI/0x00609980_GUI_GoToForumsMessage_GetType.cpp
// FUNCTION: 0x00609980
void *GUI::GoToForumsMessage::GetType()
{
    if ((GUI::GoToForumsMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToForumsMessage::GetType::s_guard = GUI::GoToForumsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006099B0_GUI_GoToForumsMessage_Clone.cpp
// FUNCTION: 0x006099B0
void *GUI::GoToForumsMessage::Clone()
{
    GoToForumsMessage *p = new GoToForumsMessage(*this);
    return p;
}

// From src/GUI/0x00609A20_GUI_GoToForumsMessage_InitType.cpp
// FUNCTION: 0x00609A20
void GUI::GoToForumsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609A40_GUI_GoToForumsMessage_GetName.cpp
// FUNCTION: 0x00609A40
void *GUI::GoToForumsMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToForumsMessage");
    return &s_name;
}

// From src/GUI/0x00609AB0_GUI_GoToOnlineProfileMessage_GetType.cpp
// FUNCTION: 0x00609AB0
void *GUI::GoToOnlineProfileMessage::GetType()
{
    if ((GUI::GoToOnlineProfileMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToOnlineProfileMessage::GetType::s_guard = GUI::GoToOnlineProfileMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609AE0_GUI_GoToOnlineProfileMessage_Clone.cpp
// FUNCTION: 0x00609AE0
void *GUI::GoToOnlineProfileMessage::Clone()
{
    return new GoToOnlineProfileMessage(*this);
}

// From src/GUI/0x00609B50_GUI_GoToOnlineProfileMessage_InitType.cpp
// FUNCTION: 0x00609B50
void GUI::GoToOnlineProfileMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609B70_GUI_GoToOnlineProfileMessage_GetName.cpp
// FUNCTION: 0x00609B70
void *GUI::GoToOnlineProfileMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToOnlineProfileMessage");
    return &s_name;
}

// From src/GUI/0x00609BE0_GUI_GoToForgotPasswordMessage_GetType.cpp
// FUNCTION: 0x00609BE0
void *GUI::GoToForgotPasswordMessage::GetType()
{
    if ((GUI::GoToForgotPasswordMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToForgotPasswordMessage::GetType::s_guard = GUI::GoToForgotPasswordMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609C10_GUI_GoToForgotPasswordMessage_Clone.cpp
// FUNCTION: 0x00609C10
void *GUI::GoToForgotPasswordMessage::Clone()
{
    return new GoToForgotPasswordMessage(*this);
}

// From src/GUI/0x00609C80_GUI_GoToForgotPasswordMessage_InitType.cpp
// FUNCTION: 0x00609C80
void GUI::GoToForgotPasswordMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609CA0_GUI_GoToForgotPasswordMessage_GetName.cpp
// FUNCTION: 0x00609CA0
void *GUI::GoToForgotPasswordMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToForgotPasswordMessage");
    return &s_name;
}

// From src/GUI/0x00609D10_GUI_ShowDialogBoxMessage_GetType.cpp
// FUNCTION: 0x00609D10
void *GUI::ShowDialogBoxMessage::GetType()
{
    if ((GUI::ShowDialogBoxMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowDialogBoxMessage::GetType::s_guard = GUI::ShowDialogBoxMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609D40_GUI_ShowDialogBoxMessage_Clone.cpp
// FUNCTION: 0x00609D40
void *GUI::ShowDialogBoxMessage::Clone()
{
    return new ShowDialogBoxMessage(*this);
}

// From src/GUI/0x00609DB0_GUI_ShowDialogBoxMessage_InitType.cpp
// FUNCTION: 0x00609DB0
void GUI::ShowDialogBoxMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609DD0_GUI_ShowDialogBoxMessage_GetName.cpp
// FUNCTION: 0x00609DD0
void *GUI::ShowDialogBoxMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowDialogBoxMessage");
    return &s_name;
}

// From src/GUI/0x00609E40_GUI_ShowItemSplitDialogMessage_GetType.cpp
// FUNCTION: 0x00609E40
void *GUI::ShowItemSplitDialogMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609E70_GUI_ShowItemSplitDialogMessage_Clone.cpp
// FUNCTION: 0x00609E70
void *GUI::ShowItemSplitDialogMessage::Clone()
{
    return new GUI::ShowItemSplitDialogMessage(*this);
}

// From src/GUI/0x00609EE0_GUI_ShowItemSplitDialogMessage_InitType.cpp
// FUNCTION: 0x00609EE0
void GUI::ShowItemSplitDialogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609F00_GUI_ShowItemSplitDialogMessage_GetName.cpp
// FUNCTION: 0x00609F00
void *GUI::ShowItemSplitDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowItemSplitDialogMessage");
    return &s_name;
}

// From src/GUI/0x00609F70_GUI_TestSoundSetMessage_GetType.cpp
// FUNCTION: 0x00609F70
void *GUI::TestSoundSetMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609FA0_GUI_TestSoundSetMessage_Clone.cpp
// FUNCTION: 0x00609FA0
void *GUI::TestSoundSetMessage::Clone()
{
    return new TestSoundSetMessage(*this);
}

// From src/GUI/0x0060A010_GUI_TestSoundSetMessage_InitType.cpp
// FUNCTION: 0x0060A010
void GUI::TestSoundSetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x0060A030_GUI_TestSoundSetMessage_GetName.cpp
// FUNCTION: 0x0060A030
void *GUI::TestSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"TestSoundSetMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void GUI::TestSoundSetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&soundSetId);
}

// From src/GUI/0x0060A0A0_GUI_StartDraggingMessage_GetType.cpp
// FUNCTION: 0x0060A0A0
__forceinline void *GUI::StartDraggingMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x0060A0D0_GUI_StartDraggingMessage_Clone.cpp
// FUNCTION: 0x0060A0D0
void *GUI::StartDraggingMessage::Clone()
{
    return new StartDraggingMessage(*this);
}

// From src/GUI/0x0060A140_GUI_StartDraggingMessage_InitType.cpp
// FUNCTION: 0x0060A140
void GUI::StartDraggingMessage::InitType()
{
    StartDraggingMessage::GetType();
}

// From src/GUI/0x0060A160_GUI_StartDraggingMessage_GetName.cpp
// FUNCTION: 0x0060A160
void *GUI::StartDraggingMessage::GetName()
{
    static ECBase::ECString s_name(L"StartDraggingMessage");
    return &s_name;
}

// From src/GUI/0x0060A1D0_GUI_StopDraggingMessage_GetType.cpp
// FUNCTION: 0x0060A1D0
void *GUI::StopDraggingMessage::GetType()
{
    if ((GUI::StopDraggingMessage::GetType::s_guard & 1) == 0)
    {
        GUI::StopDraggingMessage::GetType::s_guard = GUI::StopDraggingMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x0060A200_GUI_StopDraggingMessage_Clone.cpp
// FUNCTION: 0x0060A200
void *GUI::StopDraggingMessage::Clone()
{
    return new StopDraggingMessage(*this);
}

// From src/GUI/0x0060A270_GUI_StopDraggingMessage_InitType.cpp
// FUNCTION: 0x0060A270
void GUI::StopDraggingMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x0060A290_GUI_StopDraggingMessage_GetName.cpp
// FUNCTION: 0x0060A290
void *GUI::StopDraggingMessage::GetName()
{
    static ECBase::ECString s_name(L"StopDraggingMessage");
    return &s_name;
}

// the exe folds this body with Messages::Message::Read_Bool (0x00774030)

void GUI::StopDraggingMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(reinterpret_cast<bool *>(&cancelled));
}

// From src/Messaging/0x0060A300_RotatePaperdollLeftMessage_Clone.cpp
// FUNCTION: 0x0060A300
void *RotatePaperdollLeftMessage::Clone()
{
    return new RotatePaperdollLeftMessage(*this);
}

// From src/Messaging/0x0060A370_RotatePaperdollLeftMessage_GetName.cpp
// FUNCTION: 0x0060A370
void *RotatePaperdollLeftMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollLeftMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00734520)
void RotatePaperdollLeftMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&angle);
}

// From src/Messaging/0x0060A3E0_RotatePaperdollRightMessage_Clone.cpp
// FUNCTION: 0x0060A3E0
void *RotatePaperdollRightMessage::Clone()
{
    return new RotatePaperdollRightMessage(*this);
}

// From src/Messaging/0x0060A450_RotatePaperdollRightMessage_GetName.cpp
// FUNCTION: 0x0060A450
void *RotatePaperdollRightMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollRightMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00734520)
void RotatePaperdollRightMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&angle);
}

// From src/Messaging/0x0060A4C0_RotatePaperdollCameraMessage_Clone.cpp
// FUNCTION: 0x0060A4C0
void *RotatePaperdollCameraMessage::Clone()
{
    return new RotatePaperdollCameraMessage(*this);
}

// From src/Messaging/0x0060A530_RotatePaperdollCameraMessage_GetName.cpp
// FUNCTION: 0x0060A530
void *RotatePaperdollCameraMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollCameraMessage");
    return &s_name;
}

// From src/Messaging/0x0060A5A0_UpdatePortraitMessage_Clone.cpp
// FUNCTION: 0x0060A5A0
void *UpdatePortraitMessage::Clone()
{
    return new UpdatePortraitMessage(*this);
}

// From src/Messaging/0x0060A610_UpdatePortraitMessage_GetName.cpp
// FUNCTION: 0x0060A610
void *UpdatePortraitMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdatePortraitMessage");
    return &s_name;
}

// From src/Messaging/0x0060A680_SetFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0060A680
void *SetFullScreenGUIMessage::Clone()
{
    return new SetFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0060A6F0_SetFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0060A6F0
void *SetFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"SetFullScreenGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetFullScreenGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetFullScreenGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetFullScreenGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetFullScreenGUIMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetFullScreenGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// From src/Messaging/0x0060A760_HideFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0060A760
void *HideFullScreenGUIMessage::Clone()
{
    return new HideFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0060A7D0_HideFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0060A7D0
void *HideFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFullScreenGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFullScreenGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFullScreenGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFullScreenGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideFullScreenGUIMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x0060A840_ShowCraftingGUIMessage_Clone.cpp
// FUNCTION: 0x0060A840
void *ShowCraftingGUIMessage::Clone()
{
    ShowCraftingGUIMessage *p = new ShowCraftingGUIMessage(*this);
    return p;
}

// From src/Messaging/0x0060A8B0_ShowCraftingGUIMessage_GetName.cpp
// FUNCTION: 0x0060A8B0
void *ShowCraftingGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCraftingGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowCraftingGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void ShowCraftingGUIMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCraftingGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCraftingGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowCraftingGUIMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowCraftingGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&craftingSkillId);
}

// From src/Messaging/0x0060A920_HideCraftingGUIMessage_Clone.cpp
// FUNCTION: 0x0060A920
void *HideCraftingGUIMessage::Clone()
{
    return new HideCraftingGUIMessage(*this);
}

// From src/Messaging/0x0060A990_HideCraftingGUIMessage_GetName.cpp
// FUNCTION: 0x0060A990
void *HideCraftingGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideCraftingGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideCraftingGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideCraftingGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideCraftingGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideCraftingGUIMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x0060AA00_RepairItemMessage_Clone.cpp
// FUNCTION: 0x0060AA00
void *RepairItemMessage::Clone()
{
    return new RepairItemMessage(*this);
}

// From src/Messaging/0x0060AA70_RepairItemMessage_GetName.cpp
// FUNCTION: 0x0060AA70
void *RepairItemMessage::GetName()
{
    static ECBase::ECString s_name(L"RepairItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RepairItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RepairItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RepairItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RepairItemMessage::vf20(int, int, int, int)
{
}

// From src/Messaging/0x0060AAE0_AttachRuneToItemMessage_Clone.cpp
// FUNCTION: 0x0060AAE0
void *AttachRuneToItemMessage::Clone()
{
    return new AttachRuneToItemMessage(*this);
}

// From src/Messaging/0x0060AB50_AttachRuneToItemMessage_GetName.cpp
// FUNCTION: 0x0060AB50
void *AttachRuneToItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AttachRuneToItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AttachRuneToItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AttachRuneToItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AttachRuneToItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AttachRuneToItemMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void AttachRuneToItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&runeItemId);
    input->ReadUInt32(&slotIndex);
}

// From src/Messaging/0x0060ABC0_DetachRuneFromItemMessage_Clone.cpp
// FUNCTION: 0x0060ABC0
void *DetachRuneFromItemMessage::Clone()
{
    return new DetachRuneFromItemMessage(*this);
}

// From src/Messaging/0x0060AC30_DetachRuneFromItemMessage_GetName.cpp
// FUNCTION: 0x0060AC30
void *DetachRuneFromItemMessage::GetName()
{
    static ECBase::ECString s_name(L"DetachRuneFromItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DetachRuneFromItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DetachRuneFromItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DetachRuneFromItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DetachRuneFromItemMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void DetachRuneFromItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&slotIndex);
}

// From src/Messaging/0x0060ACA0_SetSoundSetMessage_Clone.cpp
// FUNCTION: 0x0060ACA0
void *SetSoundSetMessage::Clone()
{
    return new SetSoundSetMessage(*this);
}

// From src/Messaging/0x0060AD10_SetSoundSetMessage_GetName.cpp
// FUNCTION: 0x0060AD10
void *SetSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"SetSoundSetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetSoundSetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSoundSetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSoundSetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetSoundSetMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetSoundSetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// From src/Messaging/0x0060AD80_PlaySoundSetEntryMessage_Clone.cpp
// FUNCTION: 0x0060AD80
void *PlaySoundSetEntryMessage::Clone()
{
    PlaySoundSetEntryMessage *p = new PlaySoundSetEntryMessage(*this);
    return p;
}

// From src/Messaging/0x0060ADF0_PlaySoundSetEntryMessage_GetName.cpp
// FUNCTION: 0x0060ADF0
void *PlaySoundSetEntryMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"PlaySoundSetEntryMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PlaySoundSetEntryMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void PlaySoundSetEntryMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PlaySoundSetEntryMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PlaySoundSetEntryMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PlaySoundSetEntryMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void PlaySoundSetEntryMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&soundSetId);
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
            popup.showInputBox = 0;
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
                    if (sceneId == ScriptConst::GUI_INVENTORY &&
                        static_cast<GUI::GUIInventory *>(scene)->isContainer.Get())
                        event->SetInteger(0, ScriptConst::GUI_CONTAINER_INVENTORY);
                    else
                        event->SetInteger(0, sceneId);

                    AIMaster *ai = g_clientExoApp->aiMaster;
                    if (ai)
                        ai->DeliverNow(moduleId, moduleId, 10, event);
                }

                if (sceneId == ScriptConst::GUI_INVENTORY)
                {
                    if (!static_cast<GUI::GUIInventory *>(scene)->isContainer.Get())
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::SetFullScreenGUIMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::HideFullScreenGUIMessage &message)
{
    FinishFullScreenGUIForMode();
    PopAllFullScreens();
    return true;
}

// From
// src/GUI/0x0060B300_GUI_DragonAgeGUISystem_HandleMessage_ShowCraftingGUIMessage.cpp
// FUNCTION: 0x0060B300
bool GUI::DragonAgeGUISystem::HandleMessage(const ::ShowCraftingGUIMessage &message)
{
    GUICrafting *crafting = static_cast<GUICrafting *>(Scene(ScriptConst::GUI_CRAFTING));
    if (crafting != 0)
    {
        unsigned int skillId = message.craftingSkillId;
        crafting->GUICrafting_data.Set(skillId);
        if (!crafting->shown)
        {
            HandleMessage(SetFullScreenGUIMessage(L"Crafting"));
        }
    }
    return true;
}

// From
// src/GUI/0x0060B3C0_GUI_DragonAgeGUISystem_HandleMessage_HideCraftingGUIMessage.cpp
// FUNCTION: 0x0060B3C0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::HideCraftingGUIMessage &message_)
{
    void *message = (void *)&message_;
    HideFullScreenGUIMessage local;
    HandleMessage(local);
    return true;
}

// From
// src/GUI/0x0060B430_GUI_DragonAgeGUISystem_HandleMessage_GoToGuiWithFollowerMessage.cpp
// FUNCTION: 0x0060B430
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToGuiWithFollowerMessage &message_)
{
    if (g_clientExoApp->GetParty()->IsInPartyPool(message_.followerId))
    {
        SetFollowerForGui(message_.followerId);
        Messages::Send(&SetFullScreenGUIMessage(message_.name), static_cast<Messages::MessageReceiver *>(this));
    }
    return true;
}

// From
// src/GUI/0x0060B4D0_GUI_DragonAgeGUISystem_HandleMessage_GoToStoreMessage.cpp
// FUNCTION: 0x0060B4D0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToStoreMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToOnlineProfileMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ShowItemSplitDialogMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::SetSoundSetMessage &message)
{
    GUICharGen *g = dynamic_cast<GUICharGen *>(Scene(ScriptConst::GUI_CHAR_GEN));
    if (g != 0)
    {
        CCCreature *c = g->paperdoll110->paperCreature.Get();
        if (c != 0)
        {
            c->ForScript_SetSoundSet(const_cast<ECBase::ECString *>(&message.name), 0);
            return true;
        }
    }
    return false;
}

// From
// src/GUI/0x0060BA20_GUI_DragonAgeGUISystem_HandleMessage_TestSoundSetMessage.cpp
// FUNCTION: 0x0060BA20
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::TestSoundSetMessage &message)
{
    GUICharGen *g = dynamic_cast<GUICharGen *>(Scene(ScriptConst::GUI_CHAR_GEN));
    if (g != 0)
    {
        CCCreature *creature = g->paperdoll110->paperCreature.Get();
        if (creature != 0)
        {
            creature->PlaySoundSet(message.soundSetId, 1.0f, true);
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
        Messages::Send(&msg, static_cast<Messages::MessageReceiver *>(this));
    }
    return result;
}

// From
// src/GUI/0x0060BB60_GUI_DragonAgeGUISystem_HandleMessage_ShowDialogBoxMessage.cpp
// FUNCTION: 0x0060BB60
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ShowDialogBoxMessage &message)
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
        if (module->field_0x498->trainingMode == 0)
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

// FUNCTION: 0x0060BDE0
inline __declspec(noinline) float *GUI::DragonAgeGUISystem::ClampToMapRadius(float *out, float x, float y, float cx,
                                                                             float cy, float radius, bool *inside)
{
    float local_34 = x;
    float local_38 = y;
    float local_3c = 0.0f;
    bool bVar3 = true;
    if (radius > local_3c)
    {
        Math::Vector4f a;
        Math::Vector4f b;
        a.x = x;
        a.y = y;
        a.z = local_3c;
        b.x = cx;
        b.y = cy;
        b.z = 0.0f;
        CCArea *areaRaw = g_clientExoApp->GetControlledCreatureArea();
        _mm_store_ps(&a.x, _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
        b.v = a.v;
        float dx = b.x;
        float dy = b.y;
        CCArea *area = areaRaw;
        float d2 = (dx * dx + dy * dy) + b.z * b.z;
        float dist = (float)sqrt((double)d2);
        dist = dist * area->minimapScale;
        if (dist < radius + 5.0)
        {
            bVar3 = true;
        }
        else
        {
            bVar3 = false;
            local_34 = ((x - cx) / dist) * radius + cx;
            local_38 = ((y - cy) / dist) * radius + cy;
            float fy = y - cy;
            float fx = x - cx;
            float ang = (float)atan2((double)fy, (double)fx);
            float m = (float)(ang * 57.29577791868205);
            local_3c = (float)(m + 90.0);
        }
    }
    *inside = bVar3;
    out[0] = local_34;
    out[1] = local_38;
    out[2] = local_3c;
    return out;
}

// From src/GUI/0x0060BF40_GUI_ForceInventoryRefreshMessage_Clone.cpp
// FUNCTION: 0x0060BF40
void *GUI::ForceInventoryRefreshMessage::Clone()
{
    return new GUI::ForceInventoryRefreshMessage(*this);
}

// From src/GUI/0x0060BFB0_GUI_ForceInventoryRefreshMessage_GetName.cpp
// FUNCTION: 0x0060BFB0
void *GUI::ForceInventoryRefreshMessage::GetName()
{
    static ECBase::ECString s_name(L"ForceInventoryRefreshMessage");
    return &s_name;
}

// From src/GUI/0x0060C380_GUI_InvokeCallbackMessage_Create.cpp
// FUNCTION: 0x0060C380
void *GUI::InvokeCallbackMessage::Create()
{
    InvokeCallbackMessage *p = new InvokeCallbackMessage();
    return p;
}

namespace Messages
{
namespace Private
{
// FUNCTION: 0x0060C480
bool MessageHandler::Handle(void *receiver, void *message)
{
    return (((Target *)((char *)receiver + adjust))->*handlerFn)(message);
}

} // namespace Private
} // namespace Messages
// From src/GUI/0x0060C4A0_GUI_InvokeCallbackMessage_Clone.cpp
// FUNCTION: 0x0060C4A0
void *GUI::InvokeCallbackMessage::Clone()
{
    return new InvokeCallbackMessage(*this);
}

// From
// src/GUI/0x0060C530_GUI_DragonAgeGUISystem_HandleMessage_ShowInventoryGUIMessage.cpp
// FUNCTION: 0x0060C530
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ShowInventoryGUIMessage &message)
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
            scene->isContainer.Set(true);
            scene->canAddItemsToContainer.Set(message.canAddItemsToContainer);
        }
        else
        {
            scene->isContainer.Set(false);
        }
    }
    HandleMessage(SetFullScreenGUIMessage(L"Inventory"));
    return true;
}

// From
// src/GUI/0x0060C670_GUI_DragonAgeGUISystem_HandleMessage_ShowContainerGUIMessage.cpp
// FUNCTION: 0x0060C670
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::ShowContainerGUIMessage &message)
{
    bool v8;
    memcpy(&v8, &message.canAddItems, sizeof(v8));
    int v4 = (int)message.container;
    InventoryMessage msg(v4, v8);
    return HandleMessage(msg.message);
}

// From
// src/GUI/0x0060C700_GUI_DragonAgeGUISystem_HandleMessage_GoToLevelUpMessage.cpp
// FUNCTION: 0x0060C700
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToLevelUpMessage &message)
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

namespace GUI
{
// FUNCTION: 0x0060CA10
__declspec(noinline) float *__fastcall WorldToMapPosition(DragonAgeGUISystem *, MapOutput output, float x, float y)
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    float a = area->minimapLeft.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float b = area->minimapTop.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float c = area->minimapRight.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float d = area->minimapBottom.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float e = area->mapPixelsX;
    area = g_clientExoApp->GetControlledCreatureArea();
    float t = (x - a) / (c - a);
    float *o = output.value;
    o[0] = t * e;
    float t2 = (y - b) / (d - b);
    o[1] = t2 * area->mapPixelsY;
    o[2] = 0.0f;
    return o;
}

} // namespace GUI
// From
// src/GUI/0x0060CB10_GUI_DragonAgeGUISystem_RegisterHandler_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x0060CB10
void GUI::DragonAgeGUISystem::RegisterHandler_SetFullScreenGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
                                                            &GUI::DragonAgeGUISystem::HandleMessage>
        Handler;
    void *memory = ::operator new(sizeof(Handler));
    Handler *h;
    if (memory)
    {
        h = ConstructHandler(static_cast<Handler *>(memory), &GUI::DragonAgeGUISystem::HandleMessage);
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SetFullScreenGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060CBC0_GUI_DragonAgeGUISystem_RegisterHandler_ToggleMainInterfaceMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ToggleMainInterfaceMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060CBC0;

template <> inline Handler_0x0060CBC0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const ToggleMainInterfaceMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ToggleMainInterfaceMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060CC70_GUI_DragonAgeGUISystem_RegisterHandler_HideFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideFullScreenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060CC70;

template <> inline Handler_0x0060CC70::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const HideFullScreenGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HideFullScreenGUIMessage::s_classInfo, h);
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
    p->SetHandlerFn(fp);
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DisplayContextMenuMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060CDD0_GUI_DragonAgeGUISystem_RegisterHandler_HideContextMenuMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideContextMenuMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060CDD0;

template <> inline Handler_0x0060CDD0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const HideContextMenuMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// FUNCTION: 0x0060CDD0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContextMenuMessage()
{
    Handler_0x0060CDD0 *h = new Handler_0x0060CDD0;
    if ((HideContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        HideContextMenuMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HideContextMenuMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060CE80_GUI_DragonAgeGUISystem_RegisterHandler_ShowInventoryGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowInventoryGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060CE80;

template <> inline Handler_0x0060CE80::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::ShowInventoryGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// FUNCTION: 0x0060CE80
void GUI::DragonAgeGUISystem::RegisterHandler_ShowInventoryGUIMessage()
{
    Handler_0x0060CE80 *h = new Handler_0x0060CE80;
    if ((GUI::ShowInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowInventoryGUIMessage::GetType::s_guard |= 1;
        ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &ShowInventoryGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060CF10_GUI_DragonAgeGUISystem_RegisterHandler_HideInventoryGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideInventoryGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060CF10;

template <> inline Handler_0x0060CF10::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::HideInventoryGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::HideInventoryGUIMessage::s_classInfo, h);
}

namespace Messages
{
namespace Private
{
template <>
inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowJournalGUIMessage,
                                    &GUI::DragonAgeGUISystem::HandleMessage>::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::ShowJournalGUIMessage &) = &GUI::DragonAgeGUISystem::HandleMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}

} // namespace Private
} // namespace Messages
// FUNCTION: 0x0060CFA0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowJournalGUIMessage()
{
    MessageRegistry *reg = (MessageRegistry *)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem, ShowJournalGUIMessage,
                                                            &DragonAgeGUISystem::HandleMessage>
        Handler;
    Handler *h = new Handler;
    reg->Register(
        StaticClassInfo(),
        static_cast<Messages::ClassInfo *>(static_cast<ShowJournalGUIMessage *>(0)->ShowJournalGUIMessage::GetType()),
        h);
}

namespace Messages
{
namespace Private
{
template <>
inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideJournalGUIMessage,
                                    &GUI::DragonAgeGUISystem::HandleMessage>::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*fn)(const GUI::HideJournalGUIMessage &) = &GUI::DragonAgeGUISystem::HandleMessage;
    memcpy(&handlerFn, &fn, sizeof(fn));
}

} // namespace Private
} // namespace Messages
// FUNCTION: 0x0060D030
void GUI::DragonAgeGUISystem::RegisterHandler_HideJournalGUIMessage()
{
    MessageRegistry *reg = (MessageRegistry *)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem, HideJournalGUIMessage,
                                                            &DragonAgeGUISystem::HandleMessage>
        Handler;
    Handler *h = new Handler;
    reg->Register(
        StaticClassInfo(),
        static_cast<Messages::ClassInfo *>(static_cast<HideJournalGUIMessage *>(0)->HideJournalGUIMessage::GetType()),
        h);
}

// From
// src/GUI/0x0060D0C0_GUI_DragonAgeGUISystem_RegisterHandler_ShowCharGenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowCharGenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D0C0;

template <> inline Handler_0x0060D0C0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::ShowCharGenGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::ShowCharGenGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D150_GUI_DragonAgeGUISystem_RegisterHandler_HideCharGenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideCharGenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D150;

template <> inline Handler_0x0060D150::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::HideCharGenGUIMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage;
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::HideCharGenGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D1E0_GUI_DragonAgeGUISystem_RegisterHandler_ShowCraftingGUIMessage.cpp
// The observer and registry headers describe different legacy vector
// interfaces. The handler header supplies callback interfaces rather than
// receiver layouts.

template <>
inline Messages::Private::MemberFunctionMessageHandler<
    GUI::DragonAgeGUISystem, ShowCraftingGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage>::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const ShowCraftingGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// FUNCTION: 0x0060D1E0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCraftingGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ShowCraftingGUIMessage,
                                                            &GUI::DragonAgeGUISystem::HandleMessage>
        Handler;
    Handler *h = new Handler;
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        ShowCraftingGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ShowCraftingGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D290_GUI_DragonAgeGUISystem_RegisterHandler_HideCraftingGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideCraftingGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D290;

template <> inline Handler_0x0060D290::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const HideCraftingGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HideCraftingGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D340_GUI_DragonAgeGUISystem_RegisterHandler_ShowContainerGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowContainerGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D340;

template <> inline Handler_0x0060D340::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::ShowContainerGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage()
{
    Handler_0x0060D340 *h = new Handler_0x0060D340;
    if ((GUI::ShowContainerGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowContainerGUIMessage::GetType::s_guard |= 1;
        GUI::ShowContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::ShowContainerGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D3D0_GUI_DragonAgeGUISystem_RegisterHandler_HideContainerGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideContainerGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D3D0;

template <> inline Handler_0x0060D3D0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::HideContainerGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &HideContainerGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D460_GUI_DragonAgeGUISystem_RegisterHandler_UpdateFloatyLayerStageSizeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::UpdateFloatyLayerStageSizeMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D460;

template <> inline Handler_0x0060D460::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::UpdateFloatyLayerStageSizeMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D4F0_GUI_DragonAgeGUISystem_RegisterHandler_GoToQuestMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToQuestMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D4F0;

namespace Messages
{
namespace Private
{
template <> __forceinline Handler_0x0060D4F0::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::GoToQuestMessage &))(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage;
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GoToQuestMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D580_GUI_DragonAgeGUISystem_RegisterHandler_GoToCodexMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToCodexMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D580;

template <> inline Handler_0x0060D580::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToCodexMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToCodexMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D610_GUI_DragonAgeGUISystem_RegisterHandler_GoToJournalPRCTabMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToJournalPRCTabMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D610;

template <> inline Handler_0x0060D610::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::GoToJournalPRCTabMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage;
}

// FUNCTION: 0x0060D610
void GUI::DragonAgeGUISystem::RegisterHandler_GoToJournalPRCTabMessage()
{
    Handler_0x0060D610 *h = new Handler_0x0060D610();
    if ((GUI::GoToJournalPRCTabMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToJournalPRCTabMessage::GetType::s_guard |= 1;
        GUI::GoToJournalPRCTabMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToJournalPRCTabMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D6A0_GUI_DragonAgeGUISystem_RegisterHandler_GoToItemMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToItemMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D6A0;

template <> inline Handler_0x0060D6A0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToItemMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToItemMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D730_GUI_DragonAgeGUISystem_RegisterHandler_GoToLevelUpMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToLevelUpMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D730;

template <> inline Handler_0x0060D730::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToLevelUpMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToLevelUpMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D7C0_GUI_DragonAgeGUISystem_RegisterHandler_GoToGuiWithFollowerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToGuiWithFollowerMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D7C0;

template <> inline Handler_0x0060D7C0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToGuiWithFollowerMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToGuiWithFollowerMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D850_GUI_DragonAgeGUISystem_RegisterHandler_GoToStoreMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToStoreMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D850;

template <> inline Handler_0x0060D850::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToStoreMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToStoreMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D8E0_GUI_DragonAgeGUISystem_RegisterHandler_GoToForumsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForumsMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D8E0;

template <> inline Handler_0x0060D8E0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToForumsMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToForumsMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060D970_GUI_DragonAgeGUISystem_RegisterHandler_GoToOnlineProfileMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToOnlineProfileMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060D970;

template <> inline Handler_0x0060D970::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToOnlineProfileMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::GoToOnlineProfileMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060DA00_GUI_DragonAgeGUISystem_RegisterHandler_GoToForgotPasswordMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForgotPasswordMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060DA00;

template <> inline Handler_0x0060DA00::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::GoToForgotPasswordMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GoToForgotPasswordMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060DA90_GUI_DragonAgeGUISystem_RegisterHandler_ShowDialogBoxMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowDialogBoxMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060DA90;

template <> inline Handler_0x0060DA90::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::ShowDialogBoxMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ShowDialogBoxMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060DB20_GUI_DragonAgeGUISystem_RegisterHandler_ShowItemSplitDialogMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowItemSplitDialogMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060DB20;

template <> inline Handler_0x0060DB20::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::ShowItemSplitDialogMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &ShowItemSplitDialogMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060DBB0_GUI_DragonAgeGUISystem_RegisterHandler_SetSoundSetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetSoundSetMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060DBB0;

template <> inline Handler_0x0060DBB0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const SetSoundSetMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SetSoundSetMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060DC60_GUI_DragonAgeGUISystem_RegisterHandler_TestSoundSetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::TestSoundSetMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060DC60;

template <> inline Handler_0x0060DC60::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::TestSoundSetMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::TestSoundSetMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ForceInventoryRefreshMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060DCF0;

template <> inline Handler_0x0060DCF0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::ForceInventoryRefreshMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    reg->Register(StaticClassInfo(),
                  static_cast<Messages::ClassInfo *>(
                      static_cast<ForceInventoryRefreshMessage *>(0)->ForceInventoryRefreshMessage::GetType()),
                  h);
}

// From src/GUI/0x0060DD80_GUI_DragData_DragData.cpp
// FUNCTION: 0x0060DD80
GUI::DragData::DragData()
    : a058(ECBase::ECString()), a080(0U), a090(0U), a0A0(ECBase::ECString()), a0C8(ECBase::ECString()),
      a0F0(ECBase::ECString()), a118(ECBase::ECString()), a140(ECBase::ECString()), a168(ECBase::ECString()),
      a190(ECBase::ECString()), a1B8(0), a1C8(false), a1D8(false), a1E8(false), a1F8(false), a208(false), a218(false)
{
    AddNamedMember(L"DragImage", &a058);
    AddNamedMember(L"AbilityID", &a080);
    AddNamedMember(L"ObjectID", &a090);
    AddNamedMember(L"ItemTag", &a0A0);
    AddNamedMember(L"RefTemplate", &a0C8);
    AddNamedMember(L"DragSource", &a0F0);
    AddNamedMember(L"OnPickupCallback", &a118);
    AddNamedMember(L"OnValidDropCallback", &a140);
    AddNamedMember(L"OnInvalidDropCallback", &a168);
    AddNamedMember(L"DragAbortAttribute", &a190);
    AddNamedMember(L"StackSize", &a1B8);
    AddNamedMember(L"InfiniteStock", &a1C8);
    AddNamedMember(L"OwnedByStore", &a1D8);
    AddNamedMember(L"OwnedByBook", &a1E8);
    AddNamedMember(L"OwnedByInventory", &a1F8);
    AddNamedMember(L"OwnedByQuickbar", &a208);
    AddNamedMember(L"Indestructible", &a218);
}

// From src/GUI/0x0060E6C0_GUI_DragData_DragData.cpp
// FUNCTION: 0x0060E6C0 GUI::DragData::~DragData
void EmitDragDataDestructor(GUI::DragData *object)
{
    object->GUI::DragData::~DragData();
}

// FUNCTION: 0x0060E840
GUI::HighlightInfo::HighlightInfo() : attrBool58(false), attrInt68(0)
{
    RegisterMember(this, L"Highlight", &attrBool58);
    RegisterMember(this, L"HighlightArg", &attrInt68);
}

// FUNCTION: 0x0060E9C0
GUI::HighlightInfo::~HighlightInfo()
{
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
            ECBase::ECString a = argument->Trim(L" \t");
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::InvokeCallbackMessage &message)
{
    GuiMovie *movie = scaleformManager->FindMovie(message.movieName);
    if (movie != 0)
    {
        ECBase::ECString a = const_cast<ECBase::ECString &>(message.argument).Trim(L" \t");
        GFxValue result;
        GFxValue args(a.c_str());
        movie->Invoke(const_cast<ECBase::ECString &>(message.functionName).ToNarrow().c_str(), &result, &args, 1);
        return true;
    }
    return false;
}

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
    // Exe quirk (0x0060EF8A..0x0060EFEC): skip summons; take any id other than -1;
    // take -1 only if it is the selected creature or unavailable.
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
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060F130;

template <> inline Handler_0x0060F130::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::InvokeCallbackMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::InvokeCallbackMessage::s_classInfo, h);
}

static __forceinline void PopBackInline(ECBase::ECDynArray<int> &arr)
{
    if (arr.InlineSize() != 0)
    {
        int *last = arr.RawLast();
        arr.RawLastRef() = last - 1;
    }
}

// From src/GUI/0x0060F1E0_GUI_DragonAgeGUISystem_PopFullScreen.cpp
// FUNCTION: 0x0060F1E0
void GUI::DragonAgeGUISystem::PopFullScreen()
{
    if (fullScreens.size() != 0)
    {
        CloseScene(fullScreens.Back());
        PopBackInline(fullScreens);
    }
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::PopGUIScreenMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::ToggleFullScreenGUIMessage &message)
{
    int id = SceneIdByName(message.name);
    if (id != InvalidSceneId)
    {
        if (fullScreens.InlineSize() != 0)
        {
            if (fullScreens.Back() == id)
            {
                HideFullScreenGUIMessage msg;
                HandleMessage(msg);
                return true;
            }
        }
        HandleMessage(SetFullScreenGUIMessage(message.name));
        return true;
    }
    return false;
}

// From
// src/GUI/0x0060F3B0_GUI_DragonAgeGUISystem_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x0060F3B0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::SelectNextCharacterMessage &message)
{
    SelectAdjacentCharacter(1);
    return true;
}

// From
// src/GUI/0x0060F3C0_GUI_DragonAgeGUISystem_HandleMessage_SelectPreviousCharacterMessage.cpp
// FUNCTION: 0x0060F3C0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::SelectPreviousCharacterMessage &message)
{
    SelectAdjacentCharacter(-1);
    return true;
}

// From
// src/GUI/0x0060F3D0_GUI_DragonAgeGUISystem_HandleMessage_StartDraggingMessage.cpp
// FUNCTION: 0x0060F3D0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::StartDraggingMessage &message)
{
    attr194.Set(true);
    ECBase::ECDynArray<GuiMovie *> &movies = scaleformManager->hoveredMovies;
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
        args[0].SetNumber(message.x);
        args[1].SetNumber(message.y);
        movie->Invoke("Tooltips.StartDragging", 0, args, 2);
    }
    scaleformManager->StartDragging(scaleformManager->FindMovie(L"Tooltips"));
    return true;
}

// From
// src/GUI/0x0060F5E0_GUI_DragonAgeGUISystem_HandleMessage_StopDraggingMessage.cpp
// FUNCTION: 0x0060F5E0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::StopDraggingMessage &message)
{
    attr194.Set(false);
    ScaleformManager *mgr = scaleformManager;
    ECBase::ECDynArray<GuiMovie *> &movies = mgr->hoveredMovies;
    GuiMovie *m = 0;
    if (!movies.empty())
        m = movies.Back();
    if (!m)
        m = tooltipMovie;
    if (m)
    {
        GFxValue arg;
        bool cancelled;
        memcpy(&cancelled, &message.cancelled, sizeof(cancelled));
        arg.SetBoolean(cancelled);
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
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060F6E0;

template <> inline Handler_0x0060F6E0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const PopGUIScreenMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &PopGUIScreenMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060F790_GUI_DragonAgeGUISystem_RegisterHandler_ToggleFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ToggleFullScreenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060F790;

template <> inline Handler_0x0060F790::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const ToggleFullScreenGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ToggleFullScreenGUIMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060F840_GUI_DragonAgeGUISystem_RegisterHandler_SelectNextCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectNextCharacterMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060F840;

template <> inline Handler_0x0060F840::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const SelectNextCharacterMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectNextCharacterMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060F8F0_GUI_DragonAgeGUISystem_RegisterHandler_SelectPreviousCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectPreviousCharacterMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060F8F0;

template <> inline Handler_0x0060F8F0::MemberFunctionMessageHandler()
{
}

__forceinline Handler_0x0060F8F0 *ConstructPreviousCharHandler(
    Handler_0x0060F8F0 *h, bool (GUI::DragonAgeGUISystem::*callback)(const SelectPreviousCharacterMessage &))
{
    h->Handler_0x0060F8F0::MemberFunctionMessageHandler();
    h->SetHandlerFn(callback);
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
                                         &GUI::DragonAgeGUISystem::HandleMessage);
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SelectPreviousCharacterMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::StartDraggingMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060F9A0;

template <> inline Handler_0x0060F9A0::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const GUI::StartDraggingMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage;
}

// FUNCTION: 0x0060F9A0
void GUI::DragonAgeGUISystem::RegisterHandler_StartDraggingMessage()
{
    Handler_0x0060F9A0 *h = new Handler_0x0060F9A0();
    ((GUI::StartDraggingMessage *)0)->GUI::StartDraggingMessage::GetType();
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &GUI::StartDraggingMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060FA30_GUI_DragonAgeGUISystem_RegisterHandler_StopDraggingMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::StopDraggingMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060FA30;

template <> inline Handler_0x0060FA30::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::StopDraggingMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &StopDraggingMessage::s_classInfo, h);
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::HideGUIScreenMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::DialogBoxClosedMessage &message)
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
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060FEA0;

template <> inline Handler_0x0060FEA0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const HideGUIScreenMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &HideGUIScreenMessage::s_classInfo, h);
}

// From
// src/GUI/0x0060FF50_GUI_DragonAgeGUISystem_RegisterHandler_DialogBoxClosedMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::DialogBoxClosedMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x0060FF50;

template <> inline Handler_0x0060FF50::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const GUI::DialogBoxClosedMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DialogBoxClosedMessage::s_classInfo, h);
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
inline void GUI::DragonAgeGUISystem::ShowStartMenu()
{
    ShowScene(ScriptConst::GUI_START_MENU);
}

// From src/GUI/0x00610830_GUI_DragonAgeGUISystem_CloseStartMenu.cpp
// FUNCTION: 0x00610830
inline void GUI::DragonAgeGUISystem::CloseStartMenu()
{
    CloseScene(ScriptConst::GUI_START_MENU);
}

// From src/GUI/0x00610840_GUI_DragonAgeGUISystem_ShowLoading.cpp
// FUNCTION: 0x00610840
inline void GUI::DragonAgeGUISystem::ShowLoading()
{
    ShowScene(ScriptConst::GUI_LOADING);
}

// From src/GUI/0x00610850_GUI_DragonAgeGUISystem_CloseLoading.cpp
// FUNCTION: 0x00610850
inline void GUI::DragonAgeGUISystem::CloseLoading()
{
    CloseScene(ScriptConst::GUI_LOADING);
}

// From src/GUI/0x00610860_GUI_DragonAgeGUISystem_ShowConversation.cpp
// FUNCTION: 0x00610860
inline void GUI::DragonAgeGUISystem::ShowConversation()
{
    ShowScene(ScriptConst::GUI_CONVERSATION);
}

// From src/GUI/0x00610870_GUI_DragonAgeGUISystem_CloseConversation.cpp
// FUNCTION: 0x00610870
inline void GUI::DragonAgeGUISystem::CloseConversation()
{
    CloseScene(ScriptConst::GUI_CONVERSATION);
}

// From src/GUI/0x00610880_GUI_DragonAgeGUISystem_ShowSlideshow.cpp
// FUNCTION: 0x00610880
inline void GUI::DragonAgeGUISystem::ShowSlideshow()
{
    ShowScene(ScriptConst::GUI_SLIDESHOW);
}

// From src/GUI/0x00610890_GUI_DragonAgeGUISystem_CloseSlideshow.cpp
// FUNCTION: 0x00610890
inline void GUI::DragonAgeGUISystem::CloseSlideshow()
{
    CloseScene(ScriptConst::GUI_SLIDESHOW);
}

// From src/GUI/0x006108A0_GUI_DragonAgeGUISystem_ShowCutscene.cpp
// FUNCTION: 0x006108A0
inline void GUI::DragonAgeGUISystem::ShowCutscene()
{
    ShowScene(ScriptConst::GUI_CUTSCENE);
}

// From src/GUI/0x006108B0_GUI_DragonAgeGUISystem_CloseCutscene.cpp
// FUNCTION: 0x006108B0
inline void GUI::DragonAgeGUISystem::CloseCutscene()
{
    CloseScene(ScriptConst::GUI_CUTSCENE);
}

// From src/GUI/0x006108C0_GUI_DragonAgeGUISystem_ShowContextMenu.cpp
// FUNCTION: 0x006108C0
inline void GUI::DragonAgeGUISystem::ShowContextMenu()
{
    ShowScene(ScriptConst::GUI_CONTEXT_MENU);
}

// From src/GUI/0x006108D0_GUI_DragonAgeGUISystem_CloseContextMenu.cpp
// FUNCTION: 0x006108D0
inline void GUI::DragonAgeGUISystem::CloseContextMenu()
{
    CloseScene(ScriptConst::GUI_CONTEXT_MENU);
}

// GUI_CONTAINER_INVENTORY (2) is never registered in the constructor, so both
// ShowSceneId2 and CloseSceneId2 are always no-ops; 2 is only the int carried
// by EVENT_TYPE_GUI_OPENED for the inventory's container view.
// From src/GUI/0x006108E0_GUI_DragonAgeGUISystem_ShowSceneId2.cpp
// FUNCTION: 0x006108E0
inline void GUI::DragonAgeGUISystem::ShowSceneId2()
{
    ShowScene(ScriptConst::GUI_CONTAINER_INVENTORY);
}

// See ShowSceneId2 above: GUI_CONTAINER_INVENTORY (2) is never registered, so this is a no-op.
// From src/GUI/0x006108F0_GUI_DragonAgeGUISystem_CloseSceneId2.cpp
// FUNCTION: 0x006108F0
inline void GUI::DragonAgeGUISystem::CloseSceneId2()
{
    CloseScene(ScriptConst::GUI_CONTAINER_INVENTORY);
}

// From src/GUI/0x00610900_GUI_DragonAgeGUISystem_ShowInventory.cpp
// FUNCTION: 0x00610900
inline void GUI::DragonAgeGUISystem::ShowInventory()
{
    ShowScene(ScriptConst::GUI_INVENTORY);
}

// From src/GUI/0x00610910_GUI_DragonAgeGUISystem_CloseInventory.cpp
// FUNCTION: 0x00610910
inline void GUI::DragonAgeGUISystem::CloseInventory()
{
    CloseScene(ScriptConst::GUI_INVENTORY);
}

// From src/GUI/0x00610920_GUI_DragonAgeGUISystem_ShowJournal.cpp
// FUNCTION: 0x00610920
inline void GUI::DragonAgeGUISystem::ShowJournal()
{
    ShowScene(ScriptConst::GUI_JOURNAL);
}

// From src/GUI/0x00610930_GUI_DragonAgeGUISystem_CloseJournal.cpp
// FUNCTION: 0x00610930
inline void GUI::DragonAgeGUISystem::CloseJournal()
{
    CloseScene(ScriptConst::GUI_JOURNAL);
}

// From src/GUI/0x00610940_GUI_DragonAgeGUISystem_ShowSpellsTalents.cpp
// FUNCTION: 0x00610940
inline void GUI::DragonAgeGUISystem::ShowSpellsTalents()
{
    ShowScene(ScriptConst::GUI_SPELLS_TALENTS);
}

// From src/GUI/0x00610950_GUI_DragonAgeGUISystem_CloseSpellsTalents.cpp
// FUNCTION: 0x00610950
inline void GUI::DragonAgeGUISystem::CloseSpellsTalents()
{
    CloseScene(ScriptConst::GUI_SPELLS_TALENTS);
}

// From src/GUI/0x00610960_GUI_DragonAgeGUISystem_ShowSkills.cpp
// FUNCTION: 0x00610960
inline void GUI::DragonAgeGUISystem::ShowSkills()
{
    ShowScene(ScriptConst::GUI_SKILLS);
}

// From src/GUI/0x00610970_GUI_DragonAgeGUISystem_CloseSkills.cpp
// FUNCTION: 0x00610970
inline void GUI::DragonAgeGUISystem::CloseSkills()
{
    CloseScene(ScriptConst::GUI_SKILLS);
}

// From src/GUI/0x00610980_GUI_DragonAgeGUISystem_ShowOptions.cpp
// FUNCTION: 0x00610980
inline void GUI::DragonAgeGUISystem::ShowOptions()
{
    ShowScene(ScriptConst::GUI_OPTIONS);
}

// From src/GUI/0x00610990_GUI_DragonAgeGUISystem_CloseOptions.cpp
// FUNCTION: 0x00610990
inline void GUI::DragonAgeGUISystem::CloseOptions()
{
    CloseScene(ScriptConst::GUI_OPTIONS);
}

// From src/GUI/0x006109A0_GUI_DragonAgeGUISystem_ShowMap.cpp
// FUNCTION: 0x006109A0
inline void GUI::DragonAgeGUISystem::ShowMap()
{
    ShowScene(ScriptConst::GUI_MAP);
}

// From src/GUI/0x006109B0_GUI_DragonAgeGUISystem_CloseMap.cpp
// FUNCTION: 0x006109B0
inline void GUI::DragonAgeGUISystem::CloseMap()
{
    CloseScene(ScriptConst::GUI_MAP);
}

// From src/GUI/0x006109C0_GUI_DragonAgeGUISystem_ShowWorldMap.cpp
// FUNCTION: 0x006109C0
inline void GUI::DragonAgeGUISystem::ShowWorldMap()
{
    ShowScene(ScriptConst::GUI_WORLD_MAP);
}

// From src/GUI/0x006109D0_GUI_DragonAgeGUISystem_CloseWorldMap.cpp
// FUNCTION: 0x006109D0
inline void GUI::DragonAgeGUISystem::CloseWorldMap()
{
    CloseScene(ScriptConst::GUI_WORLD_MAP);
}

// From src/GUI/0x006109E0_GUI_DragonAgeGUISystem_ShowFadeMap.cpp
// FUNCTION: 0x006109E0
inline void GUI::DragonAgeGUISystem::ShowFadeMap()
{
    ShowScene(ScriptConst::GUI_FADE_MAP);
}

// From src/GUI/0x006109F0_GUI_DragonAgeGUISystem_CloseFadeMap.cpp
// FUNCTION: 0x006109F0
inline void __thiscall GUI::DragonAgeGUISystem::CloseFadeMap()
{
    CloseScene(ScriptConst::GUI_FADE_MAP);
}

// From src/GUI/0x00610A00_GUI_DragonAgeGUISystem_ShowCharacterRecord.cpp
// FUNCTION: 0x00610A00
inline void GUI::DragonAgeGUISystem::ShowCharacterRecord()
{
    ShowScene(ScriptConst::GUI_CHARACTER_RECORD);
}

// From src/GUI/0x00610A10_GUI_DragonAgeGUISystem_CloseCharacterRecord.cpp
// FUNCTION: 0x00610A10
inline void GUI::DragonAgeGUISystem::CloseCharacterRecord()
{
    CloseScene(ScriptConst::GUI_CHARACTER_RECORD);
}

// From src/GUI/0x00610A20_GUI_DragonAgeGUISystem_ShowCharGen.cpp
// FUNCTION: 0x00610A20
inline void GUI::DragonAgeGUISystem::ShowCharGen()
{
    ShowScene(ScriptConst::GUI_CHAR_GEN);
}

// From src/GUI/0x00610A30_GUI_DragonAgeGUISystem_CloseCharGen.cpp
// FUNCTION: 0x00610A30
inline void GUI::DragonAgeGUISystem::CloseCharGen()
{
    CloseScene(ScriptConst::GUI_CHAR_GEN);
}

// From src/GUI/0x00610A40_GUI_DragonAgeGUISystem_ShowLevelUp.cpp
// FUNCTION: 0x00610A40
inline void GUI::DragonAgeGUISystem::ShowLevelUp()
{
    ShowScene(ScriptConst::GUI_LEVEL_UP);
}

// From src/GUI/0x00610A50_GUI_DragonAgeGUISystem_CloseLevelUp.cpp
// FUNCTION: 0x00610A50
inline void GUI::DragonAgeGUISystem::CloseLevelUp()
{
    CloseScene(ScriptConst::GUI_LEVEL_UP);
}

// From src/GUI/0x00610A60_GUI_DragonAgeGUISystem_ShowChanters.cpp
// FUNCTION: 0x00610A60
inline void GUI::DragonAgeGUISystem::ShowChanters()
{
    ShowScene(ScriptConst::GUI_CHANTERS);
}

// From src/GUI/0x00610A70_GUI_DragonAgeGUISystem_CloseChanters.cpp
// FUNCTION: 0x00610A70
inline void GUI::DragonAgeGUISystem::CloseChanters()
{
    CloseScene(ScriptConst::GUI_CHANTERS);
}

// From src/GUI/0x00610A80_GUI_DragonAgeGUISystem_ShowDeathScreen.cpp
// FUNCTION: 0x00610A80
inline void GUI::DragonAgeGUISystem::ShowDeathScreen()
{
    ShowScene(ScriptConst::GUI_DEATH_SCREEN);
}

// From src/GUI/0x00610A90_GUI_DragonAgeGUISystem_CloseDeathScreen.cpp
// FUNCTION: 0x00610A90
inline bool GUI::DragonAgeGUISystem::CloseDeathScreen()
{
    return CloseScene(ScriptConst::GUI_DEATH_SCREEN);
}

// From src/GUI/0x00610AA0_GUI_DragonAgeGUISystem_ShowTactics.cpp
// FUNCTION: 0x00610AA0
inline bool GUI::DragonAgeGUISystem::ShowTactics()
{
    return ShowScene(ScriptConst::GUI_TACTICS);
}

// From src/GUI/0x00610AB0_GUI_DragonAgeGUISystem_CloseTactics.cpp
// FUNCTION: 0x00610AB0
inline bool GUI::DragonAgeGUISystem::CloseTactics()
{
    return CloseScene(ScriptConst::GUI_TACTICS);
}

// From src/GUI/0x00610AC0_GUI_DragonAgeGUISystem_ShowPartyPicker.cpp
// FUNCTION: 0x00610AC0
inline bool GUI::DragonAgeGUISystem::ShowPartyPicker()
{
    return ShowScene(ScriptConst::GUI_PARTY_PICKER);
}

// From src/GUI/0x00610AD0_GUI_DragonAgeGUISystem_ClosePartyPicker.cpp
// FUNCTION: 0x00610AD0
inline bool GUI::DragonAgeGUISystem::ClosePartyPicker()
{
    return CloseScene(ScriptConst::GUI_PARTY_PICKER);
}

// From src/GUI/0x00610B10_GUI_DragonAgeGUISystem_GetClassInfo.cpp
// FUNCTION: 0x00610B10
inline Messages::ClassInfo *GUI::DragonAgeGUISystem::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00610B50_GUI_DragonAgeGUISystem_GetShowBookBack.cpp
// FUNCTION: 0x00610B50
inline bool GUI::DragonAgeGUISystem::GetShowBookBack()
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

// From
// src/GUI/0x00613820_GUI_DragonAgeGUISystem_RegisterHandler_DisplayLastFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x00613820;

template <> inline Handler_0x00613820::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const DisplayLastFullScreenGUIMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// From
// src/GUI/0x006138D0_GUI_DragonAgeGUISystem_RegisterHandler_CycleFullScreenGUIRightMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, CycleFullScreenGUIRightMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x006138D0;

template <> inline Handler_0x006138D0::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const CycleFullScreenGUIRightMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// From
// src/GUI/0x00613980_GUI_DragonAgeGUISystem_RegisterHandler_CycleFullScreenGUILeftMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, CycleFullScreenGUILeftMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x00613980;

template <> inline Handler_0x00613980::MemberFunctionMessageHandler()
{
    SetHandlerFn(static_cast<bool (GUI::DragonAgeGUISystem::*)(const CycleFullScreenGUILeftMessage &)>(
        &GUI::DragonAgeGUISystem::HandleMessage));
}

// From
// src/GUI/0x00611600_GUI_DragonAgeGUISystem_RegisterHandler_PushGUIScreenMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, PushGUIScreenMessage,
                                                        &GUI::DragonAgeGUISystem::HandleMessage>
    Handler_0x00611600;

template <> inline Handler_0x00611600::MemberFunctionMessageHandler()
{
    *(bool(GUI::DragonAgeGUISystem::**)(const PushGUIScreenMessage &)) & handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage;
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::PushGUIScreenMessage &message)
{
    int sceneId = SceneIdByName(message.name);
    if (sceneId != InvalidSceneId)
    {
        ShowAndPushScene(sceneId);
        return true;
    }
    return false;
}

// FUNCTION: 0x00610D50
void GUI::DragonAgeGUISystem::UpdateSharedMapCreatures(int sceneId, void *creatureVector, float dt)
{
    ECBase::ECDynArray<unsigned int> &creatures = *static_cast<ECBase::ECDynArray<unsigned int> *>(creatureVector);
    static ECBase::ECDynArray<unsigned int> s_creatureIds(0);
    static ECBase::ECDynArray<float> s_creaturePositions(0);
    static ECBase::ECDynArray<unsigned int> s_creatureFlags(0);
    if (sceneId == 42 && !attr148.Get())
        return;
    GUIScene *scene = Scene(sceneId);
    if (!scene)
        return;
    GuiMovie *movie = scaleformManager->FindMovie(*scene->filename.GetValueAddress());
    if (!movie)
        return;
    float &timer = field158;
    double delta = dt;
    _ReadWriteBarrier();
    timer = (float)(delta + timer);
    if (!(timer >= 0.06666667014360428f) && sceneId == 42)
        return;
    unsigned int n = creatures.size();
    unsigned int count = n + 1;
    if (s_creatureIds.size() < count)
    {
        s_creatureIds.resize(count);
        s_creaturePositions.resize(count * 3);
        s_creatureFlags.resize(count);
    }
    float y = GameModeExplore::s_cameraPivotPositionY.Get();
    Math::Vector4f center;
    MapOutput centerOut = {&center.x};
    WorldToMapPosition(this, centerOut, GameModeExplore::s_cameraPivotPositionX.Get(), y);
    s_creatureIds[0] = 0;
    s_creaturePositions[0] = center.x;
    s_creaturePositions[1] = center.y;
    float orientation = GameModeExplore::s_cameraOrientationY.Get();
    s_creaturePositions[2] = orientation;
    s_creatureFlags[0] = 0;
    if (n > 0)
    {
        unsigned int i = 0;
        do
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(creatures[i]);
            if (c)
            {
                float *p = static_cast<float *>(c->UpdateMapIconPosition(timer));
                Math::Vector4f pos, out;
                MapOutput posOut = {&pos.x};
                WorldToMapPosition(this, posOut, p[0], p[1]);
                float radius = sceneId == 42 ? 73.0f : 0.0f;
                bool inside = true;
                float *q = ClampToMapRadius(&out.x, pos.x, pos.y, center.x, center.y, radius, &inside);
                pos.v = *reinterpret_cast<const __m128 *>(q);
                unsigned int id = c->CGameObject_data.Get();
                s_creatureIds[i + 1] = id;
                s_creaturePositions[(i + 1) * 3] = pos.x;
                s_creaturePositions[(i + 1) * 3 + 1] = pos.y;
                s_creaturePositions[(i + 1) * 3 + 2] = pos.z;
                s_creatureFlags[i + 1] = c->GetMinimapFlags();
                if (inside)
                    s_creatureFlags[i + 1] += 16;
            }
            ++i;
        } while (i < n);
    }
    movie->GetMovieView()->SetVariableArraySize("SharedLibrary.SharedMap.BatchCreatureIDs", count, GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArraySize("SharedLibrary.SharedMap.BatchCreaturePositionsOrientations", count * 3,
                                                GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArraySize("SharedLibrary.SharedMap.BatchCreatureFlags", count,
                                                GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "SharedLibrary.SharedMap.BatchCreatureIDs", 0,
                                            s_creatureIds.GetData(), count, GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float,
                                            "SharedLibrary.SharedMap.BatchCreaturePositionsOrientations", 0,
                                            s_creaturePositions.GetData(), count * 3, GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "SharedLibrary.SharedMap.BatchCreatureFlags", 0,
                                            s_creatureFlags.GetData(), count, GFxMovie::SV_Sticky);
    if (sceneId == 42)
        movie->Invoke("MiniMap.Instance.UpdateMinimap", 0, 0, 0);
    timer = 0;
}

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
    if ((PushGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PushGUIScreenMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PushGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &PushGUIScreenMessage::s_classInfo, h);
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::DisplayLastFullScreenGUIMessage &message_)
{
    int message = (int)&message_;
    g_clientExoApp->SetGameMode(ScriptConst::GM_GUI, 0, 0);
    ShowOnlyFullScreen(lastRingFullScreen);
    return true;
}

// From
// src/GUI/0x006117B0_GUI_DragonAgeGUISystem_HandleMessage_CycleFullScreenGUILeftMessage.cpp
// FUNCTION: 0x006117B0
bool GUI::DragonAgeGUISystem::HandleMessage(const ::CycleFullScreenGUILeftMessage &message)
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
bool GUI::DragonAgeGUISystem::HandleMessage(const ::CycleFullScreenGUIRightMessage &message)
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

// FUNCTION: 0x00613820
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage()
{
    Handler_0x00613820 *h = new Handler_0x00613820;
    if ((DisplayLastFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        DisplayLastFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayLastFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &DisplayLastFullScreenGUIMessage::s_classInfo, h);
}

// FUNCTION: 0x006138D0
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUIRightMessage()
{
    Handler_0x006138D0 *h = new Handler_0x006138D0;
    if ((CycleFullScreenGUIRightMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUIRightMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUIRightMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &CycleFullScreenGUIRightMessage::s_classInfo,
                                                        h);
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
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &CycleFullScreenGUILeftMessage::s_classInfo, h);
}

// FUNCTION: 0x00613A30
Messages::BindingTextRegistry *Messages::GetBindingTextRegistry()
{
    static BindingTextRegistry s_registry;
    return &s_registry;
}

namespace Messages
{
// "Receiver.Path MessageName args": the receiver the token path names and the
// message the rest of the text builds.
PostedMessage FromCallbackText(const ECBase::ECString &text);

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
void GUI::DragonAgeGUISystem::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GUISystem::RegisterClass();
        DragonAgeGUISystem::RegisterMessageHandlers();
    }
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool GUI::DragonAgeGUISystem::HandleMessage(const ::GUI::GoToForumsMessage &)
{
    return false;
}

MapWithDescriptor DAT_00c33848((LocString()));

MapWithDescriptor DAT_00c33880((LocString()));

MapWithDescriptor DAT_00c338b8((LocString()));

MapWithDescriptor DAT_00c338f0((LocString()));

// FUNCTION: 0x00AD04A0 `dynamic initializer for 'DAT_00c33848''

// FUNCTION: 0x00AD04D0 `dynamic initializer for 'DAT_00c33880''

// FUNCTION: 0x00AD0500 `dynamic initializer for 'DAT_00c338b8''

// FUNCTION: 0x00AD0530 `dynamic initializer for 'DAT_00c338f0''

// FUNCTION: 0x00AD67D0 `dynamic atexit destructor for 'DAT_00c33848''

// FUNCTION: 0x00AD67E0 `dynamic atexit destructor for 'DAT_00c33880''

// FUNCTION: 0x00AD67F0 `dynamic atexit destructor for 'DAT_00c338b8''

// FUNCTION: 0x00AD6800 `dynamic atexit destructor for 'DAT_00c338f0''

// FUNCTION: 0x0060C020 SmartData::Attribute<GUI::DragData *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x0060C060 SmartData::Attribute<GUI::DragData *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x0060C110 SmartData::Attribute<unsigned int,ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0060C150
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::FindMember(unsigned int token)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        return static_cast<SmartData::IAttribute &>(*object).CallVirtualSlot0(token);
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x0060C180 SmartData::Attribute<unsigned int,ObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0060C1E0
template <> bool SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::HasMember(unsigned int key)
{
    unsigned int id = Get();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
        return static_cast<IAttribute *>(object)->HasMember(key);
    return false;
}

// FUNCTION: 0x0060C210
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::AddMember(unsigned int id, void *member)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        static_cast<SmartObject *>(object)->AddMember(id, static_cast<void *const volatile &>(member));
    }
    NotifyObservers();
}

// FUNCTION: 0x0060C250
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::RemoveMember(unsigned int key)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        static_cast<SmartData::SmartObject *>(object)->RemoveMember(static_cast<const volatile unsigned int &>(key));
    }
    NotifyObservers();
}

// FUNCTION: 0x0060C290
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::SetMemberName(void *name, unsigned int key)
{
    unsigned int id = *GetValueAddress();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object)
    {
        SmartData::SmartObject *members = object;
        members->SetMemberName(name, key);
    }
}

// FUNCTION: 0x0060C2C0
template <> unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberId(void *name)
{
    CCObject *object = g_clientExoApp->GetObjectById(Get());
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x0060C2F0
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberName(unsigned int key)
{
    CCObject *object = g_clientExoApp->GetObjectById(Get());
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberName(key);
    }
    return &g_emptyString;
}

// FUNCTION: 0x0060C320
template <> int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberCount()
{
    unsigned int id = this->value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x0060C340
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::CreateMemberIterator()
{
    unsigned int id = this->value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return object->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0060C360
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetOwner()
{
    unsigned int id = value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return static_cast<IAttribute *>(object)->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x00611A20 Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>

Messages::Message *Messages::BindingTextRegistry::CreateByHash(unsigned int hash)
{
    BindingTextEntries::iterator it = entries.find(hash);
    if (it != entries.end())
    {
        return it->second.create();
    }
    return 0;
}

// FUNCTION: 0x0060FC50 SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0060FCD0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
    ECBase::ECDynArray<GUI::HighlightInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0060FD50 SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x0060FD70 SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0060FDA0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetValue()
{
    unsigned int i = (unsigned int)index;
    ECBase::ECDynArray<GUI::HighlightInfo *> *a = view;
    GUI::HighlightInfo **p;
    p = a->GetOrDefault(i);
    GUI::HighlightInfo *v = *p;
    if (v != 0)
        return (char *)v + 0x1c;
    return 0;
}

// FUNCTION: 0x00610100 SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006BFAE0 SmartData::Attribute<GUI::DragData *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto
// FUNCTION: 0x006FDEE0 SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText
// FUNCTION: 0x00726AC0 SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
} // namespace SmartData

template <> ECBase::ECString SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetText()
{
    ECBase::ECString result;
    unsigned int value = Get();
    ::FormatUIntToWString(&value, &result);
    return result;
}

// FUNCTION: 0x00606F30 Messages::BindingTextEntry::~BindingTextEntry
// FUNCTION: 0x0060F0D0 ECBase::ECDynArray<int >::Back
// FUNCTION: 0x00611960 MessageFactoryRegistry::RegisterText<GUI::InvokeCallbackMessage>
// FUNCTION: 0x00611A20 Messages::BindingTextRegistry::RegisterBindingText<GUI::InvokeCallbackMessage>
// FUNCTION: 0x00611AE0 MessageFactoryRegistry::RegisterText<GUI::ShowInventoryGUIMessage>
// FUNCTION: 0x00611BA0 MessageFactoryRegistry::RegisterText<GUI::HideInventoryGUIMessage>
// FUNCTION: 0x00611C60 MessageFactoryRegistry::RegisterText<GUI::ShowJournalGUIMessage>
// FUNCTION: 0x00611D20 MessageFactoryRegistry::RegisterText<GUI::HideJournalGUIMessage>
// FUNCTION: 0x00611DE0 MessageFactoryRegistry::RegisterText<GUI::ShowConversationGUIMessage>
// FUNCTION: 0x00611EA0 MessageFactoryRegistry::RegisterText<GUI::HideConversationGUIMessage>
// FUNCTION: 0x00611F60 MessageFactoryRegistry::RegisterText<GUI::ShowCharGenGUIMessage>
// FUNCTION: 0x00612020 MessageFactoryRegistry::RegisterText<GUI::HideCharGenGUIMessage>
// FUNCTION: 0x006120E0 MessageFactoryRegistry::RegisterText<ShowCraftingGUIMessage>
// FUNCTION: 0x006121A0 MessageFactoryRegistry::RegisterText<HideCraftingGUIMessage>
// FUNCTION: 0x00612260 MessageFactoryRegistry::RegisterText<GUI::ShowContainerGUIMessage>
// FUNCTION: 0x00612320 MessageFactoryRegistry::RegisterText<GUI::HideContainerGUIMessage>
// FUNCTION: 0x006123E0 MessageFactoryRegistry::RegisterText<GUI::UpdateFloatyLayerStageSizeMessage>
// FUNCTION: 0x006124A0 MessageFactoryRegistry::RegisterText<GUI::GoToQuestMessage>
// FUNCTION: 0x00612560 MessageFactoryRegistry::RegisterText<GUI::GoToCodexMessage>
// FUNCTION: 0x00612620 MessageFactoryRegistry::RegisterText<GUI::GoToJournalPRCTabMessage>
// FUNCTION: 0x006126E0 MessageFactoryRegistry::RegisterText<GUI::GoToItemMessage>
// FUNCTION: 0x006127A0 MessageFactoryRegistry::RegisterText<GUI::GoToLevelUpMessage>
// FUNCTION: 0x00612860 MessageFactoryRegistry::RegisterText<GUI::GoToGuiWithFollowerMessage>
// FUNCTION: 0x00612920 MessageFactoryRegistry::RegisterText<GUI::GoToStoreMessage>
// FUNCTION: 0x006129E0 MessageFactoryRegistry::RegisterText<GUI::GoToForumsMessage>
// FUNCTION: 0x00612AA0 MessageFactoryRegistry::RegisterText<GUI::GoToOnlineProfileMessage>
// FUNCTION: 0x00612B60 MessageFactoryRegistry::RegisterText<GUI::GoToForgotPasswordMessage>
// FUNCTION: 0x00612C20 MessageFactoryRegistry::RegisterText<GUI::ShowDialogBoxMessage>
// FUNCTION: 0x00612CE0 MessageFactoryRegistry::RegisterText<GUI::ShowItemSplitDialogMessage>
// FUNCTION: 0x00612DA0 MessageFactoryRegistry::RegisterText<RotatePaperdollLeftMessage>
// FUNCTION: 0x00612E60 MessageFactoryRegistry::RegisterText<RotatePaperdollRightMessage>
// FUNCTION: 0x00612F20 MessageFactoryRegistry::RegisterText<RotatePaperdollCameraMessage>
// FUNCTION: 0x00612FE0 MessageFactoryRegistry::RegisterText<UpdatePortraitMessage>
// FUNCTION: 0x006130A0 MessageFactoryRegistry::RegisterText<RepairItemMessage>
// FUNCTION: 0x00613160 MessageFactoryRegistry::RegisterText<AttachRuneToItemMessage>
// FUNCTION: 0x00613220 MessageFactoryRegistry::RegisterText<DetachRuneFromItemMessage>
// FUNCTION: 0x006132E0 MessageFactoryRegistry::RegisterText<SetSoundSetMessage>
// FUNCTION: 0x006133A0 MessageFactoryRegistry::RegisterText<GUI::TestSoundSetMessage>
// FUNCTION: 0x00613460 MessageFactoryRegistry::RegisterText<PlaySoundSetEntryMessage>
// FUNCTION: 0x00613520 MessageFactoryRegistry::RegisterText<GUI::StartDraggingMessage>
// FUNCTION: 0x006135E0 MessageFactoryRegistry::RegisterText<GUI::StopDraggingMessage>
// FUNCTION: 0x006136A0 MessageFactoryRegistry::RegisterText<GUI::DialogBoxClosedMessage>
// FUNCTION: 0x00613760 MessageFactoryRegistry::RegisterText<GUI::ForceInventoryRefreshMessage>
// FUNCTION: 0x00606F30 Messages::BindingTextEntry::~BindingTextEntry
