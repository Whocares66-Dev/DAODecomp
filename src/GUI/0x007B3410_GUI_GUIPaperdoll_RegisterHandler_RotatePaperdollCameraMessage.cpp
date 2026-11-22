// Candidate for 0x007B3410 GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage.
#include <string.h>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#define GetType() GetType(); struct GetType { static int s_guard; }
#include "RotatePaperdollCameraMessage.h"
#undef GetType

// Keep the receiver's original bases and supplement the shared overload list.
#define GUIPaperdoll GUIPaperdoll : public Messages::MessageReceiver, public Messages::Observer
#define HandleMessage(arg) HandleMessage(arg); __if_exists(MessageReceiver) { __if_not_exists(RegisterHandler_RotatePaperdollCameraMessage) { struct GetClassInfo { static int s_guard; }; static ClassInfo s_classInfo; void RegisterHandler_RotatePaperdollCameraMessage(); bool HandleMessage_RotatePaperdollCameraMessage(const ::RotatePaperdollCameraMessage&); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef GUIPaperdoll

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollCameraMessage, &GUI::GUIPaperdoll::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    bool (GUI::GUIPaperdoll::*callback)(const RotatePaperdollCameraMessage&) = &GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage;
    memcpy(&handlerFn, &callback, sizeof(callback));
}

// FUNCTION: 0x007B3410
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if (!(RotatePaperdollCameraMessage::GetType::s_guard & 1)) {
        RotatePaperdollCameraMessage::GetType::s_guard |= 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if (!(GUI::GUIPaperdoll::GetClassInfo::s_guard & 1)) {
        GUI::GUIPaperdoll::GetClassInfo::s_guard |= 1;
        GUI::GUIPaperdoll::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUIPaperdoll::s_classInfo, (unsigned int*)&RotatePaperdollCameraMessage::s_classInfo, (unsigned int)h);
}



