// Candidate for 0x007B79D0 GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage.

// Isolate the legacy sender class from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "CharGenAssignAttributeMessage.h"
// Retain the local receiver's inheritance and registration declarations.
#define GUIPaperdoll GUIPaperdollReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Message {};
}
namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    void RegisterHandler_CharGenAssignAttributeMessage();
    bool HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage& msg);
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, CharGenAssignAttributeMessage,
    &GUI::GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage> AttributeHandler;
template<> inline AttributeHandler::MemberFunctionMessageHandler()
{
    *(bool (GUI::GUIPaperdoll::**)(const CharGenAssignAttributeMessage&))&handlerFn =
        &GUI::GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage;
}
extern int DAT_00c1d264;

// FUNCTION: 0x007B79D0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, CharGenAssignAttributeMessage, &GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll, CharGenAssignAttributeMessage, &GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage>();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0) {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 = DAT_00c1d264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUIPaperdoll::GetClassInfo::s_guard & 1) == 0) {
        GUIPaperdoll::GetClassInfo::s_guard = GUIPaperdoll::GetClassInfo::s_guard | 1;
        GUIPaperdoll::s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)&GUIPaperdoll::s_classInfo, (unsigned int*)&CharGenAssignAttributeMessage::s_classInfo, (unsigned int)h);
}
