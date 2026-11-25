#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "StopMovieMessage.h"
// The shared header describes only the receiver's callback overloads.
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
using Messages::ClassInfo;

namespace GUI {

}

ClassInfo StopMovieMessage::s_classInfo;
unsigned int StopMovieMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x005122A0
void GUI::ScaleformManager::RegisterHandler_StopMovieMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager,
        StopMovieMessage, &ScaleformManager::HandleMessage_StopMovieMessage> Handler;
    Handler* h = static_cast<Handler*>(::operator new(8));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const StopMovieMessage&) =
            &ScaleformManager::HandleMessage_StopMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&callback);
    } else {
        h = 0;
    }
    if ((StopMovieMessage::GetType::s_guard & 1) == 0) {
        StopMovieMessage::GetType::s_guard |= 1;
        StopMovieMessage::s_classInfo.parent = reinterpret_cast<::ClassInfo*>(&Messages::Message::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&StopMovieMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

