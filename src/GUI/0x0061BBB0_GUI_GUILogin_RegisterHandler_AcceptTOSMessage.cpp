// Candidate for 0x0061BBB0 GUI::GUILogin::RegisterHandler_AcceptTOSMessage.
#include "AcceptTOSMessage.h"
// Isolate the registry's legacy global sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// The shared receiver declarations provide callbacks without registration layout.
#define GUILogin GUILoginCallbacks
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
    bool HandleMessage_AcceptTOSMessage(const AcceptTOSMessage& message);
    void RegisterHandler_AcceptTOSMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    AcceptTOSMessage, &GUI::GUILogin::HandleMessage_AcceptTOSMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::GUILogin::**)(const AcceptTOSMessage&)>(&handlerFn) =
        &GUI::GUILogin::HandleMessage_AcceptTOSMessage;
}

void* operator_new(unsigned int size);

// FUNCTION: 0x0061BBB0
void GUI::GUILogin::RegisterHandler_AcceptTOSMessage() {
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(AcceptTOSMessage::GetType::s_guard & 1)) {
        AcceptTOSMessage::GetType::s_guard |= 1;
        AcceptTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUILogin::GetClassInfo::s_guard & 1)) {
        GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo,
        (unsigned int*)&AcceptTOSMessage::s_classInfo, (unsigned int)h);
}
