// Candidate for 0x0061BCB0 GUI::GUILogin::RegisterHandler_SetForwardingIdMessage.

// Isolate the legacy sender declaration, as in MessageReceiver.cpp.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SetForwardingIdMessage.h"
// Preserve the receiver layout and registration declarations in this translation unit.
#define GUILogin GUILoginReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUILogin : public GUIScene {
public:
    int pad0[0x110 / 4];
    bool HandleMessage_SetForwardingIdMessage(const SetForwardingIdMessage& message);
    void RegisterHandler_SetForwardingIdMessage();
    static Messages::ClassInfo s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage,
    &GUI::GUILogin::HandleMessage_SetForwardingIdMessage> ForwardingHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline
MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage, &GUI::GUILogin::HandleMessage_SetForwardingIdMessage>::MemberFunctionMessageHandler()
{
    *(bool (GUI::GUILogin::**)(const SetForwardingIdMessage&))&handlerFn = &GUI::GUILogin::HandleMessage_SetForwardingIdMessage;
}
}}

// FUNCTION: 0x0061BCB0
void GUI::GUILogin::RegisterHandler_SetForwardingIdMessage() {
    ForwardingHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        ForwardingHandler* p = (ForwardingHandler*)mem;
        p->Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, SetForwardingIdMessage, &GUI::GUILogin::HandleMessage_SetForwardingIdMessage>::MemberFunctionMessageHandler();
        h = p;
    } else {
        h = 0;
    }
    if ((SetForwardingIdMessage::GetType::s_guard & 1) == 0) {
        SetForwardingIdMessage::GetType::s_guard = SetForwardingIdMessage::GetType::s_guard | 1;
        SetForwardingIdMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&SetForwardingIdMessage::s_classInfo, (unsigned int)h);
}

