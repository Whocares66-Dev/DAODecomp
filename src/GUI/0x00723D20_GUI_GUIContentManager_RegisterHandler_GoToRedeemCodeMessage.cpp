#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "GoToRedeemCodeMessage.h"
// Isolate the registry header's legacy sender and container declarations.
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
// Import the callback template without replacing the receiver's two-base layout.
#define GUIContentManager GUIContentManagerCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIContentManager
#include "Messages/Private/MessageHandler.h"

struct ClassNode {
    int unk0;
    void* parent;
};
namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUIContentManager : public Messages::MessageReceiver, public Messages::Observer {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo { static int s_guard; };
    bool HandleMessage_GoToRedeemCodeMessage(const GoToRedeemCodeMessage& msg);
    void RegisterHandler_GoToRedeemCodeMessage();
};
}

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo GoToRedeemCodeMessage::s_classInfo;
ClassNode GUI::GUIContentManager::s_classInfo;
unsigned int GoToRedeemCodeMessage::GetType::s_guard;
int GUI::GUIContentManager::GetClassInfo::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
    &GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*HandlerFn)(const GoToRedeemCodeMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage;
}
} }

// FUNCTION: 0x00723D20
void GUI::GUIContentManager::RegisterHandler_GoToRedeemCodeMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, GoToRedeemCodeMessage,
        &GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage> Handler;
    void* h = new Handler;
    if ((GoToRedeemCodeMessage::GetType::s_guard & 1) == 0) {
        GoToRedeemCodeMessage::GetType::s_guard = GoToRedeemCodeMessage::GetType::s_guard | 1;
        GoToRedeemCodeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIContentManager::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIContentManager::GetClassInfo::s_guard = GUI::GUIContentManager::GetClassInfo::s_guard | 1;
        GUI::GUIContentManager::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    MessageRegistry* self = (MessageRegistry*)this;
    self->Register(reinterpret_cast<unsigned int*>(&GUI::GUIContentManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&GoToRedeemCodeMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
