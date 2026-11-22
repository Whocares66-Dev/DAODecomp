#include "GUI/HideContainerGUIMessage.h"
#include "Messages/Private/MessageHandler.h"
#define GUISystem GUISystemCallbacks
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem


#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages


class IGUISystem {
public:
    static Messages::ClassInfo* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public IGUISystem, public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
};
class DragonAgeGUISystem : public GUISystem, public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_HideContainerGUIMessage(const HideContainerGUIMessage& message);
    void RegisterHandler_HideContainerGUIMessage();
};
}

typedef GUI::DragonAgeGUISystem Receiver;
typedef bool (Receiver::*ContainerCallback)(const GUI::HideContainerGUIMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    GUI::HideContainerGUIMessage, &Receiver::HandleMessage_HideContainerGUIMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<ContainerCallback*>(&handlerFn) = &Receiver::HandleMessage_HideContainerGUIMessage;
}
}}

extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D3D0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContainerGUIMessage()
{
    Handler* h = new Handler;
    if ((HideContainerGUIMessage::GetType::s_guard & 1) == 0) {
        HideContainerGUIMessage::GetType::s_guard |= 1;
        HideContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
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
        reinterpret_cast<unsigned int*>(&HideContainerGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
