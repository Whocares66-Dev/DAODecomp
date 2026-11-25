#include "Messages/Message.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// Preserve the receiver layout while importing the template and its overload list.
#include "GUI/GUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Messages { namespace Private {
template<> inline MemberFunctionMessageHandler<GUI::GUISystem, Messages::Message,
    &GUI::GUISystem::HandleMessage_Message>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUISystem::*HandlerFn)(const Messages::Message&);
    *reinterpret_cast<HandlerFn*>(&handlerFn) = &GUI::GUISystem::HandleMessage_Message;
}
} }

// FUNCTION: 0x00523CF0
void GUI::GUISystem::RegisterHandler_Message()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUISystem, Messages::Message,
        &GUISystem::HandleMessage_Message> Handler;
    Handler* h = new Handler;
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&Messages::Message::s_classInfo), reinterpret_cast<unsigned int>(h));
}

