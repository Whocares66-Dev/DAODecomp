#include "OpenTechnicalHelpMessage.h"
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"

// Add the registration declarations at the receiver's first handler overload.
#pragma push_macro("HandleMessage")
#define HandleMessage(args) HandleMessage(args); \
    bool HandleMessage_OpenTechnicalHelpMessage(const ::OpenTechnicalHelpMessage&); \
    static void* StaticClassInfo(); \
    void RegisterHandler_OpenTechnicalHelpMessage(); \
    __pragma(pop_macro("HandleMessage"))
#pragma push_macro("HandleMessage")
#undef HandleMessage
#define PRCGUIShared PRCGUIShared; __pragma(pop_macro("HandleMessage")) class PRCGUIShared
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared,
    OpenTechnicalHelpMessage, &PRCGUIShared::HandleMessage> TechnicalHelpHandler;
typedef bool (PRCGUIShared::*TechnicalHelpMethod)(const OpenTechnicalHelpMessage&);

template<>
inline TechnicalHelpHandler::MemberFunctionMessageHandler()
{
    *reinterpret_cast<TechnicalHelpMethod*>(&handlerFn) = &PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage;
}

// FUNCTION: 0x004B3DD0
void PRCGUIShared::RegisterHandler_OpenTechnicalHelpMessage()
{
    TechnicalHelpHandler* h = (TechnicalHelpHandler*)operator_new(0x10);
    if (h != 0) {
        h->TechnicalHelpHandler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((OpenTechnicalHelpMessage::GetType::s_guard & 1) == 0) {
        OpenTechnicalHelpMessage::GetType::s_guard |= 1;
        OpenTechnicalHelpMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&OpenTechnicalHelpMessage::s_classInfo, (unsigned int)h);
}
