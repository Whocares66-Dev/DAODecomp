#include "Messages/Private/MessageHandler.h"
#include "GUI/GoToLevelUpMessage.h"
// The registry header also declares the legacy global sender facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Import callback declarations while retaining the registration receiver layout.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    struct GetClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
};
class StubObserver {
public:
    virtual void OnNotify(void* message);
    int unkObs;
};
class DragonAgeGUISystem : public GUISystem, public StubObserver {
public:
    struct GetClassInfo { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_GoToLevelUpMessage(const GoToLevelUpMessage& message);
    void RegisterHandler_GoToLevelUpMessage();
};
unsigned int GoToLevelUpMessage::GetType::s_guard;
unsigned int GUISystem::GetClassInfo::s_guard;
unsigned int DragonAgeGUISystem::GetClassInfo::s_guard;
Messages::ClassInfo GoToLevelUpMessage::s_classInfo;
Messages::ClassInfo GUISystem::s_classInfo;
Messages::ClassInfo DragonAgeGUISystem::s_classInfo;
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToLevelUpMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToLevelUpMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage;
}

// FUNCTION: 0x0060D730
void GUI::DragonAgeGUISystem::RegisterHandler_GoToLevelUpMessage()
{
    Handler* h = new Handler();
    if ((GUI::GoToLevelUpMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToLevelUpMessage::GetType::s_guard = GUI::GoToLevelUpMessage::GetType::s_guard | 1;
        GUI::GoToLevelUpMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard = GUI::DragonAgeGUISystem::GetClassInfo::s_guard | 1;
        if ((GUI::GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUI::GUISystem::GetClassInfo::s_guard = GUI::GUISystem::GetClassInfo::s_guard | 1;
            GUI::GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&GUI::GoToLevelUpMessage::s_classInfo, (unsigned int)h);
}
