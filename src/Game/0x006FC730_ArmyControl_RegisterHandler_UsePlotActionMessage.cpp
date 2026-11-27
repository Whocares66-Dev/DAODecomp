#include "ArmyControl.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "UsePlotActionMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    ArmyControl, UsePlotActionMessage, &ArmyControl::HandleMessage_UsePlotActionMessage> PlotHandler;

template<> inline PlotHandler::MemberFunctionMessageHandler()
{
    // The receiver member pointer occupies the function and adjustment words.
    typedef bool (ArmyControl::*ReceiverFunction)(const UsePlotActionMessage&);
    *reinterpret_cast<ReceiverFunction*>(&handlerFn) = &ArmyControl::HandleMessage_UsePlotActionMessage;
}

// FUNCTION: 0x006FC730
void ArmyControl::RegisterHandler_UsePlotActionMessage()
{
    PlotHandler* h = new PlotHandler();
    if ((UsePlotActionMessage::GetType::s_guard & 1) == 0) {
        UsePlotActionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UsePlotActionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)ArmyControl::StaticClassInfo(),
        (unsigned int*)&UsePlotActionMessage::s_classInfo, (unsigned int)h);
}
