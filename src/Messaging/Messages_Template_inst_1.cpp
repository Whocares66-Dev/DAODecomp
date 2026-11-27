#include "GUI/InvokeCallbackMessage.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GUI/ShowInventoryGUIMessage.h"
#include "GUI/HideInventoryGUIMessage.h"
#include "ECBase/ECString.h"
#include "GUI/ShowJournalGUIMessage.h"
#include "MessageRegistry.h"
#include "StdWString.h"
#include "GUI/HideJournalGUIMessage.h"
#include "GUI/ShowConversationGUIMessage.h"
#include "GUI/HideConversationGUIMessage.h"
#include "GUI/ShowCharGenGUIMessage.h"
#include "GUI/HideCharGenGUIMessage.h"
#include "HideCraftingGUIMessage.h"
#include "GUI/ShowContainerGUIMessage.h"
#include "GUI/HideContainerGUIMessage.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"
#include "GUI/GoToQuestMessage.h"
#include "GUI/GoToCodexMessage.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "GUI/GoToItemMessage.h"
#include "GUI/GoToLevelUpMessage.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#include "GUI/GoToStoreMessage.h"
#include "GUI/GoToForumsMessage.h"
#include "GUI/GoToOnlineProfileMessage.h"
#include "GUI/GoToForgotPasswordMessage.h"
#include "GUI/ShowDialogBoxMessage.h"
#include "GUI/ShowItemSplitDialogMessage.h"
#include "GUI/TestSoundSetMessage.h"
#include "GUI/StartDraggingMessage.h"
#include "GUI/StopDraggingMessage.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "GUI/ForceInventoryRefreshMessage.h"

