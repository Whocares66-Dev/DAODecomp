#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "RotatePaperdollCameraMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#define HandleMessage_RotatePaperdollCameraMessage(arg) HandleMessage_RotatePaperdollCameraMessage(const RotatePaperdollCameraMessage& message); struct StaticClassInfo { static unsigned int s_guard; }
#include "GUI/GUIPaperdoll.h"
#undef HandleMessage_RotatePaperdollCameraMessage

inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x007B3410
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll,
        RotatePaperdollCameraMessage,
        &GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage> Handler;
    Handler* h = static_cast<Handler*>(::operator new(sizeof(Handler)));
    if (h) {
        typedef bool (GUIPaperdoll::*Callback)(const RotatePaperdollCameraMessage&);
        Callback callback = &GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage;
        h->Handler::MemberFunctionMessageHandler();
        *reinterpret_cast<Callback*>(&h->handlerFn) = callback;
    } else {
        h = 0;
    }
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0) {
        RotatePaperdollCameraMessage::GetType::s_guard |= 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((StaticClassInfo::s_guard & 1) == 0) {
        StaticClassInfo::s_guard |= 1;
        s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&RotatePaperdollCameraMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
