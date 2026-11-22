// Candidate for 0x0061B8B0 GUI::GUILogin::RegisterHandler_DoLogoutMessage.

// The registry's legacy sender is distinct from the messaging namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "DoLogoutMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared header provides callback declarations without the receiver layout.
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

// multiple inheritance (as in the game): pointers to members are 8 bytes
class GUILogin : public StubBaseA, public StubBaseB {
public:
    int pad0[0x110 / 4];
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_DoLogoutMessage(const DoLogoutMessage& message);
    void RegisterHandler_DoLogoutMessage();
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    DoLogoutMessage, &GUI::GUILogin::HandleMessage_DoLogoutMessage> LogoutHandler;

template<> inline LogoutHandler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUILogin::*Callback)(const DoLogoutMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUILogin::HandleMessage_DoLogoutMessage;
}

// FUNCTION: 0x0061B8B0
void GUI::GUILogin::RegisterHandler_DoLogoutMessage() {
    LogoutHandler* h = new LogoutHandler;
    if ((DoLogoutMessage::GetType::s_guard & 1) == 0) {
        DoLogoutMessage::GetType::s_guard |= 1;
        DoLogoutMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUI::GUILogin::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUILogin::s_classInfo,
        (unsigned int*)&DoLogoutMessage::s_classInfo, (unsigned int)h);
}

