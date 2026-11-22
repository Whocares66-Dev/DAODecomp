// The registry header's legacy sender is separate from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "UpdateCountrySelectionMessage.h"
#define GUILogin GUILoginCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUILogin

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUILogin : public GUIScene {
public:
    int pad0[0x110 / 4];
    bool HandleMessage_UpdateCountrySelectionMessage(const UpdateCountrySelectionMessage& message);
    void RegisterHandler_UpdateCountrySelectionMessage();
    static Messages::ClassInfo s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

typedef GUI::GUILogin Receiver;
typedef bool (Receiver::*CountryCallback)(const UpdateCountrySelectionMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    UpdateCountrySelectionMessage, &Receiver::HandleMessage_UpdateCountrySelectionMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<CountryCallback*>(&handlerFn) = &Receiver::HandleMessage_UpdateCountrySelectionMessage;
}

// FUNCTION: 0x0061BAB0
void GUI::GUILogin::RegisterHandler_UpdateCountrySelectionMessage() {
    Handler* h = new Handler;
    if ((::GetType::s_guard & 1) == 0) {
        ::GetType::s_guard |= 1;
        UpdateCountrySelectionMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdateCountrySelectionMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

