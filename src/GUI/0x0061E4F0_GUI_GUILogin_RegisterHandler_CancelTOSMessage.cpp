#include "CancelTOSMessage.h"
// Isolate the registry's legacy global sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// The shared header supplies callback declarations without receiver layout.
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

void* operator_new(unsigned int size);

namespace GUI {
class StubBaseA {
public:
    int unkA;
};
class StubBaseB {
public:
    int unkB;
};
class __multiple_inheritance GUIScene : public StubBaseA, public StubBaseB {
public:
    static void* GetClassInfo();
};
class GUILogin : public GUIScene {
public:
    int pad0[0x110 / 4];
    static Messages::ClassInfo s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = static_cast<Messages::ClassInfo*>(GUIScene::GetClassInfo());
        }
        return &s_classInfo;
    }
    bool HandleMessage_CancelTOSMessage(const CancelTOSMessage& message);
    void RegisterHandler_CancelTOSMessage();
};
}

Messages::ClassInfo GUI::GUILogin::s_classInfo;
Messages::ClassInfo CancelTOSMessage::s_classInfo;
Messages::ClassInfo Messages::Message::s_classInfo;
unsigned int CancelTOSMessage::GetType::s_guard;

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    CancelTOSMessage, &GUI::GUILogin::HandleMessage_CancelTOSMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::GUILogin::**)(const CancelTOSMessage&)>(&handlerFn) =
        &GUI::GUILogin::HandleMessage_CancelTOSMessage;
}

// FUNCTION: 0x0061E4F0
void GUI::GUILogin::RegisterHandler_CancelTOSMessage() {
    Handler* h = new Handler;
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0) {
        CancelTOSMessage::GetType::s_guard |= 1;
        CancelTOSMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUILogin::GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&GUI::GUILogin::s_classInfo),
        reinterpret_cast<unsigned int*>(&CancelTOSMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
