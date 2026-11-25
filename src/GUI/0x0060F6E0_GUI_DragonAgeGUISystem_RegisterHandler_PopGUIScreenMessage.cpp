// Compatibility aliases isolate overlapping legacy header declarations.
#include "PopGUIScreenMessage.h"
#include "Messages/Observer.h"
#include "MessageRegistry.h"
#include "Messages/MessageObserver.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    PopGUIScreenMessage, &GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const PopGUIScreenMessage&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage;
}

// FUNCTION: 0x0060F6E0
void GUI::DragonAgeGUISystem::RegisterHandler_PopGUIScreenMessage()
{
    Handler* h = new Handler;
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0) {
        PopGUIScreenMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PopGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PopGUIScreenMessage::s_classInfo, (unsigned int)h);
}


