// Candidate for 0x0061BA30 GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage.
#include "BeginAccountCreationFlowMessage.h"
// The shared template header supplies callback overloads, not the receiver layout.
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin
// The registry's unrelated sender facade conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class MultiBase {
public:
    virtual void unkB();
};
class GUILogin : public GUIScene, public MultiBase, public GUILoginCallbacks {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_BeginAccountCreationFlowMessage(const BeginAccountCreationFlowMessage& message);
    void RegisterHandler_BeginAccountCreationFlowMessage();
};
}

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef bool (GUI::GUILogin::*LoginCallback)(const BeginAccountCreationFlowMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    BeginAccountCreationFlowMessage, &GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<LoginCallback*>(&handlerFn) = &GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage;
}

// FUNCTION: 0x0061BA30
void GUI::GUILogin::RegisterHandler_BeginAccountCreationFlowMessage() {
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(BeginAccountCreationFlowMessage::GetType::s_guard & 1)) {
        BeginAccountCreationFlowMessage::GetType::s_guard |= 1;
        BeginAccountCreationFlowMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUILogin::GetClassInfo::s_guard & 1)) {
        GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = static_cast<Messages::ClassInfo*>(GUI::GUIScene::GetClassInfo());
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&BeginAccountCreationFlowMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}


