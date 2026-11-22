#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "AddInDisableMessage.h"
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
    bool HandleMessage_AddInDisableMessage(const AddInDisableMessage& msg);
    void RegisterHandler_AddInDisableMessage();
};
}

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo AddInDisableMessage::s_classInfo;
ClassNode GUI::GUIContentManager::s_classInfo;
unsigned int AddInDisableMessage::GetType::s_guard;
int GUI::GUIContentManager::GetClassInfo::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
    &GUI::GUIContentManager::HandleMessage_AddInDisableMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIContentManager::*HandlerFn)(const AddInDisableMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUIContentManager::HandleMessage_AddInDisableMessage;
}
} }

// FUNCTION: 0x00723C20
void GUI::GUIContentManager::RegisterHandler_AddInDisableMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager, AddInDisableMessage,
        &GUI::GUIContentManager::HandleMessage_AddInDisableMessage> Handler;
    void* h = new Handler;
    if ((AddInDisableMessage::GetType::s_guard & 1) == 0) {
        AddInDisableMessage::GetType::s_guard = AddInDisableMessage::GetType::s_guard | 1;
        AddInDisableMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIContentManager::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIContentManager::GetClassInfo::s_guard = GUI::GUIContentManager::GetClassInfo::s_guard | 1;
        GUI::GUIContentManager::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    MessageRegistry* self = (MessageRegistry*)this;
    self->Register(reinterpret_cast<unsigned int*>(&GUI::GUIContentManager::s_classInfo),
        reinterpret_cast<unsigned int*>(&AddInDisableMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
