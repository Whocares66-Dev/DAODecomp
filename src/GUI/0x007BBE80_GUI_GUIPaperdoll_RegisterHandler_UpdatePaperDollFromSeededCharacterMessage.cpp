#include "Messages/MessageReceiver.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "Messages/Private/MessageHandler.h"

// Use the full paperdoll layout below in place of the callback-only declaration.
#define GUIPaperdoll GUIPaperdollCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#define DAOH_GCI_GUARD_T unsigned int
#define HandleMessage_UpdatePaperDollFromSeededCharacterMessage(arg) HandleMessage_UpdatePaperDollFromSeededCharacterMessage(const UpdatePaperDollFromSeededCharacterMessage& message)
#include "GUI/GUIPaperdoll.h"
#undef HandleMessage_UpdatePaperDollFromSeededCharacterMessage

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x007BBE80
void GUI::GUIPaperdoll::RegisterHandler_UpdatePaperDollFromSeededCharacterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUIPaperdoll,
        UpdatePaperDollFromSeededCharacterMessage,
        &GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage> Handler;
    Handler* h = static_cast<Handler*>(operator_new(sizeof(Handler)));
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
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = reinterpret_cast<Messages::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&UpdatePaperDollFromSeededCharacterMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
