#include <string.h>
#include "SelectedGUICharacterChangedMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class MultiBaseStandIn {};
}

// Extend the receiver declaration with this translation unit's registration members.
#define GUIInventory GUIInventory : public GUIScene, public MultiBaseStandIn
#define HandleMessage(arg) HandleMessage(arg); \
    __if_exists(MultiBaseStandIn) { __if_not_exists(s_classInfo) { \
        bool HandleMessage_SelectedGUICharacterChangedMessage(const SelectedGUICharacterChangedMessage&); \
        void RegisterHandler_SelectedGUICharacterChangedMessage(); \
        static Messages::ClassInfo s_classInfo; \
        struct GetClassInfo { static unsigned s_guard; }; } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef GUIInventory

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SelectedGUICharacterChangedMessage,
    &GUI::GUIInventory::HandleMessage> InventoryHandler;
template<> inline InventoryHandler::MemberFunctionMessageHandler()
{
    bool (GUI::GUIInventory::*callback)(const SelectedGUICharacterChangedMessage&) = &GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage;
    memcpy(&handlerFn, &callback, sizeof(callback));
}
// FUNCTION: 0x00731F30
void GUI::GUIInventory::RegisterHandler_SelectedGUICharacterChangedMessage()
{
    InventoryHandler* h = new InventoryHandler();
    if ((SelectedGUICharacterChangedMessage::GetType::s_guard & 1) == 0) {
        SelectedGUICharacterChangedMessage::GetType::s_guard |= 1;
        SelectedGUICharacterChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUIInventory::GetClassInfo::s_guard & 1) == 0) {
        GUIInventory::GetClassInfo::s_guard |= 1;
        GUIInventory::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register((unsigned int*)&s_classInfo, (unsigned int*)&SelectedGUICharacterChangedMessage::s_classInfo, (unsigned int)h);
}




