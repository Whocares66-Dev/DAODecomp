// Candidate for 0x0061E470 GUI::GUILogin::RegisterHandler_ViewTOSMessage.

// The registry's legacy sender shares its name with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "ViewTOSMessage.h"
// The registration entry point extends the shared receiver's callback declarations.
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};

// The shared receiver declaration provides the callbacks used by the handler.
class GUILogin : public GUILoginCallbacks {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_ViewTOSMessage(const ViewTOSMessage& message);
    void RegisterHandler_ViewTOSMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, ViewTOSMessage,
    &GUI::GUILogin::HandleMessage_ViewTOSMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const ViewTOSMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUILogin::HandleMessage_ViewTOSMessage;
}

void* operator_new(unsigned int size);

// FUNCTION: 0x0061E470
void GUI::GUILogin::RegisterHandler_ViewTOSMessage() {
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(ViewTOSMessage::GetType::s_guard & 1)) {
        ViewTOSMessage::GetType::s_guard |= 1;
        ViewTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUILogin::GetClassInfo::s_guard & 1)) {
        GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&ViewTOSMessage::s_classInfo, (unsigned int)h);
}
