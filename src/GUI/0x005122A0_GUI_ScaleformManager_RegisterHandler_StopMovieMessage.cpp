#include "Messages/MessageReceiver.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "StopMovieMessage.h"
// The shared header describes only the receiver's callback overloads.
#define ScaleformManager ScaleformManagerCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef ScaleformManager

namespace GUI {
class __single_inheritance ScaleformManager : public ScaleformManagerCallbacks {
public:
    char pad0[0x204];
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ScaleformManager();
    bool HandleMessage_StopMovieMessage(const StopMovieMessage& message);
    void RegisterHandler_StopMovieMessage();
    static ClassInfo s_classInfo;
};
ClassInfo ScaleformManager::s_classInfo;
}

extern int DAT_00C3139C;
ClassInfo StopMovieMessage::s_classInfo;
unsigned int StopMovieMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

// FUNCTION: 0x005122A0
void GUI::ScaleformManager::RegisterHandler_StopMovieMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<ScaleformManager,
        StopMovieMessage, &ScaleformManager::HandleMessage_StopMovieMessage> Handler;
    Handler* h = static_cast<Handler*>(operator_new(8));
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
    if ((DAT_00C3139C & 1) == 0) {
        DAT_00C3139C |= 1;
        s_classInfo.parent = reinterpret_cast<::ClassInfo*>(&Messages::MessageReceiver::s_classInfo);
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo.id),
        reinterpret_cast<unsigned int*>(&StopMovieMessage::s_classInfo.id),
        reinterpret_cast<unsigned int>(h));
}

