#include "CycleFullScreenGUILeftMessage.h"
#define ClassInfo ReceiverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo

// The standalone observer and registry describe their own container layouts.
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#include "MessageRegistry.h"

#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace SmartData {
class SmartObject : public Messages::MessageObserver {};
}

typedef GUI::DragonAgeGUISystem Receiver;
typedef bool (Receiver::*CycleCallback)(const CycleFullScreenGUILeftMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    CycleFullScreenGUILeftMessage, &Receiver::HandleMessage_CycleFullScreenGUILeftMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<CycleCallback*>(&handlerFn) = &Receiver::HandleMessage_CycleFullScreenGUILeftMessage;
}
}}

extern unsigned int DAT_00C1D264;

// FUNCTION: 0x00613980
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUILeftMessage()
{
    Handler* h = new Handler;
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0) {
        CycleFullScreenGUILeftMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUILeftMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&CycleFullScreenGUILeftMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

