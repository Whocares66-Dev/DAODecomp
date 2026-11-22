// Candidate for 0x007BAFF0 GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAbilityMessage.

// The registry also declares a legacy global send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "Messages/MessageReceiver.h"
#include "CharGenAssignAbilityMessage.h"
// Preserve this receiver's inheritance alongside the template's overload list.
#define GUIPaperdoll GUIPaperdollHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Message {
public:
};
}

namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    void RegisterHandler_CharGenAssignAbilityMessage();
    bool HandleMessage_CharGenAssignAbilityMessage(const CharGenAssignAbilityMessage& msg);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
}

void* __cdecl operator_new(unsigned int size);

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUIPaperdoll, CharGenAssignAbilityMessage,
    &GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPaperdoll::*HandlerFn)(const CharGenAssignAbilityMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage;
}
} }

// FUNCTION: 0x007BAFF0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAbilityMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, CharGenAssignAbilityMessage, &GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, CharGenAssignAbilityMessage, &GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage>();
    if ((CharGenAssignAbilityMessage::GetType::s_guard & 1) == 0) {
        CharGenAssignAbilityMessage::GetType::s_guard = CharGenAssignAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUIPaperdoll::GetClassInfo::s_guard = GUIPaperdoll::GetClassInfo::s_guard | 1;
        GUIPaperdoll::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(reinterpret_cast<unsigned int*>(&GUIPaperdoll::s_classInfo), reinterpret_cast<unsigned int*>(&CharGenAssignAbilityMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
