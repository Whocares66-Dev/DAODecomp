#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
// Isolate the handler-only GUI receiver declarations from registration state.
#define GUI HandlerGUI
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUI
#include "Messages/Private/MessageHandler.h"
#include "AddInStatusMessage.h"

// This legacy registry header provides its own standard-library and Messages
// declarations. Keep that API in a separate scope to avoid name collisions.
namespace RegistryAPI {
#include "MessageRegistry.h"
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUIContentManager : public Messages::MessageReceiver, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    bool HandleMessage_AddInStatusMessage(const AddInStatusMessage& message);
    void RegisterHandler_AddInStatusMessage();
};
}

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo AddInStatusMessage::s_classInfo;
unsigned int AddInStatusMessage::GetType::s_guard;

Messages::ClassInfo GUI::GUIContentManager::s_classInfo;
unsigned int GUI::GUIContentManager::GetClassInfo::s_guard;

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUIContentManager, AddInStatusMessage,
    &GUI::GUIContentManager::HandleMessage_AddInStatusMessage>::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUIContentManager::*HandlerFn)(const AddInStatusMessage&);
    *(HandlerFn*)&handlerFn = &GUI::GUIContentManager::HandleMessage_AddInStatusMessage;
}
} }

// FUNCTION: 0x00723CA0
void GUI::GUIContentManager::RegisterHandler_AddInStatusMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIContentManager,
        AddInStatusMessage, &GUI::GUIContentManager::HandleMessage_AddInStatusMessage> Handler;
    Handler* h = new Handler;
    if ((AddInStatusMessage::GetType::s_guard & 1) == 0) {
        AddInStatusMessage::GetType::s_guard = AddInStatusMessage::GetType::s_guard | 1;
        AddInStatusMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::GUIContentManager::GetClassInfo::s_guard & 1) == 0) {
        GUI::GUIContentManager::GetClassInfo::s_guard = GUI::GUIContentManager::GetClassInfo::s_guard | 1;
        GUI::GUIContentManager::s_classInfo.parent =
            (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    RegistryAPI::MessageRegistry* self = (RegistryAPI::MessageRegistry*)this;
    self->Register((unsigned int*)&GUI::GUIContentManager::s_classInfo,
        (unsigned int*)&AddInStatusMessage::s_classInfo, (unsigned int)h);
}






