#define GUILogin GUILoginHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "DoCancelLoginMessage.h"

namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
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
    bool HandleMessage_DoCancelLoginMessage(const DoCancelLoginMessage& message);
    void RegisterHandler_DoCancelLoginMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef bool (GUI::GUILogin::*CancelHandler)(const DoCancelLoginMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUILogin,
    DoCancelLoginMessage, &GUI::GUILogin::HandleMessage_DoCancelLoginMessage> Handler;
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<CancelHandler*>(&handlerFn) = &GUI::GUILogin::HandleMessage_DoCancelLoginMessage;
}
}}

Messages::ClassInfo GUI::GUILogin::s_classInfo;
Messages::ClassInfo DoCancelLoginMessage::s_classInfo;
Messages::ClassInfo Messages::Message::s_classInfo;

// FUNCTION: 0x0061B930
void GUI::GUILogin::RegisterHandler_DoCancelLoginMessage() {
    Handler* h = new Handler;
    if ((DoCancelLoginMessage::GetType::s_guard & 1) == 0) {
        DoCancelLoginMessage::GetType::s_guard |= 1;
        DoCancelLoginMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    GUILogin::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUILogin::s_classInfo,
        (unsigned int*)&DoCancelLoginMessage::s_classInfo, (unsigned int)h);
}


