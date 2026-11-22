// Candidate for 0x0061E3F0 GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage.
#include "CancelAccountCreationMessage.h"
// The template header provides receiver-only declarations, not the login layout.
#define GUILogin GUILoginReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin
// The registry header also declares the unrelated legacy Messages facade.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUILogin : public GUIScene {
public:
    int pad0[0x110 / 4];
    bool HandleMessage(const CancelAccountCreationMessage&);
    static bool HandleMessage_CancelAccountCreationMessage(void* message);
    void RegisterHandler_CancelAccountCreationMessage();
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    CancelAccountCreationMessage, &GUI::GUILogin::HandleMessage> LoginHandler;
struct MemberFuncPtr { void* fn; int adj; };

// FUNCTION: 0x0061E3F0
void GUI::GUILogin::RegisterHandler_CancelAccountCreationMessage() {
    LoginHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        MemberFuncPtr m;
        m.fn = (void*)HandleMessage_CancelAccountCreationMessage;
        m.adj = 0;
        LoginHandler* p = (LoginHandler*)mem;
        p->LoginHandler::MemberFunctionMessageHandler();
        *(MemberFuncPtr*)&p->handlerFn = m;
        h = p;
    } else {
        h = 0;
    }
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0) {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        CancelAccountCreationMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register((unsigned*)&s_classInfo, (unsigned*)&CancelAccountCreationMessage::s_classInfo, (unsigned)h);
}
