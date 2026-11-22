// Avoid the registry header's unused facade colliding with namespace Messages.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages

// Complete the partial declarations locally without changing their layout.
#define s_classInfo s_classInfo; __if_exists(GameMessage) { __if_not_exists(GetName) { struct GetType { static unsigned int s_guard; }; } }
#include "ClearChanterBoardMessage.h"
#undef s_classInfo

#define HandleMessage(arg) HandleMessage(arg); __if_exists(Journal) { __if_not_exists(Journal::StaticClassInfo) { static int* StaticClassInfo(); void RegisterHandler_ClearChanterBoardMessage(); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

typedef Messages::Private::MemberFunctionMessageHandler<Journal, ClearChanterBoardMessage,
    &Journal::HandleMessage> ClearBoardHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}
template<> inline ClearBoardHandler::MemberFunctionMessageHandler()
{
    bool (Journal::*f)(const ClearChanterBoardMessage&) = &Journal::HandleMessage;
    *(bool (Journal::**)(const ClearChanterBoardMessage&))(&handlerFn) = f;
}

// FUNCTION: 0x006F4F30
void Journal::RegisterHandler_ClearChanterBoardMessage()
{
    ClearBoardHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) ClearBoardHandler;
    } else {
        h = 0;
    }
    if (!(ClearChanterBoardMessage::GetType::s_guard & 1)) {
        ClearChanterBoardMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1)) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ClearChanterBoardMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&ClearChanterBoardMessage::s_classInfo, (unsigned int)h);
}
