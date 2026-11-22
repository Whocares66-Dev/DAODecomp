// The registry also declares the legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "UpdateLanguageSelectionMessage.h"
// Retain the receiver layout alongside the template's overload declarations.
#define GUILogin GUILoginHandlerDeclarations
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
    bool HandleMessage_UpdateLanguageSelectionMessage(const UpdateLanguageSelectionMessage& message);
    void RegisterHandler_UpdateLanguageSelectionMessage();
    static Messages::ClassInfo s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUILogin, UpdateLanguageSelectionMessage,
    &GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUILogin::*HandlerFn)(const UpdateLanguageSelectionMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUILogin::HandleMessage_UpdateLanguageSelectionMessage;
}
} }

// FUNCTION: 0x0061BB30
void GUI::GUILogin::RegisterHandler_UpdateLanguageSelectionMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GUILogin, UpdateLanguageSelectionMessage,
        &GUILogin::HandleMessage_UpdateLanguageSelectionMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        Handler* p = (Handler*)mem;
        p->Handler::MemberFunctionMessageHandler();
        h = p;
    } else {
        h = 0;
    }
    if ((UpdateLanguageSelectionMessage::GetType::s_guard & 1) == 0) {
        UpdateLanguageSelectionMessage::GetType::s_guard = UpdateLanguageSelectionMessage::GetType::s_guard | 1;
        UpdateLanguageSelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdateLanguageSelectionMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

