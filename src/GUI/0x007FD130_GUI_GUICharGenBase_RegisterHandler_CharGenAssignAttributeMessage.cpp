#include "Messages/MessageReceiver.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "CharGenAssignAttributeMessage.h"

void* __cdecl operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Message {
public:
    int RegisterClass();
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    static void* GetClassInfo(...);
};
}
namespace Registration {
class GUICharGenBase : public GUI::GUIScene {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage& message);
    void RegisterHandler_CharGenAssignAttributeMessage();
};
}

extern unsigned int DAT_00c1d264;
typedef Messages::Private::MemberFunctionMessageHandler<Registration::GUICharGenBase,
    CharGenAssignAttributeMessage, &Registration::GUICharGenBase::HandleMessage_CharGenAssignAttributeMessage> AttributeHandler;

template<> inline AttributeHandler::MemberFunctionMessageHandler()
{
    union { bool (Registration::GUICharGenBase::*method)(const CharGenAssignAttributeMessage&); void* address; } fn;
    fn.method = &Registration::GUICharGenBase::HandleMessage_CharGenAssignAttributeMessage;
    struct MemberPointer { void* address; int adjustment; } value;
    value.address = fn.address;
    value.adjustment = 0;
    *reinterpret_cast<MemberPointer*>(&handlerFn) = value;
}

// FUNCTION: 0x007FD130
void Registration::GUICharGenBase::RegisterHandler_CharGenAssignAttributeMessage()
{
    AttributeHandler* h = new AttributeHandler();
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0) {
        CharGenAssignAttributeMessage::GetType::s_guard = CharGenAssignAttributeMessage::GetType::s_guard | 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 = DAT_00c1d264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
        GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUI::GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)&GUICharGenBase::s_classInfo, (unsigned int*)&CharGenAssignAttributeMessage::s_classInfo, (unsigned int)h);
}


