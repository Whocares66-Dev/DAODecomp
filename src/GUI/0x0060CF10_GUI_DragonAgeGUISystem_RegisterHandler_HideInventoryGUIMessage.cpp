#include <vector>
#include "Messages/MessageReceiver.h"

// The observer headers carry independent reconstructions of the same base types.
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#define Observer MessageObserverBase
#define MessageReceiver MessageObserverReceiver
#define ClassInfo MessageObserverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
#undef MessageReceiver
#undef Observer

#include "GUI/HideInventoryGUIMessage.h"
#include "Messages/Private/MessageHandler.h"
#define GUISystem GUISystemCallbacks
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem

#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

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
    void RegisterHandler_HideInventoryGUIMessage();
};
}

typedef GUI::DragonAgeGUISystemCallbacks Receiver;
typedef bool (Receiver::*InventoryCallback)(const GUI::HideInventoryGUIMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    GUI::HideInventoryGUIMessage, &Receiver::HandleMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<InventoryCallback*>(&handlerFn) = &Receiver::HandleMessage;
}
}}

extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060CF10
void GUI::DragonAgeGUISystem::RegisterHandler_HideInventoryGUIMessage()
{
    Handler* h = new Handler;
    if ((HideInventoryGUIMessage::GetType::s_guard & 1) == 0) {
        HideInventoryGUIMessage::GetType::s_guard |= 1;
        HideInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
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
        reinterpret_cast<unsigned int*>(&HideInventoryGUIMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
