#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "PlayMovieMessage.h"
// The shared header describes only the receiver's callback overloads.
#include "GUI/ScaleformManager.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace GUI {

}

Messages::ClassInfo PlayMovieMessage::s_classInfo;
unsigned int PlayMovieMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x00515150
void GUI::ScaleformManager::RegisterHandler_PlayMovieMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager,
        PlayMovieMessage, &ScaleformManager::HandleMessage_PlayMovieMessage> Handler;
    Handler* h = static_cast<Handler*>(::operator new(8));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (ScaleformManager::*callback)(const PlayMovieMessage&) =
            &ScaleformManager::HandleMessage_PlayMovieMessage;
        h->scaleformHandlerFn = *reinterpret_cast<bool (__thiscall **)(void*, void*)>(&callback);
    } else {
        h = 0;
    }
    if ((PlayMovieMessage::GetType::s_guard & 1) == 0) {
        PlayMovieMessage::GetType::s_guard |= 1;
        PlayMovieMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&PlayMovieMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

