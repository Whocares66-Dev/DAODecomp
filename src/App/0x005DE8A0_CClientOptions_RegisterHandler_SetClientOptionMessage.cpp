// Candidate for CClientOptions::RegisterHandler_SetClientOptionMessage.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SetClientOptionMessage.h"
// This header's minimal receiver declarations name template specializations.
// Retain the receiver declaration and member names owned by this source.
#define CClientOptions ClientOptionsHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CClientOptions

class MiBase1 {
public:
    int unk0;
};
class MiBase2 {
public:
    int unk0;
};
class CClientOptions : public MiBase1, public MiBase2 {
public:
    static void* StaticClassInfo();
    bool HandleMessage_SetClientOptionMessage(const SetClientOptionMessage& msg);
    void RegisterHandler_SetClientOptionMessage();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

template<>
inline Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
    &CClientOptions::HandleMessage_SetClientOptionMessage>::MemberFunctionMessageHandler()
{
    // The handler stores the function word and receiver adjustment together.
    typedef bool (CClientOptions::*Handler)(const SetClientOptionMessage&);
    *reinterpret_cast<Handler*>(&handlerFn) = &CClientOptions::HandleMessage_SetClientOptionMessage;
}

// FUNCTION: 0x005DE8A0
void CClientOptions::RegisterHandler_SetClientOptionMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage, &CClientOptions::HandleMessage_SetClientOptionMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage, &CClientOptions::HandleMessage_SetClientOptionMessage>();
    if ((SetClientOptionMessage::GetType::s_guard & 1) == 0) {
        SetClientOptionMessage::GetType::s_guard = SetClientOptionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetClientOptionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(static_cast<unsigned int*>(StaticClassInfo()), reinterpret_cast<unsigned int*>(&SetClientOptionMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
