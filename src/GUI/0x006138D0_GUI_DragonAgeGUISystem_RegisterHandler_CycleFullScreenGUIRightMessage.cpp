#include "CycleFullScreenGUIRightMessage.h"

// The observer headers describe the same base with different container declarations.
#define ClassInfo ReceiverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
#define Observer LegacyObserver
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#undef Observer

// Isolate the registry's local container declarations and send facade.
#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std

#include "Messages/Private/MessageHandler.h"
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

class IGUISystem : public Messages::MessageObserver {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public IGUISystem, public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
};

class DragonAgeGUISystem : public GUISystem, public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CycleFullScreenGUIRightMessage(const CycleFullScreenGUIRightMessage& message);
    void RegisterHandler_CycleFullScreenGUIRightMessage();
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    CycleFullScreenGUIRightMessage, &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const CycleFullScreenGUIRightMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage;
}

extern unsigned DAT_00c331e8;
extern unsigned DAT_00c1d264;
extern unsigned DAT_00c335e0;
extern unsigned DAT_00c31624;

// FUNCTION: 0x006138D0
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUIRightMessage()
{
    Handler* h = new Handler;
    if ((DAT_00c331e8 & 1) == 0) {
        DAT_00c331e8 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUIRightMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c335e0 & 1) == 0) {
        DAT_00c335e0 |= 1;
        if ((DAT_00c31624 & 1) == 0) {
            DAT_00c31624 |= 1;
            GUISystem::s_classInfo.parent = static_cast<Messages::ClassInfo*>(IGUISystem::StaticClassIdPtr());
        }
        s_classInfo.parent = &GUISystem::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&CycleFullScreenGUIRightMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
