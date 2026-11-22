// Candidate for 0x0061C090 GUI::GUILogin::RegisterHandler_DoCreateAccountMessage.

// Isolate the legacy sender declaration, as in MessageReceiver.cpp.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "DoCreateAccountMessage.h"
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
    bool HandleMessage_DoCreateAccountMessage(const DoCreateAccountMessage& message);
    void RegisterHandler_DoCreateAccountMessage();
    static Messages::ClassInfo s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage,
    &GUI::GUILogin::HandleMessage_DoCreateAccountMessage> AccountHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline
MemberFunctionMessageHandler<GUI::GUILogin, DoCreateAccountMessage, &GUI::GUILogin::HandleMessage_DoCreateAccountMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*Callback)(const DoCreateAccountMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUILogin::HandleMessage_DoCreateAccountMessage;
}
}}

// FUNCTION: 0x0061C090
void GUI::GUILogin::RegisterHandler_DoCreateAccountMessage() {
    AccountHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        AccountHandler* p = (AccountHandler*)mem;
        p->AccountHandler::MemberFunctionMessageHandler();
        h = p;
    } else {
        h = 0;
    }
    if ((DoCreateAccountMessage::GetType::s_guard & 1) == 0) {
        DoCreateAccountMessage::GetType::s_guard = DoCreateAccountMessage::GetType::s_guard | 1;
        DoCreateAccountMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&DoCreateAccountMessage::s_classInfo, (unsigned int)h);
}

