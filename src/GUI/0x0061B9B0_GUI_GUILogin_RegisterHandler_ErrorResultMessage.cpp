// Candidate for 0x0061B830 GUI::GUILogin::RegisterHandler_ErrorResultMessage.

// The registry's legacy send facade shares the message namespace's name.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "ErrorResultMessage.h"
// Retain the receiver bases and registration metadata beside the overload list.
#define GUILogin GUILoginHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class MultiBase {
public:
    virtual void unkB();
};
class GUILogin : public GUIScene, public MultiBase {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_ErrorResultMessage(const ErrorResultMessage& message);
    void RegisterHandler_ErrorResultMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    ErrorResultMessage, &GUI::GUILogin::HandleMessage_ErrorResultMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*HandlerFn)(const ErrorResultMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUILogin::HandleMessage_ErrorResultMessage;
}
void* operator_new(unsigned int size);

// FUNCTION: 0x0061B9B0
void GUI::GUILogin::RegisterHandler_ErrorResultMessage() {
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(ErrorResultMessage::GetType::s_guard & 1)) {
        ErrorResultMessage::GetType::s_guard |= 1;
        ErrorResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUILogin::GetClassInfo::s_guard & 1)) {
        GUI::GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(GUI::GUIScene::GetClassInfo());
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&ErrorResultMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

