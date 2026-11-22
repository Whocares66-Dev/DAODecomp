#include "CommitOptionsMessage.h"

// The registry header also declares an unrelated global Messages facade.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages

// Supply the registration declarations and the executable's name for this overload.
#pragma push_macro("HandleMessage")
#define HandleMessage(args) HandleMessage(args); \
    bool HandleMessage_CommitOptionsMessage(args); \
    static void* StaticClassInfo(); \
    void RegisterHandler_CommitOptionsMessage(); \
    __pragma(pop_macro("HandleMessage"))
#pragma push_macro("HandleMessage")
#undef HandleMessage
#define CClientOptions CClientOptions; __pragma(pop_macro("HandleMessage")) class CClientOptions
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CClientOptions

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage, &CClientOptions::HandleMessage> CommitHandler;
typedef bool (CClientOptions::*CommitMethod)(const CommitOptionsMessage&);

template<>
inline CommitHandler::MemberFunctionMessageHandler()
{
    CommitMethod fn = &CClientOptions::HandleMessage_CommitOptionsMessage;
    // The VC8 member pointer fills handlerFn and the adjacent this adjustment.
    *reinterpret_cast<CommitMethod*>(&handlerFn) = fn;
}

// FUNCTION: 0x005E7BF0
void CClientOptions::RegisterHandler_CommitOptionsMessage()
{
    CommitHandler* h = new CommitHandler;
    if ((CommitOptionsMessage::GetType::s_guard & 1) == 0) {
        CommitOptionsMessage::GetType::s_guard = CommitOptionsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CommitOptionsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)CClientOptions::StaticClassInfo(), (unsigned int*)&CommitOptionsMessage::s_classInfo, (unsigned int)h);
}