// From src/Messaging/0x00611960_Messages_RegisterText.cpp
// FUNCTION: 0x00611960 MessageFactoryRegistry::RegisterText<GUI::InvokeCallbackMessage>
template void MessageFactoryRegistry::RegisterText<GUI::InvokeCallbackMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611AE0_Messages_RegisterText.cpp
// FUNCTION: 0x00611AE0 MessageFactoryRegistry::RegisterText<GUI::ShowInventoryGUIMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::ShowInventoryGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611BA0_Messages_RegisterText.cpp
// FUNCTION: 0x00611BA0 MessageFactoryRegistry::RegisterText<GUI::HideInventoryGUIMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::HideInventoryGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611C60_Messages_RegisterText.cpp
// FUNCTION: 0x00611C60 MessageFactoryRegistry::RegisterText<GUI::ShowJournalGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowJournalGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611D20_Messages_RegisterText.cpp
// FUNCTION: 0x00611D20 MessageFactoryRegistry::RegisterText<GUI::HideJournalGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideJournalGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611DE0_Messages_RegisterText.cpp
// FUNCTION: 0x00611DE0 MessageFactoryRegistry::RegisterText<GUI::ShowConversationGUIMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::ShowConversationGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611EA0_Messages_RegisterText.cpp
// FUNCTION: 0x00611EA0 MessageFactoryRegistry::RegisterText<GUI::HideConversationGUIMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::HideConversationGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00611F60_Messages_RegisterText.cpp
// FUNCTION: 0x00611F60 MessageFactoryRegistry::RegisterText<GUI::ShowCharGenGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowCharGenGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612020_Messages_RegisterText.cpp
// FUNCTION: 0x00612020 MessageFactoryRegistry::RegisterText<GUI::HideCharGenGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::HideCharGenGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006120E0_Messages_RegisterText.cpp
namespace GUI {
class ShowCraftingGUIMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x006120E0 MessageFactoryRegistry::RegisterText<GUI::ShowCraftingGUIMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowCraftingGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006121A0_Messages_RegisterText.cpp
// FUNCTION: 0x006121A0 MessageFactoryRegistry::RegisterText<HideCraftingGUIMessage>
template void MessageFactoryRegistry::RegisterText<HideCraftingGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612260_Messages_RegisterText.cpp
// FUNCTION: 0x00612260 MessageFactoryRegistry::RegisterText<GUI::ShowContainerGUIMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::ShowContainerGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612320_Messages_RegisterText.cpp
// FUNCTION: 0x00612320 MessageFactoryRegistry::RegisterText<GUI::HideContainerGUIMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::HideContainerGUIMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006123E0_Messages_RegisterText.cpp
// FUNCTION: 0x006123E0 MessageFactoryRegistry::RegisterText<GUI::UpdateFloatyLayerStageSizeMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::UpdateFloatyLayerStageSizeMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006124A0_Messages_RegisterText.cpp
// FUNCTION: 0x006124A0 MessageFactoryRegistry::RegisterText<GUI::GoToQuestMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToQuestMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612560_Messages_RegisterText.cpp
// FUNCTION: 0x00612560 MessageFactoryRegistry::RegisterText<GUI::GoToCodexMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToCodexMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612620_Messages_RegisterText.cpp
// FUNCTION: 0x00612620 MessageFactoryRegistry::RegisterText<GUI::GoToJournalPRCTabMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::GoToJournalPRCTabMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006126E0_Messages_RegisterText.cpp
// FUNCTION: 0x006126E0 MessageFactoryRegistry::RegisterText<GUI::GoToItemMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006127A0_Messages_RegisterText.cpp
// FUNCTION: 0x006127A0 MessageFactoryRegistry::RegisterText<GUI::GoToLevelUpMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToLevelUpMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612860_Messages_RegisterText.cpp
// FUNCTION: 0x00612860 MessageFactoryRegistry::RegisterText<GUI::GoToGuiWithFollowerMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::GoToGuiWithFollowerMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612920_Messages_RegisterText.cpp
// FUNCTION: 0x00612920 MessageFactoryRegistry::RegisterText<GUI::GoToStoreMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToStoreMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006129E0_Messages_RegisterText.cpp
// FUNCTION: 0x006129E0 MessageFactoryRegistry::RegisterText<GUI::GoToForumsMessage>
template void MessageFactoryRegistry::RegisterText<GUI::GoToForumsMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612AA0_Messages_RegisterText.cpp
// FUNCTION: 0x00612AA0 MessageFactoryRegistry::RegisterText<GUI::GoToOnlineProfileMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::GoToOnlineProfileMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612B60_Messages_RegisterText.cpp
// FUNCTION: 0x00612B60 MessageFactoryRegistry::RegisterText<GUI::GoToForgotPasswordMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::GoToForgotPasswordMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612C20_Messages_RegisterText.cpp
// FUNCTION: 0x00612C20 MessageFactoryRegistry::RegisterText<GUI::ShowDialogBoxMessage>
template void MessageFactoryRegistry::RegisterText<GUI::ShowDialogBoxMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612CE0_Messages_RegisterText.cpp
// FUNCTION: 0x00612CE0 MessageFactoryRegistry::RegisterText<GUI::ShowItemSplitDialogMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::ShowItemSplitDialogMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612DA0_Messages_RegisterText.cpp
namespace GUI {
class RotatePaperdollLeftMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00612DA0 MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollLeftMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollLeftMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612E60_Messages_RegisterText.cpp
namespace GUI {
class RotatePaperdollRightMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00612E60 MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollRightMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollRightMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612F20_Messages_RegisterText.cpp
namespace GUI {
class RotatePaperdollCameraMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00612F20 MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollCameraMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::RotatePaperdollCameraMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00612FE0_Messages_RegisterText.cpp
namespace GUI {
class UpdatePortraitMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00612FE0 MessageFactoryRegistry::RegisterText<GUI::UpdatePortraitMessage>
template void MessageFactoryRegistry::RegisterText<GUI::UpdatePortraitMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006130A0_Messages_RegisterText.cpp
namespace GUI {
class RepairItemMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x006130A0 MessageFactoryRegistry::RegisterText<GUI::RepairItemMessage>
template void MessageFactoryRegistry::RegisterText<GUI::RepairItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00613160_Messages_RegisterText.cpp
namespace GUI {
class AttachRuneToItemMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00613160 MessageFactoryRegistry::RegisterText<GUI::AttachRuneToItemMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::AttachRuneToItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00613220_Messages_RegisterText.cpp
namespace GUI {
class DetachRuneFromItemMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00613220 MessageFactoryRegistry::RegisterText<GUI::DetachRuneFromItemMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::DetachRuneFromItemMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006132E0_Messages_RegisterText.cpp
namespace GUI {
class SetSoundSetMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x006132E0 MessageFactoryRegistry::RegisterText<GUI::SetSoundSetMessage>
template void MessageFactoryRegistry::RegisterText<GUI::SetSoundSetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006133A0_Messages_RegisterText.cpp
// FUNCTION: 0x006133A0 MessageFactoryRegistry::RegisterText<GUI::TestSoundSetMessage>
template void MessageFactoryRegistry::RegisterText<GUI::TestSoundSetMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00613460_Messages_RegisterText.cpp
namespace GUI {
class PlaySoundSetEntryMessage {
public:
  static void *Create();
};
} // namespace GUI

// FUNCTION: 0x00613460 MessageFactoryRegistry::RegisterText<GUI::PlaySoundSetEntryMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::PlaySoundSetEntryMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00613520_Messages_RegisterText.cpp
// FUNCTION: 0x00613520 MessageFactoryRegistry::RegisterText<GUI::StartDraggingMessage>
template void MessageFactoryRegistry::RegisterText<GUI::StartDraggingMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006135E0_Messages_RegisterText.cpp
// FUNCTION: 0x006135E0 MessageFactoryRegistry::RegisterText<GUI::StopDraggingMessage>
template void MessageFactoryRegistry::RegisterText<GUI::StopDraggingMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x006136A0_Messages_RegisterText.cpp
// FUNCTION: 0x006136A0 MessageFactoryRegistry::RegisterText<GUI::DialogBoxClosedMessage>
template void MessageFactoryRegistry::RegisterText<GUI::DialogBoxClosedMessage>(
    const ECBase::ECString &name);

// From src/Messaging/0x00613760_Messages_RegisterText.cpp
// FUNCTION: 0x00613760 MessageFactoryRegistry::RegisterText<GUI::ForceInventoryRefreshMessage>
template void
MessageFactoryRegistry::RegisterText<GUI::ForceInventoryRefreshMessage>(
    const ECBase::ECString &name);
