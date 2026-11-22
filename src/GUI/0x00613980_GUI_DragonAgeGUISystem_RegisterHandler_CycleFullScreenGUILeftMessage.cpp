#include "CycleFullScreenGUILeftMessage.h"
#define ClassInfo ReceiverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo

// The standalone observer and registry describe their own container layouts.
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

#include "Messages/Private/MessageHandler.h"
#define GUISystem GUISystemCallbacks
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem

namespace SmartData {
class SmartObject : public Messages::MessageObserver {};
}
class IGUISystem : public SmartData::SmartObject {
public:
    static Messages::ClassInfo* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    static Messages::ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CycleFullScreenGUILeftMessage(const CycleFullScreenGUILeftMessage& message);
    void RegisterHandler_CycleFullScreenGUILeftMessage();
};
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
extern int DAT_00c335e0;
extern int DAT_00c31624;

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
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        s_classInfo.parent = &GUISystem::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CycleFullScreenGUILeftMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

