// Candidate for 0x0060D8E0 GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage.
#include "GUI/GoToForumsMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "MessageRegistry.h"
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
    struct StaticClassInfo { static unsigned s_guard; };
};
class DragonAgeGUISystem : public GUISystem, public StubBaseB {
public:
    static Messages::ClassInfo s_classInfo;
    struct StaticClassInfo { static unsigned s_guard; };
    bool HandleMessage_GoToForumsMessage(const GoToForumsMessage& message);
    void RegisterHandler_GoToForumsMessage();
};
}
#include "IGUISystem.h"
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToForumsMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToForumsMessage&)>(&handlerFn) =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage;
}

// FUNCTION: 0x0060D8E0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage()
{
    Handler* h = new Handler;
    if ((GoToForumsMessage::GetType::s_guard & 1) == 0) {
        GoToForumsMessage::GetType::s_guard = GoToForumsMessage::GetType::s_guard | 1;
        GoToForumsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DragonAgeGUISystem::StaticClassInfo::s_guard & 1) == 0) {
        DragonAgeGUISystem::StaticClassInfo::s_guard = DragonAgeGUISystem::StaticClassInfo::s_guard | 1;
        if ((GUISystem::StaticClassInfo::s_guard & 1) == 0) {
            GUISystem::StaticClassInfo::s_guard = GUISystem::StaticClassInfo::s_guard | 1;
            GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&DragonAgeGUISystem::s_classInfo, (unsigned int*)&GoToForumsMessage::s_classInfo, (unsigned int)h);
}
