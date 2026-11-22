// Candidate for 0x005E6200 CClientOptions::RegisterHandler_RestoreDefaultsMessage.

#include "RestoreDefaultsMessage.h"
// The registry header also declares a legacy, unrelated Send facade.
#define Messages RegistrySendFacade
#include "MessageRegistry.h"
#undef Messages

// The template header supplies only the receiver overload set. Extend it
// with the registration API and the executable's name for this overload.
#define CClientOptions CClientOptionsHandlerOverloads
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CClientOptions

class CClientOptions : public CClientOptionsHandlerOverloads {
public:
    static void* StaticClassInfo();
    bool HandleMessage_RestoreDefaultsMessage(const RestoreDefaultsMessage&);
    void RegisterHandler_RestoreDefaultsMessage();
};

typedef bool (CClientOptions::*RestoreDefaultsMethod)(const RestoreDefaultsMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage,
    &CClientOptions::HandleMessage_RestoreDefaultsMessage> RestoreDefaultsHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}

template<>
inline RestoreDefaultsHandler::MemberFunctionMessageHandler()
{
    // The receiver method occupies handlerFn and its adjacent this adjustment.
    RestoreDefaultsMethod method = &CClientOptions::HandleMessage_RestoreDefaultsMessage;
    *reinterpret_cast<RestoreDefaultsMethod*>(&handlerFn) = method;
}

// FUNCTION: 0x005E6200
void CClientOptions::RegisterHandler_RestoreDefaultsMessage()
{
    RestoreDefaultsHandler* h = new RestoreDefaultsHandler;
    if ((RestoreDefaultsMessage::GetType::s_guard & 1) == 0) {
        RestoreDefaultsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RestoreDefaultsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(static_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&RestoreDefaultsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
