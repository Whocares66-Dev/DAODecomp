// Candidate for 0x0060DBB0 GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage.
#include "SetSoundSetMessage.h"
#include "Messages/Private/MessageHandler.h"
// Isolate the registry's legacy global sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// The shared receiver declarations supply callbacks, not registration members.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

namespace GUI {
class StubBaseB { public: int unkB; };
class GUISystem : public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
class DragonAgeGUISystem : public GUISystem, public StubBaseB {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    bool HandleMessage_SetSoundSetMessage(const SetSoundSetMessage& message);
    void RegisterHandler_SetSoundSetMessage();
};
}
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    SetSoundSetMessage, &GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SetSoundSetMessage&)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_SetSoundSetMessage;
}

// FUNCTION: 0x0060DBB0
void GUI::DragonAgeGUISystem::RegisterHandler_SetSoundSetMessage()
{
    Handler* h = new Handler;
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0) {
        SetSoundSetMessage::GetType::s_guard = SetSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSoundSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        DragonAgeGUISystem::GetClassInfo::s_guard = DragonAgeGUISystem::GetClassInfo::s_guard | 1;
        if ((GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUISystem::GetClassInfo::s_guard = GUISystem::GetClassInfo::s_guard | 1;
            GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&DragonAgeGUISystem::s_classInfo, (unsigned int*)&SetSoundSetMessage::s_classInfo, (unsigned int)h);
}
