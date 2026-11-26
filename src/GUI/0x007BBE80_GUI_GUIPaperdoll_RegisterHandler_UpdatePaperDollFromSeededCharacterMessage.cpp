#include "Messages/MessageReceiver.h"
#include "MessageRegistry.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#define HandleMessage_UpdatePaperDollFromSeededCharacterMessage(arg) HandleMessage_UpdatePaperDollFromSeededCharacterMessage(const UpdatePaperDollFromSeededCharacterMessage& message); struct StaticClassInfo { static unsigned int s_guard; }
#include "GUI/GUIPaperdoll.h"
#undef HandleMessage_UpdatePaperDollFromSeededCharacterMessage

inline Messages::Private::MessageHandler::MessageHandler() {}


// FUNCTION: 0x007BBE80
void GUI::GUIPaperdoll::RegisterHandler_UpdatePaperDollFromSeededCharacterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll,
        UpdatePaperDollFromSeededCharacterMessage,
        &GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage> Handler;
    Handler* h = static_cast<Handler*>(::operator new(sizeof(Handler)));
    if (h) {
        typedef bool (GUIPaperdoll::*Callback)(const UpdatePaperDollFromSeededCharacterMessage&);
        Callback callback = &GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage;
        h->Handler::MemberFunctionMessageHandler();
        *reinterpret_cast<Callback*>(&h->handlerFn) = callback;
    } else {
        h = 0;
    }
    if ((UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard & 1) == 0) {
        UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard |= 1;
        UpdatePaperDollFromSeededCharacterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((StaticClassInfo::s_guard & 1) == 0) {
        StaticClassInfo::s_guard |= 1;
        s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdatePaperDollFromSeededCharacterMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
