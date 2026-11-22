// Candidate for 0x0061B830 GUI::GUILogin::RegisterHandler_DoLoginMessage.

// The registry's legacy sender conflicts with the messaging namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "DoLoginMessage.h"
// The shared receiver declaration contains callback overloads only.
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

struct ClassInfoNode {
    int unk0;
    void* parent;
};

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
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static ClassInfoNode s_classInfo;
    bool HandleMessage_DoLoginMessage(const DoLoginMessage& message);
    void RegisterHandler_DoLoginMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoLoginMessage,
    &GUI::GUILogin::HandleMessage_DoLoginMessage> LoginHandler;
template<> inline LoginHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoLoginMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUILogin::HandleMessage_DoLoginMessage;
}

void* operator_new(unsigned int size);

// FUNCTION: 0x0061B830
void GUI::GUILogin::RegisterHandler_DoLoginMessage() {
    typedef LoginHandler Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem) {
        ((Handler*)mem)->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if (!(DoLoginMessage::GetType::s_guard & 1)) {
        DoLoginMessage::GetType::s_guard |= 1;
        DoLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUILogin::GetClassInfo::s_guard & 1)) {
        GUI::GUILogin::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUI::GUIScene::GetClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&DoLoginMessage::s_classInfo, (unsigned int)h);
}

