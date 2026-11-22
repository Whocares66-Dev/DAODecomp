#include "Messages/MessageReceiver.h"

// The observer headers carry independent reconstructions of the same base types.
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#include "GUI/GoToCodexMessage.h"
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

class IGUISystem : public Messages::MessageReceiver, public Messages::Observer {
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
    bool HandleMessage_GoToCodexMessage(const GoToCodexMessage& message);
    void RegisterHandler_GoToCodexMessage();
};
}

typedef GUI::DragonAgeGUISystemCallbacks Receiver;
typedef bool (GUI::DragonAgeGUISystem::*CodexCallback)(const GUI::GoToCodexMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<Receiver,
    GUI::GoToCodexMessage, &Receiver::HandleMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *reinterpret_cast<CodexCallback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage;
}
}}

extern int DAT_00c335e0;
extern int DAT_00c31624;

// FUNCTION: 0x0060D580
void GUI::DragonAgeGUISystem::RegisterHandler_GoToCodexMessage()
{
    Handler* h = new Handler;
    if ((GoToCodexMessage::GetType::s_guard & 1) == 0) {
        GoToCodexMessage::GetType::s_guard |= 1;
        GoToCodexMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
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
        reinterpret_cast<unsigned int*>(&GoToCodexMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
