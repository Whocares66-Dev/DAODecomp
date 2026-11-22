#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "AddInEnableMessage.h"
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
    bool HandleMessage_AddInEnableMessage(const AddInEnableMessage& msg);
    void RegisterHandler_AddInEnableMessage();
};
}

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo AddInEnableMessage::s_classInfo;
ClassNode GUI::GUIContentManager::s_classInfo;
unsigned int AddInEnableMessage::GetType::s_guard;
int GUI::GUIContentManager::GetClassInfo::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
    &GUI::GUIContentManager::HandleMessage_AddInEnableMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*HandlerFn)(const AddInEnableMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInEnableMessage;
}
} }

// FUNCTION: 0x00723BA0
void GUI::GUIContentManager::RegisterHandler_AddInEnableMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInEnableMessage,
        &GUI::GUIContentManager::HandleMessage_AddInEnableMessage> Handler;
    void* h = new Handler;
    if ((AddInEnableMessage::GetType::s_guard & 1) == 0) {
        AddInEnableMessage::GetType::s_guard = AddInEnableMessage::GetType::s_guard | 1;
        AddInEnableMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIContentManager::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIContentManager::GetClassInfo::s_guard = GUI::GUIContentManager::GetClassInfo::s_guard | 1;
        GUI::GUIContentManager::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    MessageRegistry* self = (MessageRegistry*)this;
    self->Register(reinterpret_cast<unsigned int*>(&GUI::GUIContentManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&AddInEnableMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
