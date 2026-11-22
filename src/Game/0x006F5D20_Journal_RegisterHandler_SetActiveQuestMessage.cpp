#include "SetActiveQuestMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Messages {
class MessageRegistry {
public:
    void Register(void* owner, void* msgClass, void* handler);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
struct JournalBaseA { int baseA_; };
struct JournalBaseB { int baseB_; };
class __multiple_inheritance Journal : public JournalBaseA, public JournalBaseB {
public:
    char pad0[0x1ec];
    bool HandleMessage_SetActiveQuestMessage(const SetActiveQuestMessage& message);
    static void* StaticClassInfo();
    void RegisterHandler_SetActiveQuestMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, SetActiveQuestMessage,
    &Journal::HandleMessage> JournalHandler;

template<> inline JournalHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::Journal::*Callback)(const SetActiveQuestMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::Journal::HandleMessage_SetActiveQuestMessage;
}

// FUNCTION: 0x006F5D20
void Registration::Journal::RegisterHandler_SetActiveQuestMessage()
{
    JournalHandler* h = new JournalHandler();
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0) {
        SetActiveQuestMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetActiveQuestMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(StaticClassInfo(), &SetActiveQuestMessage::s_classInfo, h);
}
