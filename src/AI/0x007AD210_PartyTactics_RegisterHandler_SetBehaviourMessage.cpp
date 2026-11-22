// Isolate the legacy sender declaration, as in MessageReceiver.cpp.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SetBehaviourMessage.h"
#include "Messages/Private/MessageHandler.h"
// The shared template header only supplies receiver overload declarations.
// Keep this translation unit's receiver layout and registration declarations.
#define PartyTactics PartyTacticsReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PartyTactics

namespace Messages {
class ExtraBase { public: virtual void Extra(); };
class ExtraBase2 { public: int pad; };
}
namespace SmartData {
class SmartObject : public Messages::ExtraBase, public Messages::ExtraBase2 {};
}
class PartyTactics : public SmartData::SmartObject {
public:
    void RegisterHandler_SetBehaviourMessage();
    bool HandleMessage_SetBehaviourMessage(const SetBehaviourMessage& message);
    static void* StaticClassInfo();
};
typedef Messages::Private::MemberFunctionMessageHandler<PartyTactics, SetBehaviourMessage,
    &PartyTactics::HandleMessage_SetBehaviourMessage> BehaviourHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline
MemberFunctionMessageHandler<PartyTactics, SetBehaviourMessage, &PartyTactics::HandleMessage_SetBehaviourMessage>::MemberFunctionMessageHandler()
{
    *(bool (PartyTactics::**)(const SetBehaviourMessage&))&handlerFn = &PartyTactics::HandleMessage_SetBehaviourMessage;
}
}}

// FUNCTION: 0x007AD210
void PartyTactics::RegisterHandler_SetBehaviourMessage()
{
    BehaviourHandler* h =
        new BehaviourHandler();
    if ((SetBehaviourMessage::GetType::s_guard & 1) == 0) {
        SetBehaviourMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetBehaviourMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)PartyTactics::StaticClassInfo(), (unsigned int*)&SetBehaviourMessage::s_classInfo, (unsigned int)h);
}
