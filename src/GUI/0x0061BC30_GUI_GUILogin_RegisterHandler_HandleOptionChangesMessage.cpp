// Candidate for 0x0061BC30 GUI::GUILogin::RegisterHandler_HandleOptionChangesMessage.

#include "HandleOptionChangesMessage.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUILogin

inline Messages::Private::MessageHandler::MessageHandler() {}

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
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_HandleOptionChangesMessage(const HandleOptionChangesMessage& message);
    void RegisterHandler_HandleOptionChangesMessage();
};
}

void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    HandleOptionChangesMessage, &GUI::GUILogin::HandleMessage_HandleOptionChangesMessage> LoginHandler;
template<> inline LoginHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*HandlerFn)(const HandleOptionChangesMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUILogin::HandleMessage_HandleOptionChangesMessage;
}

// FUNCTION: 0x0061BC30
void GUI::GUILogin::RegisterHandler_HandleOptionChangesMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, HandleOptionChangesMessage, &GUI::GUILogin::HandleMessage_HandleOptionChangesMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(HandleOptionChangesMessage::GetType::s_guard & 1)) {
        HandleOptionChangesMessage::GetType::s_guard |= 1;
        HandleOptionChangesMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUILogin::GetClassInfo::s_guard & 1)) {
        GUI::GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&HandleOptionChangesMessage::s_classInfo, (unsigned int)h);
}
