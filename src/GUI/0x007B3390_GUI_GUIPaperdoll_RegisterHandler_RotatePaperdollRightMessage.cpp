#include "Messages/MessageReceiver.h"
#include "RotatePaperdollRightMessage.h"
#include "Messages/Private/MessageHandler.h"
// This file keeps the paperdoll layout; isolate the handler header's receiver projections.
#define GUI HandlerReceivers
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUI
// The registry's legacy facade shares a name with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages

struct ClassNode { int id; void* parent; };
// Type-registration metadata is separate from the message object layout.
namespace RegistrationMetadata {
namespace Message { extern ClassNode s_classInfo; }
namespace RotatePaperdollRightMessage {
extern ClassNode s_classInfo;
namespace GetType { extern unsigned s_guard; }
}
}
namespace SmartData { class SmartObject {}; }
namespace GUI {
struct SecondBase {};
class GUIPaperdoll : public SmartData::SmartObject, public SecondBase {
public:
    void RegisterHandler_RotatePaperdollRightMessage();
    void RegisterMessageHandlers();
    bool HandleMessage_RotatePaperdollRightMessage(const RotatePaperdollRightMessage&);
    static ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll,
    RotatePaperdollRightMessage, &GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage> PaperdollHandler;
class HandlerStorage {
public:
    PaperdollHandler handler;
    HandlerStorage(bool (GUI::GUIPaperdoll::*method)(const RotatePaperdollRightMessage&)) {
        typedef bool (GUI::GUIPaperdoll::*Method)(const RotatePaperdollRightMessage&);
        *reinterpret_cast<Method*>(&handler.handlerFn) = method;
    }
};
// FUNCTION: 0x007B3390
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollRightMessage()
{
    HandlerStorage* h = new HandlerStorage(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage);
    if ((RegistrationMetadata::RotatePaperdollRightMessage::GetType::s_guard & 1) == 0) {
        RegistrationMetadata::RotatePaperdollRightMessage::GetType::s_guard |= 1;
        RegistrationMetadata::RotatePaperdollRightMessage::s_classInfo.parent = &RegistrationMetadata::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned*)&s_classInfo,
        (unsigned*)&RegistrationMetadata::RotatePaperdollRightMessage::s_classInfo, (unsigned)h);
}
